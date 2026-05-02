#include "ServerService.hpp"
#include <string>
#include <memory>
#include <stdexcept>
#include <sstream>
#include <limits>
#include <vector>
#include <iostream>

ServerService::ServerService(NetServer& server) : server(server){}

void ServerService::addPackageFromStream(std::istream& is){
    auto p = readPackage(is);
    if (!p){
        throw std::runtime_error("ServerService::addPackageFromStream: no package data");
    }
    server.pushPackage(std::move(p));
}

std::shared_ptr<PackageDescriber> ServerService::findPackage(const std::string& receiver, PackageType type) const{
    return server.findPackage(receiver, type);
}

bool ServerService::removePackage(const std::string& receiver, PackageType type){
    return server.removePackage(receiver, type);
}

std::shared_ptr<PackageDescriber> ServerService::popByReceiverWithPriority(const std::string& receiver){
    return server.popByReceiverWithPriority(receiver);
}

std::shared_ptr<PackageDescriber> ServerService::findByReceiverWithPriority(const std::string& receiver) const{
    return server.peekByReceiverWithPriority(receiver);
}

void ServerService::showAllSenders(std::ostream& os) const{
    server.showAllSenders(os);
}

NetServer::TypePercent ServerService::calcPercent() const{
    return server.calcPercentage();
}

void ServerService::showTable(std::ostream& os) const{
    server.showTransmissionTable(os);
}

std::unique_ptr<PackageDescriber> ServerService::readPackage(std::istream& is) const{
    std::string type_str;
    if (!(is >> type_str)){
        return nullptr;
    }

    PackageType pt = parsePackageType(type_str);

    std::string sender;
    std::string receiver;
    if (!(is >> sender >> receiver)){
        throw std::runtime_error("readPackage: failed to read sender/receiver");
    }

    if (pt == PackageType::POST){
        std::string user;
        if (!(is >> user)){
            throw std::runtime_error("readPackage: failed to read user_name");
        }

        int len = 0;
        if (!(is >> len)){
            throw std::runtime_error("readPackage: failed to read message length");
        }

        std::string msg = readExactMessage(is, len);
        auto md = std::make_unique<MessageDescriber>(len, msg.c_str());

        return std::make_unique<PostPackage>(sender, receiver, user, std::move(md));
    }

    if (pt == PackageType::FILE){
        std::string code_str;
        std::string info_str;

        if (!(is >> code_str >> info_str)){
            throw std::runtime_error("readPackage: failed to read code/info");
        }

        CodeType ct = parseCodeType(code_str);
        InfoType it = parseInfoType(info_str);

        int len = 0;
        if (!(is >> len)){
            throw std::runtime_error("readPackage: failed to read message length");
        }

        std::string msg = readExactMessage(is, len);
        auto md = std::make_unique<MessageDescriber>(len, msg.c_str());

        return std::make_unique<FilePackage>(sender, receiver, ct, it, std::move(md));
    }

    std::string code_str;
    std::string info_str;

    if (!(is >> code_str >> info_str)){
        throw std::runtime_error("readPackage: failed to read code/info");
    }

    CodeType ct = parseCodeType(code_str);
    InfoType it = parseInfoType(info_str);

    int len = 0;
    if (!(is >> len)){
        throw std::runtime_error("readPackage: failed to read message length");
    }

    std::string msg = readExactMessage(is, len);

    int links_count = 0;
    if (!(is >> links_count)){
        throw std::runtime_error("readPackage: failed to read links_count");
    }
    if (links_count < 0){
        throw std::invalid_argument("readPackage: links_count < 0");
    }

    std::vector<std::unique_ptr<LinkDescriber>> links;
    links.reserve(static_cast<std::size_t>(links_count));

    for (int i = 0; i < links_count; ++i){
        std::string prot_str;
        std::string server_name;

        if (!(is >> prot_str >> server_name)){
            throw std::runtime_error("readPackage: failed to read link");
        }

        ProtocolType prot = parseProtocolType(prot_str);
        links.push_back(std::make_unique<LinkDescriber>(prot, server_name));
    }

    auto md = std::make_unique<MessageDescriber>(len, msg.c_str());
    return std::make_unique<HypertextPackage>(sender, receiver, ct, it, std::move(md), std::move(links));
}

PackageType ServerService::parsePackageType(const std::string& s) const{
    if (s == "POST"){
        return PackageType::POST;
    }
    if (s == "FILE"){
        return PackageType::FILE;
    }
    if (s == "HYPERTEXT"){
        return PackageType::HYPERTEXT;
    }
    throw std::invalid_argument("readPackage: unknown PackageType: " + s);
}

CodeType ServerService::parseCodeType(const std::string& s) const{
    if (s == "ASCII"){
        return CodeType::ASCII;
    }
    if (s == "BIN"){
        return CodeType::BIN;
    }
    throw std::invalid_argument("readPackage: unknown CodeType: " + s);
}

InfoType ServerService::parseInfoType(const std::string& s) const{
    if (s == "CONTROL"){
        return InfoType::CONTROL;
    }
    if (s == "DATA"){
        return InfoType::DATA;
    }
    throw std::invalid_argument("readPackage: unknown InfoType: " + s);
}

ProtocolType ServerService::parseProtocolType(const std::string& s) const{
    if (s == "FTP"){
        return ProtocolType::FTP;
    }
    if (s == "HTTP"){
        return ProtocolType::HTTP;
    }
    throw std::invalid_argument("readPackage: unknown ProtocolType: " + s);
}

std::string ServerService::readExactMessage(std::istream& is, int len) const{
    if (len < 0){
        throw std::invalid_argument("readExactMessage: len < 0");
    }

    char ch = '\0';
    is.get(ch);
    if (!is){
        throw std::runtime_error("readExactMessage: stream error after length");
    }

    std::string msg;
    msg.reserve(static_cast<std::size_t>(len));

    if (len == 0){
        return msg;
    }

    if (ch != ' ' && ch != '\n' && ch != '\r' && ch != '\t'){
        msg.push_back(ch);
    }

    while (static_cast<int>(msg.size()) < len){
        char c = '\0';
        is.get(c);
        if (!is){
            throw std::runtime_error("readExactMessage: unexpected EOF in message");
        }
        msg.push_back(c);
    }

    return msg;
}