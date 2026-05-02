#include <catch2/catch_test_macros.hpp>
#include <catch2/catch_all.hpp>
#include <string>
#include <vector>
#include <memory>
#include <sstream>
#include "Packages.hpp"

using namespace std;

TEST_CASE("Package type conversions") {
    SECTION("PackageType to string") {
        REQUIRE(to_string(PackageType::POST) == "POST");
        REQUIRE(to_string(PackageType::FILE) == "FILE");
        REQUIRE(to_string(PackageType::HYPERTEXT) == "HYPERTEXT");
    }

    SECTION("CodeType to string") {
        REQUIRE(to_string(CodeType::ASCII) == "ASCII");
        REQUIRE(to_string(CodeType::BIN) == "BIN");
    }

    SECTION("InfoType to string") {
        REQUIRE(to_string(InfoType::CONTROL) == "CONTROL");
        REQUIRE(to_string(InfoType::DATA) == "DATA");
    }

    SECTION("ProtocolType to string") {
        REQUIRE(to_string(ProtocolType::FTP) == "FTP");
        REQUIRE(to_string(ProtocolType::HTTP) == "HTTP");
    }
}

TEST_CASE("MessageDescriber class") {
    SECTION("Default constructor") {
        MessageDescriber msg;
        REQUIRE(msg.getLength() == 0);
        REQUIRE(msg.getContent() == "");
        REQUIRE(msg.getInfo().find("Message[length=0") != string::npos);
    }

    SECTION("Constructor with parameters") {
        MessageDescriber msg(5, "Hello");
        REQUIRE(msg.getLength() == 5);
        REQUIRE(msg.getContent() == "Hello");
        REQUIRE(msg.getInfo().find("Hello") != string::npos);
    }

    SECTION("Constructor with invalid length throws exception") {
        REQUIRE_THROWS_AS(MessageDescriber(-1, "test"), invalid_argument);
        REQUIRE_THROWS_AS(MessageDescriber(5, nullptr), invalid_argument);
    }

    SECTION("Copy constructor") {
        MessageDescriber original(3, "abc");
        MessageDescriber copy(original);
        REQUIRE(copy.getLength() == 3);
        REQUIRE(copy.getContent() == "abc");
    }

    SECTION("Copy assignment") {
        MessageDescriber msg1(3, "abc");
        MessageDescriber msg2(2, "de");
        msg2 = msg1;
        REQUIRE(msg2.getLength() == 3);
        REQUIRE(msg2.getContent() == "abc");
    }

    SECTION("Move constructor") {
        MessageDescriber original(4, "test");
        MessageDescriber moved(std::move(original));
        REQUIRE(moved.getLength() == 4);
        REQUIRE(moved.getContent() == "test");
    }

    SECTION("Move assignment") {
        MessageDescriber msg1(4, "test");
        MessageDescriber msg2(2, "ab");
        msg2 = std::move(msg1);
        REQUIRE(msg2.getLength() == 4);
        REQUIRE(msg2.getContent() == "test");
    }
}

TEST_CASE("LinkDescriber class") {
    SECTION("Constructor with valid parameters") {
        LinkDescriber link(ProtocolType::HTTP, "192.168.1.100");
        REQUIRE(link.getProtocol() == ProtocolType::HTTP);
        REQUIRE(link.getServerName() == "192.168.1.100");
        REQUIRE(link.getInfo().find("HTTP") != string::npos);
        REQUIRE(link.getInfo().find("192.168.1.100") != string::npos);
    }

    SECTION("Constructor with empty server IP throws exception") {
        REQUIRE_THROWS_AS(LinkDescriber(ProtocolType::FTP, ""), invalid_argument);
    }
}

TEST_CASE("PostPackage class") {
    SECTION("Constructor with valid IP addresses") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        PostPackage pkg("192.168.1.10", "192.168.1.20", "john_doe", move(msg));
        REQUIRE(pkg.showSenderAddress() == "192.168.1.10");
        REQUIRE(pkg.showReceiverAddress() == "192.168.1.20");
        REQUIRE(pkg.getUserName() == "john_doe");
        REQUIRE(pkg.getType() == PackageType::POST);
        REQUIRE(pkg.showInfo().find("PostPackage") != string::npos);
        REQUIRE(pkg.showInfo().find("john_doe") != string::npos);
        REQUIRE(pkg.showInfo().find("192.168.1.10") != string::npos);
    }

    SECTION("Constructor with empty username throws exception") {
        auto msg = make_unique<MessageDescriber>(3, "abc");
        REQUIRE_THROWS_AS(PostPackage("10.0.0.1", "10.0.0.2", "", move(msg)), invalid_argument);
    }

    SECTION("Constructor with long username throws exception") {
        auto msg = make_unique<MessageDescriber>(3, "abc");
        string longName(21, 'a');
        REQUIRE_THROWS_AS(PostPackage("172.16.0.1", "172.16.0.2", longName, move(msg)), length_error);
    }

    SECTION("Copy constructor") {
        auto msg = make_unique<MessageDescriber>(3, "abc");
        PostPackage original("10.10.10.1", "10.10.10.2", "user", move(msg));
        PostPackage copy(original);
        REQUIRE(copy.getUserName() == "user");
        REQUIRE(copy.getType() == PackageType::POST);
        REQUIRE(copy.showSenderAddress() == "10.10.10.1");
    }

    SECTION("Copy assignment") {
        auto msg1 = make_unique<MessageDescriber>(3, "abc");
        auto msg2 = make_unique<MessageDescriber>(2, "de");
        PostPackage pkg1("192.168.0.10", "192.168.0.20", "user1", move(msg1));
        PostPackage pkg2("10.0.0.10", "10.0.0.20", "user2", move(msg2));
        pkg2 = pkg1;
        REQUIRE(pkg2.getUserName() == "user1");
        REQUIRE(pkg2.showSenderAddress() == "192.168.0.10");
        REQUIRE(pkg2.showReceiverAddress() == "192.168.0.20");
    }

    SECTION("Convert to FilePackage with IP addresses") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        PostPackage postPkg("172.16.0.1", "172.16.0.2", "user", move(msg));
        
        auto filePkg = postPkg.convertToFile();
        REQUIRE(filePkg != nullptr);
        REQUIRE(filePkg->getType() == PackageType::FILE);
        REQUIRE(filePkg->showSenderAddress() == "172.16.0.1");
        REQUIRE(filePkg->showReceiverAddress() == "172.16.0.2");
        REQUIRE(filePkg->getCodeType() == CodeType::ASCII);
        REQUIRE(filePkg->getInfoType() == InfoType::DATA);
    }

    SECTION("Cannot create PostPackage with null message") {
        REQUIRE_THROWS_AS(
            PostPackage("10.0.0.1", "10.0.0.2", "user", nullptr), 
            invalid_argument
        );
    }
}

TEST_CASE("FilePackage class") {
    SECTION("Constructor with valid IP addresses") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        FilePackage pkg("192.168.1.10", "192.168.1.20", 
                       CodeType::BIN, InfoType::CONTROL, move(msg));
        REQUIRE(pkg.showSenderAddress() == "192.168.1.10");
        REQUIRE(pkg.showReceiverAddress() == "192.168.1.20");
        REQUIRE(pkg.getType() == PackageType::FILE);
        REQUIRE(pkg.getCodeType() == CodeType::BIN);
        REQUIRE(pkg.getInfoType() == InfoType::CONTROL);
        REQUIRE(pkg.showInfo().find("FilePackage") != string::npos);
        REQUIRE(pkg.showInfo().find("BIN") != string::npos);
        REQUIRE(pkg.showInfo().find("CONTROL") != string::npos);
        REQUIRE(pkg.showInfo().find("192.168.1.10") != string::npos);
    }

    SECTION("Copy constructor") {
        auto msg = make_unique<MessageDescriber>(3, "abc");
        FilePackage original("10.0.0.1", "10.0.0.2", 
                            CodeType::ASCII, InfoType::DATA, move(msg));
        FilePackage copy(original);
        REQUIRE(copy.getCodeType() == CodeType::ASCII);
        REQUIRE(copy.getInfoType() == InfoType::DATA);
        REQUIRE(copy.showSenderAddress() == "10.0.0.1");
    }

    SECTION("Convert to HypertextPackage with IP addresses") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        FilePackage filePkg("172.16.0.10", "172.16.0.20", 
                          CodeType::ASCII, InfoType::DATA, move(msg));
        
        auto hyperPkg = filePkg.convertToHypertext();
        REQUIRE(hyperPkg != nullptr);
        REQUIRE(hyperPkg->getType() == PackageType::HYPERTEXT);
        REQUIRE(hyperPkg->showSenderAddress() == "172.16.0.10");
        REQUIRE(hyperPkg->showReceiverAddress() == "172.16.0.20");
        REQUIRE(hyperPkg->getCodeType() == CodeType::ASCII);
        REQUIRE(hyperPkg->getInfoType() == InfoType::DATA);
        REQUIRE(hyperPkg->getLinksCount() == 0);
    }

    SECTION("Cannot create FilePackage with null message") {
        REQUIRE_THROWS_AS(
            FilePackage("192.168.0.1", "192.168.0.2", 
                       CodeType::ASCII, InfoType::DATA, nullptr),
            invalid_argument
        );
    }
}

TEST_CASE("HypertextPackage class") {
    SECTION("Constructor with valid IP addresses and empty links") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        vector<unique_ptr<LinkDescriber>> links;
        HypertextPackage pkg("192.168.1.10", "192.168.1.20",
                           CodeType::ASCII, InfoType::DATA,
                           move(msg), move(links));
        REQUIRE(pkg.getType() == PackageType::HYPERTEXT);
        REQUIRE(pkg.getLinksCount() == 0);
        REQUIRE(pkg.showInfo().find("HypertextPackage") != string::npos);
        REQUIRE(pkg.showInfo().find("links_count=0") != string::npos);
        REQUIRE(pkg.showInfo().find("192.168.1.10") != string::npos);
    }

    SECTION("Constructor with links and IP addresses") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        vector<unique_ptr<LinkDescriber>> links;
        links.push_back(make_unique<LinkDescriber>(ProtocolType::HTTP, "192.168.1.100"));
        links.push_back(make_unique<LinkDescriber>(ProtocolType::FTP, "192.168.1.101"));
        
        HypertextPackage pkg("10.0.0.1", "10.0.0.2",
                           CodeType::BIN, InfoType::CONTROL,
                           move(msg), move(links));
        REQUIRE(pkg.getLinksCount() == 2);
        REQUIRE(pkg.showInfo().find("links_count=2") != string::npos);
        REQUIRE(pkg.getLinksInfo().find("HTTP") != string::npos);
        REQUIRE(pkg.getLinksInfo().find("FTP") != string::npos);
        REQUIRE(pkg.getLinksInfo().find("192.168.1.100") != string::npos);
    }

    SECTION("Constructor with null link throws exception") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        vector<unique_ptr<LinkDescriber>> links;
        links.push_back(nullptr);
        REQUIRE_THROWS_AS(HypertextPackage("172.16.0.1", "172.16.0.2",
                                         CodeType::ASCII, InfoType::DATA,
                                         move(msg), move(links)), 
                         invalid_argument);
    }

    SECTION("Copy constructor with IP addresses") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        vector<unique_ptr<LinkDescriber>> links;
        links.push_back(make_unique<LinkDescriber>(ProtocolType::HTTP, "10.10.10.100"));
        
        HypertextPackage original("192.168.0.1", "192.168.0.2",
                                CodeType::ASCII, InfoType::DATA,
                                move(msg), move(links));
        HypertextPackage copy(original);
        REQUIRE(copy.getLinksCount() == 1);
        REQUIRE(copy.getCodeType() == CodeType::ASCII);
        REQUIRE(copy.getInfoType() == InfoType::DATA);
        REQUIRE(copy.showSenderAddress() == "192.168.0.1");
    }

    SECTION("Get links info with IP addresses") {
        auto msg = make_unique<MessageDescriber>(5, "Hello");
        vector<unique_ptr<LinkDescriber>> links;
        links.push_back(make_unique<LinkDescriber>(ProtocolType::HTTP, "192.168.1.100"));
        links.push_back(make_unique<LinkDescriber>(ProtocolType::FTP, "192.168.1.101"));
        
        HypertextPackage pkg("10.0.0.1", "10.0.0.2",
                           CodeType::ASCII, InfoType::DATA,
                           move(msg), move(links));
        
        string linksInfo = pkg.getLinksInfo();
        REQUIRE(linksInfo.find("HTTP") != string::npos);
        REQUIRE(linksInfo.find("FTP") != string::npos);
        REQUIRE(linksInfo.find("192.168.1.100") != string::npos);
        REQUIRE(linksInfo.find("192.168.1.101") != string::npos);
    }
}

TEST_CASE("Package inheritance and polymorphism with IP addresses") {
    SECTION("PackageBase virtual functions") {
        auto msg = make_unique<MessageDescriber>(3, "abc");
        unique_ptr<PackageBase> pkg = make_unique<PostPackage>("192.168.1.10", "192.168.1.20", "user", move(msg));
        REQUIRE(pkg->showPackageType() == PackageType::POST);
        REQUIRE(pkg->showSenderAddress() == "192.168.1.10");
        REQUIRE(pkg->showReceiverAddress() == "192.168.1.20");
        REQUIRE(pkg->showAllInfo().find("PostPackage") != string::npos);
        REQUIRE(pkg->showAllInfo().find("192.168.1.10") != string::npos);
    }

    SECTION("FilePackage inheritance") {
        auto msg = make_unique<MessageDescriber>(3, "abc");
        unique_ptr<FileDescriber> filePkg = make_unique<FilePackage>("10.0.0.1", "10.0.0.2", 
                                                                    CodeType::ASCII, InfoType::DATA, 
                                                                    move(msg));
        REQUIRE(filePkg->getType() == PackageType::FILE);
        REQUIRE(filePkg->getCodeType() == CodeType::ASCII);
        REQUIRE(filePkg->showSenderAddress() == "10.0.0.1");
        
        auto hyperPkg = filePkg->convertToHypertext();
        REQUIRE(hyperPkg->getType() == PackageType::HYPERTEXT);
        REQUIRE(hyperPkg->showSenderAddress() == "10.0.0.1");
    }
}

TEST_CASE("Package conversion chain with IP addresses") {
    SECTION("Post -> File -> Hypertext conversion chain") {
        auto msg1 = make_unique<MessageDescriber>(6, "Hello!");
        unique_ptr<PostDescriber> postPkg = make_unique<PostPackage>("192.168.1.100", "192.168.1.200", 
                                                                    "alice123", move(msg1));
        

        auto filePkg = postPkg->convertToFile();
        REQUIRE(filePkg->getType() == PackageType::FILE);
        REQUIRE(filePkg->getCodeType() == CodeType::ASCII);
        REQUIRE(filePkg->getInfoType() == InfoType::DATA);

        auto hyperPkg = filePkg->convertToHypertext();
        REQUIRE(hyperPkg->getType() == PackageType::HYPERTEXT);
        REQUIRE(hyperPkg->getLinksCount() == 0);

        REQUIRE(postPkg->showSenderAddress() == "192.168.1.100");
        REQUIRE(filePkg->showSenderAddress() == "192.168.1.100");
        REQUIRE(hyperPkg->showSenderAddress() == "192.168.1.100");
        
        REQUIRE(postPkg->showReceiverAddress() == "192.168.1.200");
        REQUIRE(filePkg->showReceiverAddress() == "192.168.1.200");
        REQUIRE(hyperPkg->showReceiverAddress() == "192.168.1.200");
    }
}

TEST_CASE("Edge cases and error handling with IP addresses") {
    SECTION("Message with zero length") {
        MessageDescriber msg(0, "");
        REQUIRE(msg.getLength() == 0);
        REQUIRE(msg.getContent() == "");
    }

    SECTION("PostPackage with maximum username length") {
        string maxUser(20, 'x');
        auto msg = make_unique<MessageDescriber>(3, "abc");
        REQUIRE_NOTHROW(PostPackage("10.10.10.1", "10.10.10.2", maxUser, move(msg)));
    }

    SECTION("Multiple links in HypertextPackage") {
        auto msg = make_unique<MessageDescriber>(3, "abc");
        vector<unique_ptr<LinkDescriber>> links;
        for (int i = 0; i < 5; ++i) {
            links.push_back(make_unique<LinkDescriber>(ProtocolType::HTTP, 
                                                      "192.168.1." + to_string(i + 100)));
        }
        
        HypertextPackage pkg("172.16.0.1", "172.16.0.2",
                           CodeType::ASCII, InfoType::DATA,
                           move(msg), move(links));
        REQUIRE(pkg.getLinksCount() == 5);
        REQUIRE(pkg.showInfo().find("172.16.0.1") != string::npos);
    }

    SECTION("Self-assignment with IP addresses") {
        auto msg = make_unique<MessageDescriber>(3, "abc");
        PostPackage pkg("192.168.0.10", "192.168.0.20", "user", move(msg));
        pkg = pkg;
        REQUIRE(pkg.getUserName() == "user");
        REQUIRE(pkg.showSenderAddress() == "192.168.0.10");
    }

    SECTION("Different IP address formats"){
    REQUIRE_NOTHROW(PostPackage("127.0.0.1", "127.0.0.1", "local", 
                               make_unique<MessageDescriber>(3, "test")));
    REQUIRE_NOTHROW(PostPackage("10.0.0.1", "10.255.255.254", "user", 
                               make_unique<MessageDescriber>(3, "test")));
    REQUIRE_NOTHROW(PostPackage("172.16.0.1", "172.31.255.255", "user", 
                               make_unique<MessageDescriber>(3, "test")));
    REQUIRE_NOTHROW(PostPackage("192.168.0.1", "192.168.255.255", "user", 
                               make_unique<MessageDescriber>(3, "test")));
    }
}