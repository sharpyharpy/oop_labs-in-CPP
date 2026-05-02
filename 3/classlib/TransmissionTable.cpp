#include "TransmissionTable.hpp"
#include <string>
#include <memory>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <cstddef>

PackageWrap::PackageWrap() = default;

PackageWrap::PackageWrap(const std::shared_ptr<PackageDescriber>& p)
    : package(p){
    if (!package){
        throw std::invalid_argument("PackageHandle: package is null");
    }

    receiver = package->showReceiverAddress();
    type = package->showPackageType();

    if (receiver.empty()){
        throw std::invalid_argument("PackageHandle: receiverAddress is empty");
    }
}

PackageWrap::PackageWrap(const std::string& recv, PackageType t)
    : package(),
      receiver(recv),
      type(t){
    if (receiver.empty()){
        throw std::invalid_argument("PackageHandle(key): receiverAddress is empty");
    }
}

PackageDescriber* PackageWrap::get() const{
    return package.get();
}

bool PackageWrap::operator==(const PackageWrap& other) const{
    if (type != other.type){
        return false;
    }
    if (receiver != other.receiver){
        return false;
    }
    return true;
}

TransmissionTable::TransmissionTable()
    : server_name(),
      server_address(),
      table(){}

TransmissionTable::TransmissionTable(const std::string& server_name,
                  const std::string& server_address,
                  std::size_t table_size)
    : server_name(server_name),
      server_address(server_address),
      table(table_size){
    if (server_name.empty()){
        throw std::invalid_argument("TransmissionTable: server_name is empty");
    }
    if (server_address.empty()){
        throw std::invalid_argument("TransmissionTable: server_address is empty");
    }
}

std::string TransmissionTable::getServerName() const{
    return server_name;
}

std::string TransmissionTable::getServerAddress() const{
    return server_address;
}

TransmissionTable::const_iterator TransmissionTable::begin() const noexcept{
    return table.begin();
}

TransmissionTable::const_iterator TransmissionTable::end() const noexcept{
    return table.end();
}

std::size_t TransmissionTable::size() const noexcept{
    return table.size();
}

void TransmissionTable::addPackage(const std::shared_ptr<PackageDescriber>& package){
    if (!package){
        throw std::invalid_argument("TransmissionTable::addPackage: package is null");
    }

    PackageWrap value(package);
    table.insert(value);
}

void TransmissionTable::addPackage(std::unique_ptr<PackageDescriber> package){
    if (!package){
        throw std::invalid_argument("TransmissionTable::addPackage(unique_ptr): package is null");
    }

    std::shared_ptr<PackageDescriber> sp(std::move(package));
    addPackage(sp);
}

std::shared_ptr<PackageDescriber> TransmissionTable::findPackage(const std::string& receiver_address, PackageType type) const{
    PackageWrap key(receiver_address, type);

    auto it = table.find(key);
    if (it == table.end()){
        return nullptr;
    }

    return it->package;
}

bool TransmissionTable::removePackage(const std::string& receiver_address, PackageType type){
    PackageWrap key(receiver_address, type);

    std::size_t removed = table.erase(key);
    if (removed == 0){
        return false;
    }

    return true;
}

void TransmissionTable::showTable(std::ostream& os) const{
    os << "TransmissionTable[server_name=" << server_name
       << ", server_address=" << server_address
       << ", size=" << table.size() << "]\n";

    for (auto it = table.begin(); it != table.end(); ++it){
        PackageDescriber* p = it->get();
        if (!p){
            os << "  <null package>\n";
        } else{
            os << "  " << p->showAllInfo() << "\n";
        }
    }
}

std::shared_ptr<PackageDescriber> TransmissionTable::extractPackage(const std::string& receiver_address, PackageType type){
    PackageWrap key(receiver_address, type);

    auto it = table.find(key);
    if (it == table.end()){
        return nullptr;
    }

    std::shared_ptr<PackageDescriber> result = it->package;

    const_iterator cit(it);
    table.erase(cit);

    return result;
}