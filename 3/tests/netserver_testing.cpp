#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_all.hpp>
#include <string>
#include <memory>
#include <sstream>
#include <vector>
#include "NetServer.hpp"
#include "Packages.hpp"
#include <catch2/catch_approx.hpp>

using Catch::Approx;
using namespace std;

TEST_CASE("NetServer constructor") {
    SECTION("Valid constructor") {
        NetServer server("MainServer", "192.168.1.1", 16);
        REQUIRE(server.getServerName() == "MainServer");
        REQUIRE(server.getServerAddress() == "192.168.1.1");
    }

    SECTION("Constructor with default table size") {
        NetServer server("BackupServer", "10.0.0.1");
        REQUIRE(server.getServerName() == "BackupServer");
        REQUIRE(server.getServerAddress() == "10.0.0.1");
    }
}

TEST_CASE("NetServer package operations") {
    NetServer server("TestServer", "192.168.1.100");
    
    SECTION("Push package with shared_ptr") {
        auto msg = make_shared<MessageDescriber>(5, "Hello");
        auto package = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "user1", 
                                               make_unique<MessageDescriber>(*msg));
        
        REQUIRE_NOTHROW(server.pushPackage(package));
    }

    SECTION("Push package with unique_ptr") {
        unique_ptr<PackageDescriber> package = make_unique<PostPackage>("192.168.1.10", "192.168.1.20", "user1",
                                               make_unique<MessageDescriber>(5, "Hello"));
        
        REQUIRE_NOTHROW(server.pushPackage(move(package)));
    }

    SECTION("Push null package throws exception") {
        shared_ptr<PackageDescriber> nullPackage;
        REQUIRE_THROWS_AS(server.pushPackage(nullPackage), invalid_argument);
        
        unique_ptr<PackageDescriber> nullUnique;
        REQUIRE_THROWS_AS(server.pushPackage(move(nullUnique)), invalid_argument);
    }

    SECTION("Push multiple packages") {
        auto postPkg = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                               make_unique<MessageDescriber>(5, "Post"));
        server.pushPackage(postPkg);
        
        auto filePkg = make_shared<FilePackage>("192.168.1.30", "192.168.1.40",
                                               CodeType::ASCII, InfoType::DATA,
                                               make_unique<MessageDescriber>(8, "FileData"));
        server.pushPackage(filePkg);
        
        auto hyperPkg = make_shared<HypertextPackage>("192.168.1.50", "192.168.1.60",
                                                     CodeType::BIN, InfoType::CONTROL,
                                                     make_unique<MessageDescriber>(10, "Hypertext"),
                                                     vector<unique_ptr<LinkDescriber>>());
        server.pushPackage(hyperPkg);
        
        REQUIRE(server.findPackage("192.168.1.20", PackageType::POST) != nullptr);
        REQUIRE(server.findPackage("192.168.1.40", PackageType::FILE) != nullptr);
        REQUIRE(server.findPackage("192.168.1.60", PackageType::HYPERTEXT) != nullptr);
    }
}

TEST_CASE("NetServer find and peek operations") {
    NetServer server("TestServer", "192.168.1.100");
    
    auto postPkg = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                           make_unique<MessageDescriber>(5, "Post1"));
    auto filePkg = make_shared<FilePackage>("192.168.1.30", "192.168.1.20",
                                           CodeType::ASCII, InfoType::DATA,
                                           make_unique<MessageDescriber>(6, "File1"));
    auto hyperPkg = make_shared<HypertextPackage>("192.168.1.50", "192.168.1.20",
                                                 CodeType::BIN, InfoType::CONTROL,
                                                 make_unique<MessageDescriber>(7, "Hyper1"),
                                                 vector<unique_ptr<LinkDescriber>>());
    
    server.pushPackage(postPkg);
    server.pushPackage(filePkg);
    server.pushPackage(hyperPkg);
    
    SECTION("Find package by receiver and type") {
        auto foundPost = server.findPackage("192.168.1.20", PackageType::POST);
        REQUIRE(foundPost != nullptr);
        REQUIRE(foundPost->showSenderAddress() == "192.168.1.10");
        
        auto foundFile = server.findPackage("192.168.1.20", PackageType::FILE);
        REQUIRE(foundFile != nullptr);
        REQUIRE(foundFile->showSenderAddress() == "192.168.1.30");
        
        auto foundHyper = server.findPackage("192.168.1.20", PackageType::HYPERTEXT);
        REQUIRE(foundHyper != nullptr);
        REQUIRE(foundHyper->showSenderAddress() == "192.168.1.50");
    }
    
    SECTION("Find non-existent package returns nullptr") {
        auto notFound = server.findPackage("192.168.1.99", PackageType::POST);
        REQUIRE(notFound == nullptr);
    }
    
    SECTION("Peek by receiver with priority") {
        auto peeked = server.peekByReceiverWithPriority("192.168.1.20");
        REQUIRE(peeked != nullptr);
        REQUIRE(peeked->showPackageType() == PackageType::HYPERTEXT);
        REQUIRE(peeked->showSenderAddress() == "192.168.1.50");
        
        server.removePackage("192.168.1.20", PackageType::HYPERTEXT);
        peeked = server.peekByReceiverWithPriority("192.168.1.20");
        REQUIRE(peeked != nullptr);
        REQUIRE(peeked->showPackageType() == PackageType::FILE);
        
        server.removePackage("192.168.1.20", PackageType::FILE);
        peeked = server.peekByReceiverWithPriority("192.168.1.20");
        REQUIRE(peeked != nullptr);
        REQUIRE(peeked->showPackageType() == PackageType::POST);
    }
    
    SECTION("Peek with empty receiver throws exception") {
        REQUIRE_THROWS_AS(server.peekByReceiverWithPriority(""), invalid_argument);
    }
    
    SECTION("Peek non-existent receiver returns nullptr") {
        auto result = server.peekByReceiverWithPriority("192.168.1.99");
        REQUIRE(result == nullptr);
    }
}

TEST_CASE("NetServer pop operations") {
    NetServer server("TestServer", "192.168.1.100");
    
    auto postPkg = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                           make_unique<MessageDescriber>(5, "Post1"));
    auto filePkg = make_shared<FilePackage>("192.168.1.30", "192.168.1.20",
                                           CodeType::ASCII, InfoType::DATA,
                                           make_unique<MessageDescriber>(6, "File1"));
    auto hyperPkg = make_shared<HypertextPackage>("192.168.1.50", "192.168.1.20",
                                                 CodeType::BIN, InfoType::CONTROL,
                                                 make_unique<MessageDescriber>(7, "Hyper1"),
                                                 vector<unique_ptr<LinkDescriber>>());
    
    server.pushPackage(postPkg);
    server.pushPackage(filePkg);
    server.pushPackage(hyperPkg);
    
    SECTION("Pop by receiver with priority") {
        auto popped = server.popByReceiverWithPriority("192.168.1.20");
        REQUIRE(popped != nullptr);
        REQUIRE(popped->showPackageType() == PackageType::HYPERTEXT);
        REQUIRE(server.findPackage("192.168.1.20", PackageType::HYPERTEXT) == nullptr);
        
        popped = server.popByReceiverWithPriority("192.168.1.20");
        REQUIRE(popped != nullptr);
        REQUIRE(popped->showPackageType() == PackageType::FILE);
        REQUIRE(server.findPackage("192.168.1.20", PackageType::FILE) == nullptr);
        
        popped = server.popByReceiverWithPriority("192.168.1.20");
        REQUIRE(popped != nullptr);
        REQUIRE(popped->showPackageType() == PackageType::POST);
        REQUIRE(server.findPackage("192.168.1.20", PackageType::POST) == nullptr);
        
        popped = server.popByReceiverWithPriority("192.168.1.20");
        REQUIRE(popped == nullptr);
    }
    
    SECTION("Pop with empty receiver throws exception") {
        REQUIRE_THROWS_AS(server.popByReceiverWithPriority(""), invalid_argument);
    }
}

TEST_CASE("NetServer remove operations") {
    NetServer server("TestServer", "192.168.1.100");
    
    auto postPkg = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                           make_unique<MessageDescriber>(5, "Test"));
    server.pushPackage(postPkg);
    
    SECTION("Remove existing package") {
        bool removed = server.removePackage("192.168.1.20", PackageType::POST);
        REQUIRE(removed == true);
        REQUIRE(server.findPackage("192.168.1.20", PackageType::POST) == nullptr);
    }
    
    SECTION("Remove non-existent package returns false") {
        bool removed = server.removePackage("192.168.1.99", PackageType::POST);
        REQUIRE(removed == false);
    }
    
    SECTION("Remove wrong type returns false") {
        bool removed = server.removePackage("192.168.1.20", PackageType::FILE);
        REQUIRE(removed == false);
        REQUIRE(server.findPackage("192.168.1.20", PackageType::POST) != nullptr);
    }
}

TEST_CASE("NetServer percentage calculations") {
    NetServer server("TestServer", "192.168.1.100");
    
    SECTION("Empty server percentage") {
        auto percentages = server.calcPercentage();
        REQUIRE(percentages.post == 0.0);
        REQUIRE(percentages.file == 0.0);
        REQUIRE(percentages.hypertext == 0.0);
    }
    
    SECTION("Percentage with only POST packages") {
        for (int i = 0; i < 4; ++i) {
            auto pkg = make_shared<PostPackage>("192.168.1." + to_string(i+10), 
                                               "192.168.1.20", 
                                               "user" + to_string(i),
                                               make_unique<MessageDescriber>(5, "Test"));
            server.pushPackage(pkg);
        }
        
        auto percentages = server.calcPercentage();
        REQUIRE(percentages.post == 100.0);
        REQUIRE(percentages.file == 0.0);
        REQUIRE(percentages.hypertext == 0.0);
    }
    
    SECTION("Percentage with mixed packages") {

        for (int i = 0; i < 2; ++i) {
            auto pkg = make_shared<PostPackage>("192.168.1." + to_string(i+10), 
                                               "192.168.1.20", 
                                               "user" + to_string(i),
                                               make_unique<MessageDescriber>(5, "Post"));
            server.pushPackage(pkg);
        }
        
        for (int i = 0; i < 3; ++i) {
            auto pkg = make_shared<FilePackage>("192.168.2." + to_string(i+10), 
                                               "192.168.1.20",
                                               CodeType::ASCII, InfoType::DATA,
                                               make_unique<MessageDescriber>(5, "File"));
            server.pushPackage(pkg);
        }
        
        auto hyperPkg = make_shared<HypertextPackage>("192.168.3.10", "192.168.1.20",
                                                     CodeType::BIN, InfoType::CONTROL,
                                                     make_unique<MessageDescriber>(5, "Hyper"),
                                                     vector<unique_ptr<LinkDescriber>>());
        server.pushPackage(hyperPkg);
        
        auto percentages = server.calcPercentage();
        double total = 2 + 3 + 1;
        
        REQUIRE(percentages.post == Approx(100.0 * 2 / total));
        REQUIRE(percentages.file == Approx(100.0 * 3 / total));
        REQUIRE(percentages.hypertext == Approx(100.0 * 1 / total));
        REQUIRE(percentages.post + percentages.file + percentages.hypertext == Approx(100.0));
    }
}

TEST_CASE("NetServer multi-threaded percentage calculations") {
    NetServer server("TestServer", "192.168.1.100");
    
    for (int i = 0; i < 150; ++i) {
        PackageType type;
        if (i % 3 == 0) type = PackageType::POST;
        else if (i % 3 == 1) type = PackageType::FILE;
        else type = PackageType::HYPERTEXT;
        
        switch (type) {
            case PackageType::POST:
                server.pushPackage(make_shared<PostPackage>(
                    "192.168.1." + to_string(i%254+1), 
                    "192.168.1.20", 
                    "user" + to_string(i),
                    make_unique<MessageDescriber>(5, "Post")));
                break;
            case PackageType::FILE:
                server.pushPackage(make_shared<FilePackage>(
                    "192.168.2." + to_string(i%254+1), 
                    "192.168.1.20",
                    CodeType::ASCII, InfoType::DATA,
                    make_unique<MessageDescriber>(5, "File")));
                break;
            case PackageType::HYPERTEXT:
                server.pushPackage(make_shared<HypertextPackage>(
                    "192.168.3." + to_string(i%254+1), 
                    "192.168.1.20",
                    CodeType::BIN, InfoType::CONTROL,
                    make_unique<MessageDescriber>(5, "Hyper"),
                    vector<unique_ptr<LinkDescriber>>()));
                break;
        }
    }
    
    SECTION("Single-threaded vs multi-threaded consistency") {
        auto singleThreaded = server.calcPercentage();
        auto multiThreaded = server.calcPercentageMT();
        
        REQUIRE(singleThreaded.post == Approx(multiThreaded.post).margin(0.1));
        REQUIRE(singleThreaded.file == Approx(multiThreaded.file).margin(0.1));
        REQUIRE(singleThreaded.hypertext == Approx(multiThreaded.hypertext).margin(0.1));
        
        REQUIRE(singleThreaded.post + singleThreaded.file + singleThreaded.hypertext 
                == Approx(100.0).margin(0.1));
        REQUIRE(multiThreaded.post + multiThreaded.file + multiThreaded.hypertext 
                == Approx(100.0).margin(0.1));
    }
    
    SECTION("MT calculation with few packages") {
        NetServer smallServer("SmallServer", "192.168.1.101");

        for (int i = 0; i < 5; ++i) {
            smallServer.pushPackage(make_shared<PostPackage>(
                "192.168.1." + to_string(i+10), 
                "192.168.1.20", 
                "user" + to_string(i),
                make_unique<MessageDescriber>(5, "Test")));
        }
        
        auto mtResult = smallServer.calcPercentageMT();
        REQUIRE(mtResult.post == 100.0);
        REQUIRE(mtResult.file == 0.0);
        REQUIRE(mtResult.hypertext == 0.0);
    }
}

TEST_CASE("NetServer output methods") {
    NetServer server("OutputServer", "192.168.1.100");

    server.pushPackage(make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                               make_unique<MessageDescriber>(5, "Hello")));
    server.pushPackage(make_shared<FilePackage>("192.168.1.30", "192.168.1.40",
                                               CodeType::ASCII, InfoType::DATA,
                                               make_unique<MessageDescriber>(8, "Data")));
    
    SECTION("Show all senders") {
        stringstream ss;
        server.showAllSenders(ss);
        string output = ss.str();
        
        REQUIRE(output.find("OutputServer") != string::npos);
        REQUIRE(output.find("192.168.1.100") != string::npos);
        REQUIRE(output.find("192.168.1.10") != string::npos);
        REQUIRE(output.find("192.168.1.30") != string::npos);
        REQUIRE(output.find("POST") != string::npos);
        REQUIRE(output.find("FILE") != string::npos);
    }
    
    SECTION("Show transmission table") {
        stringstream ss;
        server.showTransmissionTable(ss);
        string output = ss.str();
        
        REQUIRE(output.find("TransmissionTable") != string::npos);
        REQUIRE(output.find("OutputServer") != string::npos);
        REQUIRE(output.find("192.168.1.100") != string::npos);
        REQUIRE(output.find("size=2") != string::npos);
    }
}

TEST_CASE("NetServer edge cases") {
    SECTION("Multiple servers with different addresses") {
        NetServer server1("Server1", "10.0.0.1");
        NetServer server2("Server2", "172.16.0.1");
        NetServer server3("Server3", "192.168.0.1");
        
        REQUIRE(server1.getServerAddress() == "10.0.0.1");
        REQUIRE(server2.getServerAddress() == "172.16.0.1");
        REQUIRE(server3.getServerAddress() == "192.168.0.1");
    }
    
    SECTION("Server with localhost address") {
        NetServer server("LocalServer", "127.0.0.1");
        REQUIRE(server.getServerAddress() == "127.0.0.1");
        REQUIRE(server.getServerName() == "LocalServer");
    }
    
    SECTION("Large number of packages") {
        NetServer server("BigServer", "192.168.1.100");
        
        for (int i = 0; i < 1000; ++i) {
            auto pkg = make_shared<PostPackage>("192.168.1." + to_string(i%254+1), 
                                               "192.168.1.200", 
                                               "user" + to_string(i),
                                               make_unique<MessageDescriber>(5, "Test"));
            server.pushPackage(pkg);
        }
        
        auto found = server.findPackage("192.168.1.200", PackageType::POST);
        REQUIRE(found != nullptr);
        
        auto percentages = server.calcPercentage();
        REQUIRE(percentages.post == 100.0);
    }
}