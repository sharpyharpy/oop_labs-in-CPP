#ifndef NETSERVER_HPP
#define NETSERVER_HPP

#include <string>
#include <memory>
#include <iostream>
#include <stdexcept>
#include "TransmissionTable.hpp"

/**
 * @brief Class representing a network server for handling and storing network packets
 * 
 * The server manages a transmission table containing packages of various types,
 * providing methods for adding, extracting, searching, and analyzing packages,
 * with support for multi-threaded statistical calculations.
 */
class NetServer{
public:
    /**
     * @brief Structure for storing percentage distribution of packages by type
     */
    struct TypePercent{
        double post = 0.0;
        double file = 0.0;
        double hypertext = 0.0;
    };

private:
    TransmissionTable table; ///< Transmission table storing server packages

public:
    /**
     * @brief Construct a new NetServer object
     * 
     * @param server_name     Name of the server
     * @param server_address  Network address of the server
     * @param table_size      Initial size of the transmission table (default: 8)
     */
    NetServer(const std::string& server_name,
              const std::string& server_address,
              std::size_t table_size = 8);
    
    /**
     * @brief Get the server name
     * 
     * @return std::string - server name
     */
    std::string getServerName() const;
    
    /**
     * @brief Get the server address
     * 
     * @return std::string - server network address
     */
    std::string getServerAddress() const;
    
    /**
     * @brief Add a package to the server using shared pointer
     * 
     * @param package Shared pointer to the package to add
     * @throws std::invalid_argument if package is null
     */
    void pushPackage(const std::shared_ptr<PackageDescriber>& package);
    
    /**
     * @brief Add a package to the server using unique pointer
     * 
     * @param package Unique pointer to the package to add
     * @throws std::invalid_argument if package is null
     */
    void pushPackage(std::unique_ptr<PackageDescriber> package);
    
    /**
     * @brief Extract and remove a package for a specific receiver with priority order
     * Priority: HYPERTEXT > FILE > POST
     * 
     * @param receiver_address Address of the receiver
     * @return std::shared_ptr<PackageDescriber> - extracted package or nullptr if none found
     * @throws std::invalid_argument if receiver_address is empty
     */
    std::shared_ptr<PackageDescriber> popByReceiverWithPriority(const std::string& receiver_address);
    
    /**
     * @brief Peek at a package for a specific receiver with priority order (without removal)
     * Priority: HYPERTEXT > FILE > POST
     * 
     * @param receiver_address Address of the receiver
     * @return std::shared_ptr<PackageDescriber> - found package or nullptr if none found
     * @throws std::invalid_argument if receiver_address is empty
     */
    std::shared_ptr<PackageDescriber> peekByReceiverWithPriority(const std::string& receiver_address) const;
    
    /**
     * @brief Display all senders and their packages in the server table
     * 
     * @param os Output stream to display to (default: std::cout)
     */
    void showAllSenders(std::ostream& os = std::cout) const;
    
    /**
     * @brief Calculate percentage distribution of package types (single-threaded)
     * 
     * @return TypePercent - structure containing percentages for each package type
     */
    TypePercent calcPercentage() const;
    
    /**
     * @brief Display the complete transmission table
     * 
     * @param os Output stream to display to (default: std::cout)
     */
    void showTransmissionTable(std::ostream& os = std::cout) const;
    
    /**
     * @brief Find a specific package by receiver address and type (without removal)
     * 
     * @param receiver_address Address of the receiver
     * @param type Type of package to find
     * @return std::shared_ptr<PackageDescriber> - found package or nullptr if not found
     */
    std::shared_ptr<PackageDescriber> findPackage(const std::string& receiver_address, PackageType type) const;
    
    /**
     * @brief Remove a specific package by receiver address and type
     * 
     * @param receiver_address Address of the receiver
     * @param type Type of package to remove
     * @return true - if package was found and removed
     * @return false - if package was not found
     */
    bool removePackage(const std::string& receiver_address, PackageType type);
    
    /**
     * @brief Calculate percentage distribution of package types using multi-threading
     * 
     * @return TypePercent - structure containing percentages for each package type
     */
    NetServer::TypePercent calcPercentageMT() const;
};

#endif
