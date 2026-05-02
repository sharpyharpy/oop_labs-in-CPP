#include "Packages.hpp"
#include <string>
#include <vector>
#include <memory>
#include <cstring>
#include <stdexcept>
#include <utility>

std::string to_string(PackageType t){
    switch (t){
        case PackageType::POST: return "POST";
        case PackageType::FILE: return "FILE";
        case PackageType::HYPERTEXT: return "HYPERTEXT";
    }
    return "UNKNOWN";
}

std::string to_string(CodeType t){
    switch (t){
        case CodeType::ASCII: return "ASCII";
        case CodeType::BIN: return "BIN";
    }
    return "UNKNOWN";
}

std::string to_string(InfoType t){
    switch (t){
        case InfoType::CONTROL: return "CONTROL";
        case InfoType::DATA: return "DATA";
    }
    return "UNKNOWN";
}

std::string to_string(ProtocolType t){
    switch (t){
        case ProtocolType::FTP: return "FTP";
        case ProtocolType::HTTP: return "HTTP";
    }
    return "UNKNOWN";
}

MessageDescriber::MessageDescriber()
    : length(0),
      content(std::make_unique<std::string>("")){
}

MessageDescriber::MessageDescriber(int len, const char* msg)
    : length(len){
    if (len < 0){
        throw std::invalid_argument("MessageDescriber: length < 0");
    }

    if (msg == nullptr && len > 0){
        throw std::invalid_argument("MessageDescriber: msg is null");
    }

    content = std::make_unique<std::string>(msg, static_cast<std::size_t>(length));
}

MessageDescriber::MessageDescriber(const MessageDescriber& other)
    : length(other.length){
    content = std::make_unique<std::string>(*other.content);
}

MessageDescriber& MessageDescriber::operator=(const MessageDescriber& other){
    if (this == &other){
        return *this;
    }

    length = other.length;
    content = std::make_unique<std::string>(*other.content);

    return *this;
}

MessageDescriber::MessageDescriber(MessageDescriber&&) noexcept = default;
MessageDescriber& MessageDescriber::operator=(MessageDescriber&&) noexcept = default;

int MessageDescriber::getLength() const{
    return length;
}

std::string MessageDescriber::getContent() const{
    return *content;
}

std::string MessageDescriber::getInfo() const{
    return "Message[length=" + std::to_string(length) + ", content=\"" + getContent() + "\"]";
}

LinkDescriber::LinkDescriber(ProtocolType prot, const std::string& server)
    : protocol(prot),
      server_name(server){
    if (server_name.empty()){
        throw std::invalid_argument("LinkDescriber: server_name is empty");
    }
}

ProtocolType LinkDescriber::getProtocol() const{
    return protocol;
}

std::string LinkDescriber::getServerName() const{
    return server_name;
}

std::string LinkDescriber::getInfo() const{
    return "Link[protocol=" + to_string(protocol) + ", server=" + server_name + "]";
}

PackageBase::PackageBase(const std::string& sender,
                         const std::string& receiver,
                         std::unique_ptr<MessageDescriber> msg)
    : sender_address(sender),
      receiver_address(receiver),
      message(std::move(msg)){
    if (sender_address.empty()){
        throw std::invalid_argument("PackageBase: sender_address is empty");
    }

    if (receiver_address.empty()){
        throw std::invalid_argument("PackageBase: receiver_address is empty");
    }

    if (!message){
        throw std::invalid_argument("PackageBase: message is null");
    }
}

PackageBase::PackageBase(const PackageBase& other)
    : sender_address(other.sender_address),
      receiver_address(other.receiver_address){
    if (other.message){
        message = std::make_unique<MessageDescriber>(*other.message);
    } else{
        message.reset();
    }
}

PackageBase& PackageBase::operator=(const PackageBase& other){
    if (this == &other){
        return *this;
    }

    sender_address = other.sender_address;
    receiver_address = other.receiver_address;

    if (other.message){
        message = std::make_unique<MessageDescriber>(*other.message);
    } else{
        message.reset();
    }

    return *this;
}

PackageBase::PackageBase(PackageBase&&) noexcept = default;
PackageBase& PackageBase::operator=(PackageBase&&) noexcept = default;

std::string PackageBase::showSenderAddress() const{
    return sender_address;
}

std::string PackageBase::showReceiverAddress() const{
    return receiver_address;
}

PackageType PackageBase::showPackageType() const{
    return getType();
}

std::string PackageBase::showAllInfo() const{
    return showInfo();
}

std::string PackageBase::getMessageInfo() const{
    if (message){
        return message->getInfo();
    }
    return "No message";
}

bool PackageBase::operator==(const PackageDescriber& other) const{
    if (showPackageType() != other.showPackageType()){
        return false;
    }
    if (showSenderAddress() != other.showSenderAddress()){
        return false;
    }
    if (showReceiverAddress() != other.showReceiverAddress()){
        return false;
    }
    return true;
}

PostPackage::PostPackage(const std::string& sender,
                         const std::string& receiver,
                         const std::string& user,
                         std::unique_ptr<MessageDescriber> msg)
    : PackageBase(sender, receiver, std::move(msg)),
      user_name(user){
    if (user_name.empty()){
        throw std::invalid_argument("PostPackage: user_name is empty");
    }

    if (user_name.size() > 20){
        throw std::length_error("PostPackage: user_name > 20 chars");
    }
}

PostPackage::PostPackage(const PostPackage& other)
    : PackageBase(other),
      user_name(other.user_name){}

PostPackage& PostPackage::operator=(const PostPackage& other){
    if (this == &other){
        return *this;
    }

    PackageBase::operator=(other);
    user_name = other.user_name;

    return *this;
}

PostPackage::PostPackage(PostPackage&&) noexcept = default;
PostPackage& PostPackage::operator=(PostPackage&&) noexcept = default;

PackageType PostPackage::getType() const{
    return PackageType::POST;
}

std::string PostPackage::showInfo() const{
    return "PostPackage[sender=" + sender_address +
           ", receiver=" + receiver_address +
           ", user=" + user_name +
           ", " + getMessageInfo() + "]";
}

std::string PostPackage::getUserName() const{
    return user_name;
}

std::unique_ptr<FileDescriber> PostPackage::convertToFile(){
    try {
        if (!message) {
            throw std::runtime_error("PostPackage::convertToFile: message is null");
        }

        auto newMsg = std::make_unique<MessageDescriber>(*message);

        return std::make_unique<FilePackage>(
            sender_address,
            receiver_address,
            CodeType::ASCII,
            InfoType::DATA,
            std::move(newMsg)
        );
    } catch (const std::exception& e) {
        throw std::runtime_error(std::string("PostPackage::convertToFile failed: ") + e.what());
    }
}

FilePackage::FilePackage(const std::string& sender,
                         const std::string& receiver,
                         CodeType code,
                         InfoType info,
                         std::unique_ptr<MessageDescriber> msg)
    : PackageBase(sender, receiver, std::move(msg)),
      code_type(code),
      info_type(info){}

FilePackage::FilePackage(const FilePackage& other)
    : PackageBase(other),
      code_type(other.code_type),
      info_type(other.info_type){}

FilePackage& FilePackage::operator=(const FilePackage& other){
    if (this == &other){
        return *this;
    }

    PackageBase::operator=(other);
    code_type = other.code_type;
    info_type = other.info_type;

    return *this;
}

FilePackage::FilePackage(FilePackage&&) noexcept = default;
FilePackage& FilePackage::operator=(FilePackage&&) noexcept = default;

PackageType FilePackage::getType() const{
    return PackageType::FILE;
}

std::string FilePackage::showInfo() const{
    return "FilePackage[sender=" + sender_address +
           ", receiver=" + receiver_address +
           ", code=" + to_string(code_type) +
           ", info=" + to_string(info_type) +
           ", " + getMessageInfo() + "]";
}

CodeType FilePackage::getCodeType() const{
    return code_type;
}

InfoType FilePackage::getInfoType() const{
    return info_type;
}

std::unique_ptr<HypertextDescriber> FilePackage::convertToHypertext(){
    try {
        if (!message){
            throw std::runtime_error("FilePackage::convertToHypertext: message is null");
        }
        auto newMsg = std::make_unique<MessageDescriber>(*message);

        std::vector<std::unique_ptr<LinkDescriber>> emptyLinks;

        return std::make_unique<HypertextPackage>(
            sender_address,
            receiver_address,
            code_type,
            info_type,
            std::move(newMsg),
            std::move(emptyLinks)
            );
    } catch (const std::exception& e){
        throw std::runtime_error(std::string("FilePackage::convertToHypertext failed: ") + e.what());
    }
}

HypertextPackage::HypertextPackage(const std::string& sender,
                                   const std::string& receiver,
                                   CodeType code,
                                   InfoType info,
                                   std::unique_ptr<MessageDescriber> msg,
                                   std::vector<std::unique_ptr<LinkDescriber>> linkList)
    : FilePackage(sender, receiver, code, info, std::move(msg)),
      links(std::move(linkList)){
    for (size_t i = 0; i < links.size(); i++){
        if (!links[i]){
            throw std::invalid_argument("HypertextPackage: null link");
        }
    }
}

HypertextPackage::HypertextPackage(const HypertextPackage& other)
    : FilePackage(other){
    links.reserve(other.links.size());

    for (size_t i = 0; i < other.links.size(); i++){
        links.push_back(std::make_unique<LinkDescriber>(*other.links[i]));
    }

    for (size_t i = 0; i < links.size(); i++){
        if (!links[i]){
            throw std::invalid_argument("HypertextPackage: null link");
        }
    }
}

HypertextPackage& HypertextPackage::operator=(const HypertextPackage& other){
    if (this == &other){
        return *this;
    }

    FilePackage::operator=(other);

    std::vector<std::unique_ptr<LinkDescriber>> tmp;
    tmp.reserve(other.links.size());

    for (size_t i = 0; i < other.links.size(); i++){
        tmp.push_back(std::make_unique<LinkDescriber>(*other.links[i]));
    }

    for (size_t i = 0; i < tmp.size(); i++){
        if (!tmp[i]){
            throw std::invalid_argument("HypertextPackage: null link");
        }
    }

    links = std::move(tmp);
    return *this;
}

HypertextPackage::HypertextPackage(HypertextPackage&&) noexcept = default;
HypertextPackage& HypertextPackage::operator=(HypertextPackage&&) noexcept = default;

PackageType HypertextPackage::getType() const {
    return PackageType::HYPERTEXT;
}

CodeType HypertextPackage::getCodeType() const{
    return FilePackage::getCodeType();
}

InfoType HypertextPackage::getInfoType() const{
    return FilePackage::getInfoType();
}

std::string HypertextPackage::showInfo() const{
    std::string linkInfoStr;

    for (std::size_t i = 0; i < links.size(); ++i){
        if (i){
            linkInfoStr += ", ";
        }
        linkInfoStr += links[i]->getInfo();
    }

    return "HypertextPackage[sender=" + sender_address +
           ", receiver=" + receiver_address +
           ", code=" + to_string(code_type) +
           ", info=" + to_string(info_type) +
           ", links_count=" + std::to_string(links.size()) +
           ", links=[" + linkInfoStr + "]" +
           ", " + getMessageInfo() + "]";
}

int HypertextPackage::getLinksCount() const{
    return static_cast<int>(links.size());
}

std::string HypertextPackage::getLinksInfo() const{
    std::string result;

    for (size_t i = 0; i < links.size(); i++){
        result += links[i]->getInfo();
        result += '\n';
    }

    return result;
}

std::unique_ptr<HypertextDescriber> HypertextPackage::convertToHypertext(){
    throw std::runtime_error("HypertextPackage cannot be converted to Hypertext");
}