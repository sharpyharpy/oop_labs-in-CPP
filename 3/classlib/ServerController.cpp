#include "ServerController.hpp"
#include <iostream>
#include <sstream>
#include <string>

ServerController::ServerController(ServerService& service, ServerView& view, NetServer& server)
    : service(service),
      view(view),
      server(server){}

void ServerController::start(std::istream& is, std::ostream& os){
    view.showHeader(os, server);

    bool done = false;
    while (!done){
        view.showMenu(os);

        int choice = view.readMenuChoice(is, os);

        try{
            switch(choice){
                case 0:
                    done = true;
                    break;
                case 1:
                    handleAddPackage(is, os);
                    break;
                case 2:
                    handleFindByReceiverType(is, os);
                    break;
                case 3:
                    handleRemoveByReceiverType(is, os);
                    break;
                case 4:
                    handlePopPriority(is, os);
                    break;
                case 5:
                    handleFindPriority(is, os);
                    break;
                case 6:
                    service.showAllSenders(os);
                    break;
                case 7:{
                    auto tp = service.calcPercent();
                    view.showPercent(os, tp);
                    break;
                }
                case 8:
                    service.showTable(os);
                    break;
                default:
                    view.showMessage(os, "Unknown menu item");
                    break;
            }
        } catch (const std::exception& e){
            view.showError(os, e.what());
        }

        os << "\n";
    }

    view.showMessage(os, "Exiting...");
}

void ServerController::handleAddPackage(std::istream& is, std::ostream& os){
    view.showAddPackageFormat(os);

    std::string line;
    std::getline(is, line);

    std::istringstream ss(line);
    service.addPackageFromStream(ss);

    view.showMessage(os, "Package added");
}

void ServerController::handleFindByReceiverType(std::istream& is, std::ostream& os){
    std::string receiver = view.askReceiver(is, os);
    PackageType t = view.askType(is, os);

    auto p = service.findPackage(receiver, t);
    view.showPackage(os, p);
}

void ServerController::handleRemoveByReceiverType(std::istream& is, std::ostream& os){
    std::string receiver = view.askReceiver(is, os);
    PackageType t = view.askType(is, os);

    bool ok = service.removePackage(receiver, t);
    view.showBoolResult(os, ok);
}

void ServerController::handlePopPriority(std::istream& is, std::ostream& os){
    std::string receiver = view.askReceiver(is, os);

    auto p = service.popByReceiverWithPriority(receiver);
    view.showPackage(os, p);
}

void ServerController::handleFindPriority(std::istream& is, std::ostream& os){
    std::string receiver = view.askReceiver(is, os);

    auto p = service.findByReceiverWithPriority(receiver);
    view.showPackage(os, p);
}