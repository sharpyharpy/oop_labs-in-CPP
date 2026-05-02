#include <iostream>

#include "Packages.hpp"
#include "CustomTable.hpp"
#include "TransmissionTable.hpp"
#include "NetServer.hpp"

#include "ServerService.hpp"
#include "ServerView.hpp"
#include "ServerController.hpp"

int main() {
    try {
        NetServer server("BestServerEver", "85.143.113.48");

        ServerService service(server);
        ServerView view;
        ServerController controller(service, view, server);

        controller.start(std::cin, std::cout);
        return 0;
    } catch (const std::exception& e) {
        std::cerr << "Fatal error: " << e.what() << "\n";
        return 1;
    }
}
