#include "NetServer.hpp"
#include <string>
#include <memory>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <vector>
#include <mutex>
#include <algorithm>

NetServer::NetServer(const std::string& server_name,
          const std::string& server_address,
          std::size_t table_size)
    : table(server_name, server_address, table_size){}

std::string NetServer::getServerName() const{
    return table.getServerName();
}

std::string NetServer::getServerAddress() const{
    return table.getServerAddress();
}

void NetServer::pushPackage(const std::shared_ptr<PackageDescriber>& package){
    if (!package){
        throw std::invalid_argument("NetServer::pushPackage: package is null");
    }

    table.addPackage(package);
}

void NetServer::pushPackage(std::unique_ptr<PackageDescriber> package){
    if (!package){
        throw std::invalid_argument("NetServer::pushPackage(unique_ptr): package is null");
    }

    table.addPackage(std::move(package));
}

std::shared_ptr<PackageDescriber> NetServer::popByReceiverWithPriority(const std::string& receiver_address){
    if (receiver_address.empty()){
        throw std::invalid_argument("NetServer::popByReceiverWithPriority: receiver_address is empty");
    }

    std::shared_ptr<PackageDescriber> p;

    p = table.extractPackage(receiver_address, PackageType::HYPERTEXT);
    if (p){
        return p;
    }

    p = table.extractPackage(receiver_address, PackageType::FILE);
    if (p){
        return p;
    }

    p = table.extractPackage(receiver_address, PackageType::POST);
    if (p){
        return p;
    }

    return nullptr;
}

std::shared_ptr<PackageDescriber> NetServer::peekByReceiverWithPriority(const std::string& receiver_address) const{
    if (receiver_address.empty()){
        throw std::invalid_argument("NetServer::peekByReceiverWithPriority: receiver_address is empty");
    }

    std::shared_ptr<PackageDescriber> p;

    p = table.findPackage(receiver_address, PackageType::HYPERTEXT);
    if (p){
        return p;
    }

    p = table.findPackage(receiver_address, PackageType::FILE);
    if (p){
        return p;
    }

    p = table.findPackage(receiver_address, PackageType::POST);
    if (p){
        return p;
    }

    return nullptr;
}

void NetServer::showAllSenders(std::ostream& os) const{
    os << "Senders in server table: " << getServerName()
       << " (" << getServerAddress() << ")\n";

    for (auto it = table.begin(); it != table.end(); ++it){
        if (!it->package){
            continue;
        }

        os << "  sender=" << it->package->showSenderAddress()
           << ", receiver=" << it->package->showReceiverAddress()
           << ", type=" << to_string(it->package->showPackageType())
           << "\n";
    }
}

NetServer::TypePercent NetServer::calcPercentage() const{
    std::size_t c_post = 0;
    std::size_t c_file = 0;
    std::size_t c_hyper = 0;

    for (auto it = table.begin(); it != table.end(); ++it){
        if (!it->package){
            continue;
        }

        PackageType t = it->package->showPackageType();

        if (t == PackageType::POST){
            ++c_post;
        } else{
            if (t == PackageType::FILE){
                ++c_file;
            } else{
                if (t == PackageType::HYPERTEXT){
                    ++c_hyper;
                }
            }
        }
    }

    TypePercent out;

    const std::size_t total = c_post + c_file + c_hyper;
    if (total == 0){
        return out;
    }

    out.post = 100.0 * static_cast<double>(c_post) / static_cast<double>(total);
    out.file = 100.0 * static_cast<double>(c_file) / static_cast<double>(total);
    out.hypertext = 100.0 * static_cast<double>(c_hyper) / static_cast<double>(total);

    return out;
}

void NetServer::showTransmissionTable(std::ostream& os) const{
    table.showTable(os);
}

std::shared_ptr<PackageDescriber> NetServer::findPackage(const std::string& receiver_address, PackageType type) const{
    return table.findPackage(receiver_address, type);
}

bool NetServer::removePackage(const std::string& receiver_address, PackageType type){
    return table.removePackage(receiver_address, type);
}

NetServer::TypePercent NetServer::calcPercentageMT() const {
    const auto total_size = table.size();
    if (total_size == 0) {
        return TypePercent{};
    }

    auto num_threads = (std::thread::hardware_concurrency());
    if (num_threads == 0) {
        num_threads = 4;
    }
    
    if (total_size < 100) {
        num_threads = 1;
    }

    std::size_t chunk_size = total_size / num_threads + 1;

    std::vector<std::thread> threads;
    threads.reserve(num_threads);

    std::vector<std::size_t> thread_counts(num_threads * 3, 0);

    std::mutex mtx;
    

    std::vector<std::pair<TransmissionTable::const_iterator,TransmissionTable::const_iterator>> chunk_ranges;
    chunk_ranges.reserve(num_threads);
    
    auto current = table.begin();
    
    for (unsigned i = 0; i < num_threads; ++i) {
        if (current == table.end()) {
            break;
        }

        auto chunk_start = current;

        auto chunk_end = table.table.advance(current, chunk_size);

        chunk_ranges.emplace_back(chunk_start, chunk_end);

        current = chunk_end;
    }
    
    int actual_threads = chunk_ranges.size();

    for (int i = 0; i < actual_threads; ++i) {
        threads.emplace_back(
            [i, &chunk_ranges, &thread_counts, &mtx]() {
                auto [start_it, end_it] = chunk_ranges[i];

                std::size_t local_post = 0;
                std::size_t local_file = 0;
                std::size_t local_hyper = 0;

                for (auto it = start_it; it != end_it; ++it) {
                    if (!it->package) {
                        continue;
                    }
                    
                    PackageType t = it->package->showPackageType();
                    
                    if (t == PackageType::POST) {
                        ++local_post;
                    } else if (t == PackageType::FILE) {
                        ++local_file;
                    } else if (t == PackageType::HYPERTEXT) {
                        ++local_hyper;
                    }
                }

                {
                    std::lock_guard<std::mutex> lock(mtx);
                    thread_counts[i * 3] = local_post;
                    thread_counts[i * 3 + 1] = local_file;
                    thread_counts[i * 3 + 2] = local_hyper;
                }
            }
        );
    }
   
    for (auto& t : threads) {
        t.join();
    }

    std::size_t c_post = 0;
    std::size_t c_file = 0;
    std::size_t c_hyper = 0;
    
    for (int i = 0; i < actual_threads; ++i) {
        c_post += thread_counts[i * 3];
        c_file += thread_counts[i * 3 + 1];
        c_hyper += thread_counts[i * 3 + 2];
    }

    TypePercent out;
    std::size_t total = c_post + c_file + c_hyper;
    
    if (total == 0) {
        return out;
    }

    out.post = 100.0 * static_cast<double>(c_post) / static_cast<double>(total);
    out.file = 100.0 * static_cast<double>(c_file) / static_cast<double>(total);
    out.hypertext = 100.0 * static_cast<double>(c_hyper) / static_cast<double>(total);
    
    return out;
}
