#include "ServerView.hpp"
#include <iostream>
#include <string>
#include <limits>

void ServerView::showHeader(std::ostream& os, const NetServer& server) const{
    os << "=== NetServer ===\n";
    os << "Name: " << server.getServerName() << "\n";
    os << "Address: " << server.getServerAddress() << "\n\n";
}

void ServerView::showMenu(std::ostream& os) const{
    os << "Menu:\n";
    os << "  1) Add package (from one line)\n";
    os << "  2) Find package by receiver+type\n";
    os << "  3) Remove package by receiver+type\n";
    os << "  4) Pop by receiver with priority (HYPERTEXT > FILE > POST)\n";
    os << "  5) Find by receiver with priority (no delete)\n";
    os << "  6) Show all senders\n";
    os << "  7) Show percent of package types\n";
    os << "  8) Show transmission table\n";
    os << "  0) Exit\n";
}

int ServerView::readMenuChoice(std::istream& is, std::ostream& os) const{
    os << "\nChoose: ";
    int x = -1;
    is >> x;

    if (!is){
        is.clear();
        is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        return -1;
    }

    is.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
    return x;
}

void ServerView::showAddPackageFormat(std::ostream& os) const{
    os << "\nEnter package in one line.\n";
    os << "Formats:\n";
    os << "  POST <sender> <receiver> <user_name> <len> <message...len chars>\n";
    os << "  FILE <sender> <receiver> <ASCII|BIN> <CONTROL|DATA> <len> <message...len chars>\n";
    os << "  HYPERTEXT <sender> <receiver> <ASCII|BIN> <CONTROL|DATA> <len> <message...len chars> <links_count> (<FTP|HTTP> <server_name>)*\n";
    os << "Example:\n";
    os << "  POST 1.1.1.1 2.2.2.2 user 11 Hello World\n";
    os << "Note: message is read as exact <len> chars after <len>.\n\n";
    os << "Input: ";
}

std::string ServerView::askReceiver(std::istream& is, std::ostream& os) const{
    os << "Receiver: ";
    std::string s;
    std::getline(is, s);
    return s;
}

PackageType ServerView::askType(std::istream& is, std::ostream& os) const{
    os << "Type (POST/FILE/HYPERTEXT): ";
    std::string s;
    std::getline(is, s);

    if (s == "POST"){
        return PackageType::POST;
    }
    if (s == "FILE"){
        return PackageType::FILE;
    }
    if (s == "HYPERTEXT"){
        return PackageType::HYPERTEXT;
    }

    throw std::invalid_argument("Unknown package type: " + s);
}

void ServerView::showPackage(std::ostream& os, const std::shared_ptr<PackageDescriber>& p) const{
    if (!p){
        os << "Result: <not found>\n";
        return;
    }
    os << "Result:\n";
    os << p->showAllInfo() << "\n";
}

void ServerView::showBoolResult(std::ostream& os, bool ok) const{
    if (ok){
        os << "OK\n";
    } else{
        os << "Not found\n";
    }
}

void ServerView::showPercent(std::ostream& os, const NetServer::TypePercent& tp) const{
    os << "Percent:\n";
    os << "  POST: " << tp.post << "%\n";
    os << "  FILE: " << tp.file << "%\n";
    os << "  HYPERTEXT: " << tp.hypertext << "%\n";
}

void ServerView::showError(std::ostream& os, const std::string& msg) const{
    os << "ERROR: " << msg << "\n";
}

void ServerView::showMessage(std::ostream& os, const std::string& msg) const{
    os << msg << "\n";
}
