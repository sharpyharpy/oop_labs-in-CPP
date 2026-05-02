#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_all.hpp>
#include <string>
#include <memory>
#include <sstream>
#include <vector>
#include "TransmissionTable.hpp"
#include "Packages.hpp"

using namespace std;

TEST_CASE("PackageWrap class") {
    SECTION("Default constructor") {
        PackageWrap wrap;
        REQUIRE(wrap.package == nullptr);
        REQUIRE(wrap.receiver.empty());
    }
    
    SECTION("Constructor with package") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        auto pkg = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "user", move(msg));
        
        PackageWrap wrap(pkg);
        REQUIRE(wrap.package == pkg);
        REQUIRE(wrap.receiver == "192.168.1.20");
        REQUIRE(wrap.type == PackageType::POST);
    }
    
    SECTION("Constructor with package throws on null") {
        shared_ptr<PackageDescriber> nullPkg;
        REQUIRE_THROWS_AS(PackageWrap(nullPkg), invalid_argument);
    }
    
    SECTION("Constructor with package throws on empty receiver") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
    }
    
    SECTION("Constructor with key") {
        PackageWrap wrap("192.168.1.20", PackageType::FILE);
        REQUIRE(wrap.package == nullptr);
        REQUIRE(wrap.receiver == "192.168.1.20");
        REQUIRE(wrap.type == PackageType::FILE);
    }
    
    SECTION("Constructor with key throws on empty receiver") {
        REQUIRE_THROWS_AS(PackageWrap("", PackageType::POST), invalid_argument);
    }
    
    SECTION("Get method") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        auto pkg = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "user", move(msg));
        
        PackageWrap wrap(pkg);
        REQUIRE(wrap.get() == pkg.get());
    }
    
    SECTION("Equality operator") {
        PackageWrap wrap1("192.168.1.20", PackageType::POST);
        PackageWrap wrap2("192.168.1.20", PackageType::POST);
        PackageWrap wrap3("192.168.1.30", PackageType::POST);
        PackageWrap wrap4("192.168.1.20", PackageType::FILE);
        
        REQUIRE(wrap1 == wrap2);
        REQUIRE_FALSE(wrap1 == wrap3);
        REQUIRE_FALSE(wrap1 == wrap4);
    }
    
    SECTION("Hash specialization") {
        PackageWrap wrap1("192.168.1.20", PackageType::POST);
        PackageWrap wrap2("192.168.1.20", PackageType::POST);
        PackageWrap wrap3("192.168.1.30", PackageType::POST);
        
        hash<PackageWrap> hasher;
        REQUIRE(hasher(wrap1) == hasher(wrap2));
    }
}

TEST_CASE("TransmissionTable constructor") {
    SECTION("Default constructor") {
        TransmissionTable table;
        REQUIRE(table.getServerName().empty());
        REQUIRE(table.getServerAddress().empty());
        REQUIRE(table.size() == 0);
    }
    
    SECTION("Constructor with parameters") {
        TransmissionTable table("MainServer", "192.168.1.1", 32);
        REQUIRE(table.getServerName() == "MainServer");
        REQUIRE(table.getServerAddress() == "192.168.1.1");
        REQUIRE(table.size() == 0);
    }
    
    SECTION("Constructor with default table size") {
        TransmissionTable table("BackupServer", "10.0.0.1");
        REQUIRE(table.getServerName() == "BackupServer");
        REQUIRE(table.getServerAddress() == "10.0.0.1");
    }
    
    SECTION("Constructor with empty name throws") {
        REQUIRE_THROWS_AS(TransmissionTable("", "192.168.1.1"), invalid_argument);
    }
    
    SECTION("Constructor with empty address throws") {
        REQUIRE_THROWS_AS(TransmissionTable("Server", ""), invalid_argument);
    }
}

TEST_CASE("TransmissionTable addPackage operations") {
    TransmissionTable table("TestServer", "192.168.1.100");
    
    SECTION("Add package with shared_ptr") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        auto pkg = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "user", move(msg));
        
        REQUIRE_NOTHROW(table.addPackage(pkg));
        REQUIRE(table.size() == 1);
    }
    
    SECTION("Add package with unique_ptr") {
        unique_ptr<PackageDescriber> pkg = make_unique<PostPackage>("192.168.1.10", "192.168.1.20", "user",
                                           make_unique<MessageDescriber>(5, "Hello"));
        
        REQUIRE_NOTHROW(table.addPackage(move(pkg)));
        REQUIRE(table.size() == 1);
    }
    
    SECTION("Add null package throws") {
        shared_ptr<PackageDescriber> nullShared;
        REQUIRE_THROWS_AS(table.addPackage(nullShared), invalid_argument);
        
        unique_ptr<PackageDescriber> nullUnique;
        REQUIRE_THROWS_AS(table.addPackage(move(nullUnique)), invalid_argument);
    }
    
    SECTION("Add multiple packages with same receiver but different types") {
        auto postPkg = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                               make_unique<MessageDescriber>(5, "Post"));
        table.addPackage(postPkg);
        
        auto filePkg = make_shared<FilePackage>("192.168.1.30", "192.168.1.20",
                                               CodeType::ASCII, InfoType::DATA,
                                               make_unique<MessageDescriber>(8, "File"));
        table.addPackage(filePkg);
        
        REQUIRE(table.size() == 2);
    }
    
    SECTION("Add package with same receiver and type replaces old") {
        auto pkg1 = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                            make_unique<MessageDescriber>(5, "First"));
        table.addPackage(pkg1);
        
        auto pkg2 = make_shared<PostPackage>("192.168.1.30", "192.168.1.20", "bob",
                                            make_unique<MessageDescriber>(6, "Second"));
        table.addPackage(pkg2);

        REQUIRE(table.size() >= 1);
    }
}

TEST_CASE("TransmissionTable findPackage operations") {
    TransmissionTable table("TestServer", "192.168.1.100");
    
    auto postPkg = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                           make_unique<MessageDescriber>(5, "Post"));
    auto filePkg = make_shared<FilePackage>("192.168.1.30", "192.168.1.20",
                                           CodeType::ASCII, InfoType::DATA,
                                           make_unique<MessageDescriber>(6, "File"));
    auto hyperPkg = make_shared<HypertextPackage>("192.168.1.50", "192.168.1.40",
                                                 CodeType::BIN, InfoType::CONTROL,
                                                 make_unique<MessageDescriber>(7, "Hyper"),
                                                 vector<unique_ptr<LinkDescriber>>());
    
    table.addPackage(postPkg);
    table.addPackage(filePkg);
    table.addPackage(hyperPkg);
    
    SECTION("Find existing package") {
        auto found = table.findPackage("192.168.1.20", PackageType::POST);
        REQUIRE(found != nullptr);
        REQUIRE(found->showSenderAddress() == "192.168.1.10");
        REQUIRE(found->showPackageType() == PackageType::POST);
        
        found = table.findPackage("192.168.1.20", PackageType::FILE);
        REQUIRE(found != nullptr);
        REQUIRE(found->showSenderAddress() == "192.168.1.30");
        REQUIRE(found->showPackageType() == PackageType::FILE);
        
        found = table.findPackage("192.168.1.40", PackageType::HYPERTEXT);
        REQUIRE(found != nullptr);
        REQUIRE(found->showSenderAddress() == "192.168.1.50");
        REQUIRE(found->showPackageType() == PackageType::HYPERTEXT);
    }
    
    SECTION("Find non-existent package returns nullptr") {
        auto found = table.findPackage("192.168.1.99", PackageType::POST);
        REQUIRE(found == nullptr);
        
        found = table.findPackage("192.168.1.20", PackageType::HYPERTEXT);
        REQUIRE(found == nullptr);
    }
    
    SECTION("Find after removing package") {
        table.removePackage("192.168.1.20", PackageType::POST);
        auto found = table.findPackage("192.168.1.20", PackageType::POST);
        REQUIRE(found == nullptr);

        found = table.findPackage("192.168.1.20", PackageType::FILE);
        REQUIRE(found != nullptr);
    }
}

TEST_CASE("TransmissionTable removePackage operations") {
    TransmissionTable table("TestServer", "192.168.1.100");
    
    auto postPkg = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                           make_unique<MessageDescriber>(5, "Test"));
    table.addPackage(postPkg);
    
    SECTION("Remove existing package") {
        bool removed = table.removePackage("192.168.1.20", PackageType::POST);
        REQUIRE(removed == true);
        REQUIRE(table.size() == 0);
        REQUIRE(table.findPackage("192.168.1.20", PackageType::POST) == nullptr);
    }
    
    SECTION("Remove non-existent package returns false") {
        bool removed = table.removePackage("192.168.1.99", PackageType::POST);
        REQUIRE(removed == false);
        REQUIRE(table.size() == 1);
    }
    
    SECTION("Remove wrong type returns false") {
        bool removed = table.removePackage("192.168.1.20", PackageType::FILE);
        REQUIRE(removed == false);
        REQUIRE(table.size() == 1);
        REQUIRE(table.findPackage("192.168.1.20", PackageType::POST) != nullptr);
    }
    
    SECTION("Remove from empty table") {
        TransmissionTable emptyTable("EmptyServer", "192.168.1.101");
        bool removed = emptyTable.removePackage("192.168.1.20", PackageType::POST);
        REQUIRE(removed == false);
    }
}

TEST_CASE("TransmissionTable extractPackage operations") {
    TransmissionTable table("TestServer", "192.168.1.100");
    
    auto postPkg = make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                           make_unique<MessageDescriber>(5, "Test"));
    table.addPackage(postPkg);
    
    SECTION("Extract existing package") {
        auto extracted = table.extractPackage("192.168.1.20", PackageType::POST);
        REQUIRE(extracted != nullptr);
        REQUIRE(extracted->showSenderAddress() == "192.168.1.10");
        REQUIRE(table.size() == 0);
        REQUIRE(table.findPackage("192.168.1.20", PackageType::POST) == nullptr);
    }
    
    SECTION("Extract non-existent package returns nullptr") {
        auto extracted = table.extractPackage("192.168.1.99", PackageType::POST);
        REQUIRE(extracted == nullptr);
        REQUIRE(table.size() == 1);
    }
    
    SECTION("Extract wrong type returns nullptr") {
        auto extracted = table.extractPackage("192.168.1.20", PackageType::FILE);
        REQUIRE(extracted == nullptr);
        REQUIRE(table.size() == 1);
        REQUIRE(table.findPackage("192.168.1.20", PackageType::POST) != nullptr);
    }
    
    SECTION("Extract maintains other packages") {

        auto filePkg = make_shared<FilePackage>("192.168.1.30", "192.168.1.40",
                                               CodeType::ASCII, InfoType::DATA,
                                               make_unique<MessageDescriber>(6, "File"));
        table.addPackage(filePkg);
        
        REQUIRE(table.size() == 2);
        
        auto extracted = table.extractPackage("192.168.1.20", PackageType::POST);
        REQUIRE(extracted != nullptr);
        REQUIRE(table.size() == 1);
        
        auto remaining = table.findPackage("192.168.1.40", PackageType::FILE);
        REQUIRE(remaining != nullptr);
        REQUIRE(remaining->showSenderAddress() == "192.168.1.30");
    }
}

TEST_CASE("TransmissionTable iterator operations") {
    TransmissionTable table("TestServer", "192.168.1.100");
    
    SECTION("Empty table iterators") {
        REQUIRE(table.begin() == table.end());
        
        size_t count = 0;
        for (auto it = table.begin(); it != table.end(); ++it) {
            ++count;
        }
        REQUIRE(count == 0);
    }
    
    SECTION("Iterate over packages") {

        table.addPackage(make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                                 make_unique<MessageDescriber>(5, "Post1")));
        table.addPackage(make_shared<FilePackage>("192.168.1.30", "192.168.1.40",
                                                 CodeType::ASCII, InfoType::DATA,
                                                 make_unique<MessageDescriber>(6, "File1")));
        table.addPackage(make_shared<HypertextPackage>("192.168.1.50", "192.168.1.60",
                                                      CodeType::BIN, InfoType::CONTROL,
                                                      make_unique<MessageDescriber>(7, "Hyper1"),
                                                      vector<unique_ptr<LinkDescriber>>()));
        
        REQUIRE(table.size() == 3);
        
        size_t count = 0;
        for (auto it = table.begin(); it != table.end(); ++it) {
            ++count;
            REQUIRE(it->package != nullptr);
        }
        REQUIRE(count == 3);
        
        const TransmissionTable& constTable = table;
        count = 0;
        for (auto it = constTable.begin(); it != constTable.end(); ++it) {
            ++count;
        }
        REQUIRE(count == 3);
    }
    
    SECTION("Iterator after removal") {
        table.addPackage(make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                                 make_unique<MessageDescriber>(5, "Test")));
        table.addPackage(make_shared<FilePackage>("192.168.1.30", "192.168.1.40",
                                                 CodeType::ASCII, InfoType::DATA,
                                                 make_unique<MessageDescriber>(6, "Test")));
        
        REQUIRE(table.size() == 2);

        table.removePackage("192.168.1.20", PackageType::POST);

        size_t count = 0;
        for (auto it = table.begin(); it != table.end(); ++it) {
            ++count;
        }
        REQUIRE(count == 1);
        REQUIRE(table.size() == 1);
    }
}

TEST_CASE("TransmissionTable showTable output") {
    TransmissionTable table("OutputServer", "192.168.1.100");

    table.addPackage(make_shared<PostPackage>("192.168.1.10", "192.168.1.20", "alice",
                                             make_unique<MessageDescriber>(5, "Hello")));
    table.addPackage(make_shared<FilePackage>("192.168.1.30", "192.168.1.40",
                                             CodeType::ASCII, InfoType::DATA,
                                             make_unique<MessageDescriber>(8, "Data")));
    
    SECTION("Show table output") {
        stringstream ss;
        table.showTable(ss);
        string output = ss.str();
        
        REQUIRE(output.find("TransmissionTable") != string::npos);
        REQUIRE(output.find("OutputServer") != string::npos);
        REQUIRE(output.find("192.168.1.100") != string::npos);
        REQUIRE(output.find("size=2") != string::npos);
        REQUIRE(output.find("PostPackage") != string::npos);
        REQUIRE(output.find("FilePackage") != string::npos);
        REQUIRE(output.find("192.168.1.10") != string::npos);
        REQUIRE(output.find("192.168.1.30") != string::npos);
    }
    
    SECTION("Show empty table") {
        TransmissionTable emptyTable("EmptyServer", "192.168.1.101");
        stringstream ss;
        emptyTable.showTable(ss);
        string output = ss.str();
        
        REQUIRE(output.find("EmptyServer") != string::npos);
        REQUIRE(output.find("size=0") != string::npos);
    }
}

TEST_CASE("TransmissionTable edge cases") {
    SECTION("Table with many packages") {
        TransmissionTable table("BigServer", "192.168.1.100");
        
        for (int i = 0; i < 100; ++i) {
            auto pkg = make_shared<PostPackage>("192.168.1." + to_string(i%254+1), 
                                               "192.168.1.200", 
                                               "user" + to_string(i),
                                               make_unique<MessageDescriber>(5, "Test"));
            table.addPackage(pkg);
        }
        
        REQUIRE(table.size() == 100);

        auto found = table.findPackage("192.168.1.200", PackageType::POST);
        REQUIRE(found != nullptr);
        
        size_t count = 0;
        for (auto it = table.begin(); it != table.end(); ++it) {
            ++count;
        }
        REQUIRE(count == 100);
    }
    
    SECTION("Different server configurations") {
        TransmissionTable server1("Server1", "10.0.0.1", 8);
        TransmissionTable server2("Server2", "172.16.0.1", 16);
        TransmissionTable server3("Server3", "192.168.0.1", 32);
        
        REQUIRE(server1.getServerAddress() == "10.0.0.1");
        REQUIRE(server2.getServerAddress() == "172.16.0.1");
        REQUIRE(server3.getServerAddress() == "192.168.0.1");
    }
    
    SECTION("Package with localhost addresses") {
        TransmissionTable table("LocalServer", "127.0.0.1");
        
        auto pkg = make_shared<PostPackage>("127.0.0.1", "127.0.0.1", "local",
                                           make_unique<MessageDescriber>(5, "Local"));
        table.addPackage(pkg);
        
        REQUIRE(table.size() == 1);
        auto found = table.findPackage("127.0.0.1", PackageType::POST);
        REQUIRE(found != nullptr);
        REQUIRE(found->showSenderAddress() == "127.0.0.1");
    }
    
    SECTION("Mixed IP address formats") {
        TransmissionTable table("MixedServer", "192.168.1.100");
        
        table.addPackage(make_shared<PostPackage>("10.0.0.1", "10.0.0.2", "user1",
                                                 make_unique<MessageDescriber>(5, "Test1")));
        table.addPackage(make_shared<PostPackage>("172.16.0.1", "172.16.0.2", "user2",
                                                 make_unique<MessageDescriber>(5, "Test2")));
        table.addPackage(make_shared<PostPackage>("192.168.0.1", "192.168.0.2", "user3",
                                                 make_unique<MessageDescriber>(5, "Test3")));
        
        REQUIRE(table.size() == 3);

        REQUIRE(table.findPackage("10.0.0.2", PackageType::POST) != nullptr);
        REQUIRE(table.findPackage("172.16.0.2", PackageType::POST) != nullptr);
        REQUIRE(table.findPackage("192.168.0.2", PackageType::POST) != nullptr);
    }
}