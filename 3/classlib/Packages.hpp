#ifndef PACKAGES_HPP
#define PACKAGES_HPP

#include <string>
#include <vector>
#include <memory>
#include <cstring>
#include <stdexcept>
#include <utility>

class FilePackage;
class HypertextPackage;

/**
 * @brief Enumeration of possible package types
 */
enum class PackageType { POST, FILE, HYPERTEXT };

/**
 * @brief Enumeration of possible code types
 */
enum class CodeType { ASCII, BIN };

/**
 * @brief Enumeration of possible information types
 */
enum class InfoType { CONTROL, DATA };

/**
 * @brief Enumeration of possible protocol types
 */
enum class ProtocolType { FTP, HTTP };

/**
 * @brief Convert PackageType to string representation
 * 
 * @param t Package type to convert
 * @return std::string - string representation of the package type
 */
std::string to_string(PackageType t);

/**
 * @brief Convert CodeType to string representation
 * 
 * @param t Code type to convert
 * @return std::string - string representation of the code type
 */
std::string to_string(CodeType t);

/**
 * @brief Convert InfoType to string representation
 * 
 * @param t Information type to convert
 * @return std::string - string representation of the information type
 */
std::string to_string(InfoType t);

/**
 * @brief Convert ProtocolType to string representation
 * 
 * @param t Protocol type to convert
 * @return std::string - string representation of the protocol type
 */
std::string to_string(ProtocolType t);


/**
 * @brief Base interface for all package types
 */
class PackageDescriber {
public:
    virtual ~PackageDescriber() = default;

    /**
     * @brief Get the sender address
     * 
     * @return std::string - sender address
     */
    virtual std::string showSenderAddress() const = 0;
    
    /**
     * @brief Get the receiver address
     * 
     * @return std::string - receiver address
     */
    virtual std::string showReceiverAddress() const = 0;
    
    /**
     * @brief Get the package type
     * 
     * @return PackageType - type of the package
     */
    virtual PackageType showPackageType() const = 0;
    
    /**
     * @brief Get complete information about the package as a string
     * 
     * @return std::string - formatted package information
     */
    virtual std::string showAllInfo() const = 0;
};

class FileDescriber;
class HypertextDescriber;

/**
 * @brief Interface for POST type packages
 */
class PostDescriber : public virtual PackageDescriber {
public:
    /**
     * @brief Get the user name associated with the post
     * 
     * @return std::string - user name
     */
    virtual std::string getUserName() const = 0;
    
    /**
     * @brief Convert POST package to FILE package
     * 
     * @return std::unique_ptr<FileDescriber> - converted file package
     */
    virtual std::unique_ptr<FileDescriber> convertToFile() = 0;
};

/**
 * @brief Interface for FILE type packages
 */
class FileDescriber : public virtual PackageDescriber {
public:
    /**
     * @brief Get the specific package type
     * 
     * @return PackageType - always returns FILE or HYPERTEXT
     */
    virtual PackageType getType() const = 0;

    /**
     * @brief Get the code type of the file
     * 
     * @return CodeType - ASCII or BIN
     */
    virtual CodeType getCodeType() const = 0;

    /**
     * @brief Get the information type of the file
     * 
     * @return InfoType - CONTROL or DATA
     */
    virtual InfoType getInfoType() const = 0;

    /**
     * @brief Convert FILE package to HYPERTEXT package
     * 
     * @return std::unique_ptr<HypertextDescriber> - converted hypertext package
     */
    virtual std::unique_ptr<HypertextDescriber> convertToHypertext() = 0;
};

/**
 * @brief Interface for HYPERTEXT type packages
 */
class HypertextDescriber : public FileDescriber {
public:
    /**
     * @brief Get the number of links in the hypertext package
     * 
     * @return int - count of links
     */
    virtual int getLinksCount() const = 0;

    /**
     * @brief Get information about all links as a string
     * 
     * @return std::string - formatted links information
     */
    virtual std::string getLinksInfo() const = 0;
};

/**
 * @brief Class representing a message with content and length
 */
class MessageDescriber {
private:
    int length = 0; ///< Length of the message
    std::unique_ptr<std::string> content; ///< Content of the message

public:
    /**
     * @brief Construct a new empty Message Describer object
     */
    MessageDescriber();

    /**
     * @brief Construct a new Message Describer object with specified length and content
     * 
     * @param len Length of the message
     * @param msg Message content (null-terminated or exact length)
     * @throws std::invalid_argument if length < 0 or msg is null with positive length
     */
    MessageDescriber(int len, const char* msg);

    /**
     * @brief Copy constructor
     * 
     * @param other Message to copy
     */
    MessageDescriber(const MessageDescriber& other);
    
    /**
     * @brief Copy assignment operator
     * 
     * @param other Message to copy
     * @return MessageDescriber& - reference to this object
     */
    MessageDescriber& operator=(const MessageDescriber& other);
    
    /**
     * @brief Move constructor
     * 
     * @param other Message to move from
     */
    MessageDescriber(MessageDescriber&&) noexcept;
    
    /**
     * @brief Move assignment operator
     * 
     * @param other Message to move from
     * @return MessageDescriber& - reference to this object
     */
    MessageDescriber& operator=(MessageDescriber&&) noexcept;


    /**
     * @brief Get the length of the message
     * 
     * @return int - message length
     */
    int getLength() const;

    /**
     * @brief Get the content of the message
     * 
     * @return std::string - message content
     */
    std::string getContent() const;

    /**
     * @brief Get formatted information about the message
     * 
     * @return std::string - formatted message information
     */
    std::string getInfo() const;
};


/**
 * @brief Class representing a network link with protocol and server information
 */
class LinkDescriber {
private:
    ProtocolType protocol{}; ///< Protocol type (FTP/HTTP)
    std::string server_name; ///< Server name

public:
    /**
     * @brief Construct a new Link Describer object
     * 
     * @param prot Protocol type
     * @param server Server name
     * @throws std::invalid_argument if server name is empty
     */
    LinkDescriber(ProtocolType prot, const std::string& server);
    
    /**
     * @brief Get the protocol type
     * 
     * @return ProtocolType - protocol of the link
     */ 
    ProtocolType getProtocol() const;
    
    /**
     * @brief Get the server name
     * 
     * @return std::string - server name
     */
    std::string getServerName() const;
    
    /**
     * @brief Get formatted information about the link
     * 
     * @return std::string - formatted link information
     */
    std::string getInfo() const;
};


/**
 * @brief Base class for all package implementations
 */
class PackageBase : public virtual PackageDescriber {
protected:
    std::string sender_address; ///< Sender address
    std::string receiver_address; ///< Receiver address
    std::unique_ptr<MessageDescriber> message; ///< Message content

public:
    /**
     * @brief Construct a new Package Base object
     * 
     * @param sender Sender address
     * @param receiver Receiver address
     * @param msg Message content
     * @throws std::invalid_argument if sender or receiver is empty, or message is null
     */
    PackageBase(const std::string& sender,
                const std::string& receiver,
                std::unique_ptr<MessageDescriber> msg);
    virtual ~PackageBase() = default;

    /**
     * @brief Copy constructor
     * 
     * @param other Package to copy
     */
    PackageBase(const PackageBase& other);
    
    /**
     * @brief Copy assignment operator
     * 
     * @param other Package to copy
     * @return PackageBase& - reference to this object
     */
    PackageBase& operator=(const PackageBase& other);
    
    /**
     * @brief Move constructor
     * 
     * @param other Package to move from
     */
    PackageBase(PackageBase&&) noexcept;
    
    /**
     * @brief Move assignment operator
     * 
     * @param other Package to move from
     * @return PackageBase& - reference to this object
     */
    PackageBase& operator=(PackageBase&&) noexcept;

    std::string showSenderAddress() const override;
    std::string showReceiverAddress() const override;
    PackageType showPackageType() const override;
    std::string showAllInfo() const override;

    /**
     * @brief Get information about the message
     * 
     * @return std::string - formatted message information
     */
    std::string getMessageInfo() const;
    
    /**
     * @brief Get the specific package type (to be implemented by derived classes)
     * 
     * @return PackageType - package type
     */
    virtual PackageType getType() const = 0;
    
    /**
     * @brief Get formatted package information (to be implemented by derived classes)
     * 
     * @return std::string - formatted package information
     */
    virtual std::string showInfo() const = 0;
    
    /**
     * @brief Compare two packages for equality
     * 
     * @param other Package to compare with
     * @return true - if packages have same type, sender and receiver
     * @return false - otherwise
     */
    bool operator==(const PackageDescriber& other) const;
};


/**
 * @brief Class representing a POST package
 */
class PostPackage : public PackageBase, public PostDescriber {
private:
    std::string user_name; ///< User name associated with the post

public:
    /**
     * @brief Construct a new Post Package object
     * 
     * @param sender Sender address
     * @param receiver Receiver address
     * @param user User name
     * @param msg Message content
     * @throws std::invalid_argument if user name is empty
     * @throws std::length_error if user name exceeds 20 characters
     */
    PostPackage(const std::string& sender,
                const std::string& receiver,
                const std::string& user,
                std::unique_ptr<MessageDescriber> msg);
    ~PostPackage() override = default;
    
    /**
     * @brief Copy constructor
     * 
     * @param other PostPackage to copy
     */
    PostPackage(const PostPackage& other);
    
    /**
     * @brief Copy assignment operator
     * 
     * @param other PostPackage to copy
     * @return PostPackage& - reference to this object
     */
    PostPackage& operator=(const PostPackage& other);
    
    /**
     * @brief Move constructor
     * 
     * @param other PostPackage to move from
     */
    PostPackage(PostPackage&&) noexcept;
    
    /**
     * @brief Move assignment operator
     * 
     * @param other PostPackage to move from
     * @return PostPackage& - reference to this object
     */
    PostPackage& operator=(PostPackage&&) noexcept;

    PackageType getType() const override;
    std::string showInfo() const override;
    std::string getUserName() const override;

    std::unique_ptr<FileDescriber> convertToFile() override;
};

class HypertextDescriber;

/**
 * @brief Class representing a FILE package
 */
class FilePackage : public PackageBase, public FileDescriber {
protected:
    CodeType code_type{}; ///< Code type (ASCII/BIN)
    InfoType info_type{}; ///< Information type (CONTROL/DATA)

public:
    /**
     * @brief Construct a new File Package object
     * 
     * @param sender Sender address
     * @param receiver Receiver address
     * @param code Code type
     * @param info Information type
     * @param msg Message content
     */
    FilePackage(const std::string& sender,
                const std::string& receiver,
                CodeType code,
                InfoType info,
                std::unique_ptr<MessageDescriber> msg);
    ~FilePackage() override = default;

    /**
     * @brief Copy constructor
     * 
     * @param other FilePackage to copy
     */
    FilePackage(const FilePackage& other);
    
    /**
     * @brief Copy assignment operator
     * 
     * @param other FilePackage to copy
     * @return FilePackage& - reference to this object
     */
    FilePackage& operator=(const FilePackage& other);
    
    /**
     * @brief Move constructor
     * 
     * @param other FilePackage to move from
     */
    FilePackage(FilePackage&&) noexcept;
    
    /**
     * @brief Move assignment operator
     * 
     * @param other FilePackage to move from
     * @return FilePackage& - reference to this object
     */
    FilePackage& operator=(FilePackage&&) noexcept;

    PackageType getType() const override;
    std::string showInfo() const override;
    CodeType getCodeType() const override;
    InfoType getInfoType() const override;

    std::unique_ptr<HypertextDescriber> convertToHypertext() override;
};


/**
 * @brief Class representing a HYPERTEXT package
 */
class HypertextPackage : public FilePackage, public HypertextDescriber {
private:
    std::vector<std::unique_ptr<LinkDescriber>> links;

public:
    /**
     * @brief Construct a new Hypertext Package object
     * 
     * @param sender Sender address
     * @param receiver Receiver address
     * @param code Code type
     * @param info Information type
     * @param msg Message content
     * @param linkList List of links
     * @throws std::invalid_argument if any link is null
     */
    HypertextPackage(const std::string& sender,
                     const std::string& receiver,
                     CodeType code,
                     InfoType info,
                     std::unique_ptr<MessageDescriber> msg,
                     std::vector<std::unique_ptr<LinkDescriber>> linkList);
    ~HypertextPackage() override = default;
    
    /**
     * @brief Copy constructor
     * 
     * @param other HypertextPackage to copy
     */
    HypertextPackage(const HypertextPackage& other);
    
    /**
     * @brief Copy assignment operator
     * 
     * @param other HypertextPackage to copy
     * @return HypertextPackage& - reference to this object
     */
    HypertextPackage& operator=(const HypertextPackage& other);
    
    /**
     * @brief Move constructor
     * 
     * @param other HypertextPackage to move from
     */
    HypertextPackage(HypertextPackage&&) noexcept;
    
    /**
     * @brief Move assignment operator
     * 
     * @param other HypertextPackage to move from
     * @return HypertextPackage& - reference to this object
     */
    HypertextPackage& operator=(HypertextPackage&&) noexcept;

    PackageType getType() const override;
    CodeType getCodeType() const override;
    InfoType getInfoType() const override;

    std::unique_ptr<HypertextDescriber> convertToHypertext() override;

    std::string showInfo() const override;
    int getLinksCount() const override;
    std::string getLinksInfo() const override;
};

#endif