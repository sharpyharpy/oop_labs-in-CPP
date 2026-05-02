#ifndef SERVERCONTROLLER_HPP
#define SERVERCONTROLLER_HPP

#include <iostream>
#include <sstream>
#include <string>
#include "ServerService.hpp"
#include "ServerView.hpp"

/**
 * @brief Controller class for managing server operations through user interface
 * 
 */
class ServerController{
private:
    ServerService& service; ///< Reference to the service layer for business logic operations
    ServerView& view; ///< Reference to the view layer for user interface operations
    NetServer& server; ///< Reference to the underlying network server model

public:
    /**
     * @brief Construct a new Server Controller object
     * 
     * @param service Reference to ServerService for business logic
     * @param view Reference to ServerView for user interface
     * @param server Reference to NetServer for data operations
     */
    ServerController(ServerService& service, ServerView& view, NetServer& server);
    
    /**
     * @brief Start the controller main loop for processing user commands
     * 
     * Displays the header and menu, then enters a loop to process user commands
     * until the user chooses to exit. Handles exceptions and displays appropriate messages.
     * 
     * @param is Input stream for user commands (typically std::cin)
     * @param os Output stream for displaying results (typically std::cout)
     */
    void start(std::istream& is, std::ostream& os);

private:
    /**
     * @brief Handle adding a new package to the server
     * 
     * Reads package data from input stream and adds it to the server via service layer.
     * 
     * @param is Input stream for package data
     * @param os Output stream for messages
     */
    void handleAddPackage(std::istream& is, std::ostream& os);
    
    /**
     * @brief Handle finding a package by receiver address and type
     * 
     * Prompts for receiver address and package type, then searches for matching package.
     * 
     * @param is Input stream for user input
     * @param os Output stream for results
     */
    void handleFindByReceiverType(std::istream& is, std::ostream& os);
    
    /**
     * @brief Handle removing a package by receiver address and type
     * 
     * Prompts for receiver address and package type, then removes matching package.
     * 
     * @param is Input stream for user input
     * @param os Output stream for results
     */
    void handleRemoveByReceiverType(std::istream& is, std::ostream& os);
    
    /**
     * @brief Handle popping a package by receiver address with priority
     * 
     * Prompts for receiver address and extracts highest priority package
     * (HYPERTEXT > FILE > POST).
     * 
     * @param is Input stream for user input
     * @param os Output stream for results
     */
    void handlePopPriority(std::istream& is, std::ostream& os);
    
    /**
     * @brief Handle finding a package by receiver address with priority
     * 
     * Prompts for receiver address and finds highest priority package
     * without removing it (HYPERTEXT > FILE > POST).
     * 
     * @param is Input stream for user input
     * @param os Output stream for results
     */
    void handleFindPriority(std::istream& is, std::ostream& os);
};

#endif
