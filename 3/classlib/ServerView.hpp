#ifndef SERVERVIEW_HPP
#define SERVERVIEW_HPP

#include <iostream>
#include <string>
#include <limits>
#include "Packages.hpp"
#include "NetServer.hpp"

class ServerView{
    public:
    void showHeader(std::ostream& os, const NetServer& server) const;
    void showMenu(std::ostream& os) const;
    int readMenuChoice(std::istream& is, std::ostream& os) const;
    void showAddPackageFormat(std::ostream& os) const;
    std::string askReceiver(std::istream& is, std::ostream& os) const;
    PackageType askType(std::istream& is, std::ostream& os) const;
    void showPackage(std::ostream& os, const std::shared_ptr<PackageDescriber>& p) const;
    void showBoolResult(std::ostream& os, bool ok) const;
    void showPercent(std::ostream& os, const NetServer::TypePercent& tp) const;
    void showError(std::ostream& os, const std::string& msg) const;
    void showMessage(std::ostream& os, const std::string& msg) const;
};

#endif
