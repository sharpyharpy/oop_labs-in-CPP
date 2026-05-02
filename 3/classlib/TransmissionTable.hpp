#ifndef TRANSMISSIONTABLE_HPP
#define TRANSMISSIONTABLE_HPP

#include <string>
#include <memory>
#include <iostream>
#include <stdexcept>
#include <utility>
#include <cstddef>
#include <functional>

#include "Packages.hpp"
#include "CustomTable.hpp"


/**
 * @brief Structure wrapping a package with its metadata for table storage
 * 
 * Contains the package itself along with its receiver address and type
 * for efficient lookup and comparison operations.
 */
struct PackageWrap{
    std::shared_ptr<PackageDescriber> package; ///< Shared pointer to the package

    std::string receiver; ///< Receiver address extracted from the package
    PackageType type{};  ///< Package type extracted from the package
    
    /**
     * @brief Construct an empty PackageWrap
     */
    PackageWrap();
    
    /**
     * @brief Construct a PackageWrap from a shared pointer to a package
     * 
     * Extracts receiver address and type from the provided package.
     * 
     * @param p Shared pointer to the package
     * @throws std::invalid_argument if package is null or receiver address is empty
     */
    explicit PackageWrap(const std::shared_ptr<PackageDescriber>& p);
    
    /**
     * @brief Construct a PackageWrap from receiver address and type (key-only)
     * 
     * Used for searching packages without having the package object.
     * 
     * @param recv Receiver address
     * @param t Package type
     * @throws std::invalid_argument if receiver address is empty
     */
    PackageWrap(const std::string& recv, PackageType t);
    
    /**
     * @brief Get raw pointer to the package
     * 
     * @return PackageDescriber* - raw pointer to the package or nullptr
     */
    PackageDescriber* get() const;
    
    /**
     * @brief Compare two PackageWrap objects for equality
     * 
     * Compares only receiver address and type, not the package content.
     * 
     * @param other PackageWrap to compare with
     * @return true - if receiver and type are equal
     * @return false - otherwise
     */
    bool operator==(const PackageWrap& other) const;
};

namespace std{
    /**
     * @brief Hash specialization for PackageWrap
     * 
     * Enables PackageWrap to be used as a key in hash-based containers.
     */
    template<>
    struct hash<PackageWrap>{
        /**
         * @brief Compute hash value for a PackageWrap
         * 
         * Combines hash of receiver address and package type.
         * 
         * @param h PackageWrap to hash
         * @return size_t - computed hash value
         */
        size_t operator()(const PackageWrap& h) const noexcept{
            const size_t h1 = std::hash<std::string>{}(h.receiver);
            const size_t h2 = std::hash<int>{}(static_cast<int>(h.type));

            return h1 * 37 + h2;
        }
    };
}

class NetServer;


/**
 * @brief Class representing a transmission table for storing and managing network packages
 * 
 * The TransmissionTable uses a custom hash table (CustomTable) to store packages
 * indexed by receiver address and package type. It provides efficient insertion,
 * lookup, and removal operations.
 */
class TransmissionTable{
    public:
    typedef CustomTable<PackageWrap, std::hash<PackageWrap>> table_type; ///< Type of underlying table
    typedef typename table_type::iterator iterator; ///< Iterator type
    typedef typename table_type::const_iterator const_iterator; ///< Const iterator type

    private:
    std::string server_name; ///< Name of the server owning this table
    std::string server_address; ///< Network address of the server
    table_type table; ///< Underlying custom hash table storing packages
    friend class NetServer;

    public:
    /**
     * @brief Construct an empty TransmissionTable with default settings
     */
    TransmissionTable();

    /**
     * @brief Construct a TransmissionTable with specified server info and size
     * 
     * @param server_name Name of the server
     * @param server_address Network address of the server
     * @param table_size Initial size of the underlying table (default: 8)
     * @throws std::invalid_argument if server_name or server_address is empty
     */
    TransmissionTable(const std::string& server_name,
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
     * @brief Get const iterator to the beginning of the table
     * 
     * @return const_iterator - iterator to first element
     */
    const_iterator begin() const noexcept;
    
    /**
     * @brief Get const iterator to the end of the table
     * 
     * @return const_iterator - iterator past last element
     */
    const_iterator end() const noexcept;
    
    /**
     * @brief Get number of packages in the table
     * 
     * @return std::size_t - number of stored packages
     */
    std::size_t size() const noexcept;

    /**
     * @brief Add a package to the table using shared pointer
     * 
     * @param package Shared pointer to the package to add
     * @throws std::invalid_argument if package is null
     */
    void addPackage(const std::shared_ptr<PackageDescriber>& package);
    
    /**
     * @brief Add a package to the table using unique pointer
     * 
     * @param package Unique pointer to the package to add
     * @throws std::invalid_argument if package is null
     */
    void addPackage(std::unique_ptr<PackageDescriber> package);

    
    /**
     * @brief Find a package by receiver address and type (without removal)
     * 
     * @param receiver_address Receiver address to search for
     * @param type Package type to match
     * @return std::shared_ptr<PackageDescriber> - found package or nullptr
     */
    std::shared_ptr<PackageDescriber> findPackage(const std::string& receiver_address, PackageType type) const;
    
    /**
     * @brief Remove a package by receiver address and type
     * 
     * @param receiver_address Receiver address of package to remove
     * @param type Package type to match
     * @return true - if package was found and removed
     * @return false - if package was not found
     */
    bool removePackage(const std::string& receiver_address, PackageType type);
    
    /**
     * @brief Display complete table contents
     * 
     * Shows server information and all stored packages with their details.
     * 
     * @param os Output stream for display (default: std::cout)
     */
    void showTable(std::ostream& os = std::cout) const;
    
    /**
     * @brief Extract and remove a package by receiver address and type
     * 
     * Similar to findPackage but also removes the package from the table.
     * 
     * @param receiver_address Receiver address to search for
     * @param type Package type to match
     * @return std::shared_ptr<PackageDescriber> - extracted package or nullptr
     */
    std::shared_ptr<PackageDescriber> extractPackage(const std::string& receiver_address, PackageType type);
};

#endif
