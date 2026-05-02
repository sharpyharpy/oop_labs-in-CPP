#ifndef SERVERSERVICE_HPP
#define SERVERSERVICE_HPP

#include <string>
#include <memory>
#include <stdexcept>
#include <sstream>
#include <limits>
#include <vector>
#include <iostream>
#include "NetServer.hpp"

/**
 * @brief Service layer class providing high-level operations for server management
 * 
 */
class ServerService{
    private:
    NetServer& server; ///< Reference to the underlying network server

    public:
    /**
     * @brief Construct a new Server Service object
     * 
     * @param server Reference to the NetServer instance to operate on
     */
    explicit ServerService(NetServer& server);

    /**
     * @brief Read and add a package from an input stream
     * 
     * Parses package data from stream and adds it to the server.
     * 
     * @param is Input stream containing package data
     * @throws std::runtime_error if no package data is found or parsing fails
     */
    void addPackageFromStream(std::istream& is);
    
    /**
     * @brief Find a package by receiver address and type
     * 
     * @param receiver Receiver address to search for
     * @param type Package type to match
     * @return std::shared_ptr<PackageDescriber> - found package or nullptr
     */
    std::shared_ptr<PackageDescriber> findPackage(const std::string& receiver, PackageType type) const;
    
    /**
     * @brief Remove a package by receiver address and type
     * 
     * @param receiver Receiver address of package to remove
     * @param type Package type to match
     * @return true - if package was found and removed
     * @return false - if package was not found
     */
    bool removePackage(const std::string& receiver, PackageType type);
    
    /**
     * @brief Extract and remove a package by receiver address with priority
     * 
     * Priority order: HYPERTEXT > FILE > POST
     * 
     * @param receiver Receiver address to search for
     * @return std::shared_ptr<PackageDescriber> - extracted package or nullptr
     */ 
    std::shared_ptr<PackageDescriber> popByReceiverWithPriority(const std::string& receiver);
    
    /**
     * @brief Find a package by receiver address with priority (without removal)
     * 
     * Priority order: HYPERTEXT > FILE > POST
     * 
     * @param receiver Receiver address to search for
     * @return std::shared_ptr<PackageDescriber> - found package or nullptr
     */
    std::shared_ptr<PackageDescriber> findByReceiverWithPriority(const std::string& receiver) const;
    
    /**
     * @brief Display all senders and their packages in the server
     * 
     * @param os Output stream for displaying results
     */
    void showAllSenders(std::ostream& os) const;
    
    /**
     * @brief Calculate percentage distribution of package types
     * 
     * @return NetServer::TypePercent - structure with percentages for each package type
     */
    NetServer::TypePercent calcPercent() const;
    
    /**
     * @brief Display the complete transmission table
     * 
     * @param os Output stream for displaying results
     */
    void showTable(std::ostream& os) const;

    /**
     * @brief Read and parse a package from an input stream
     * 
     * Parses package data according to format: type sender receiver [additional fields]
     * Supports all package types: POST, FILE, HYPERTEXT
     * 
     * @param is Input stream containing package data
     * @return std::unique_ptr<PackageDescriber> - parsed package or nullptr on EOF
     * @throws std::runtime_error if parsing fails due to invalid format
     * @throws std::invalid_argument if any data is invalid
     */
    std::unique_ptr<PackageDescriber> readPackage(std::istream& is) const;

    private:
    /**
     * @brief Parse string to PackageType enum
     * 
     * @param s String representation of package type
     * @return PackageType - parsed package type
     * @throws std::invalid_argument if string is not a valid PackageType
     */
    PackageType parsePackageType(const std::string& s) const;
    
    /**
     * @brief Parse string to CodeType enum
     * 
     * @param s String representation of code type
     * @return CodeType - parsed code type
     * @throws std::invalid_argument if string is not a valid CodeType
     */
    CodeType parseCodeType(const std::string& s) const;
    
    /**
     * @brief Parse string to InfoType enum
     * 
     * @param s String representation of information type
     * @return InfoType - parsed information type
     * @throws std::invalid_argument if string is not a valid InfoType
     */
    InfoType parseInfoType(const std::string& s) const;
    
    /**
     * @brief Parse string to ProtocolType enum
     * 
     * @param s String representation of protocol type
     * @return ProtocolType - parsed protocol type
     * @throws std::invalid_argument if string is not a valid ProtocolType
     */
    ProtocolType parseProtocolType(const std::string& s) const;
    
    /**
     * @brief Read exact number of characters from input stream as a message
     * 
     * Reads exactly 'len' characters from the stream, handling whitespace appropriately.
     * 
     * @param is Input stream to read from
     * @param len Number of characters to read
     * @return std::string - read message
     * @throws std::invalid_argument if len < 0
     * @throws std::runtime_error if stream fails or EOF is reached before reading len characters
     */
    std::string readExactMessage(std::istream& is, int len) const;
};

#endif