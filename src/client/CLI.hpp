#ifndef CLI_HPP
#define CLI_HPP

#include <iostream>
#include <string>
#include <memory>

#include "../domain/services/CustomerService.hpp"
#include "../domain/services/TicketService.hpp"
#include "../domain/services/SupportFacade.hpp"
#include "../domain/services/NotificationService.hpp"
#include "../domain/models/Enums.hpp"

namespace client {

class CommandLineInterface {
private:
    std::shared_ptr<domain::CustomerService> customerService;
    std::shared_ptr<domain::TicketService>   ticketService;
    domain::SupportFacade&                   facade;
    domain::NotificationService&             notifier;

public:
    CommandLineInterface(
        std::shared_ptr<domain::CustomerService> cs,
        std::shared_ptr<domain::TicketService> ts,
        domain::SupportFacade& f,
        domain::NotificationService& n
    )
        : customerService(std::move(cs))
        , ticketService(std::move(ts))
        , facade(f)
        , notifier(n)
    {}

    // ---------------------------------------------
    // MENU + LOOP
    // ---------------------------------------------
    void showMenu() {
        std::cout << "\n========= SUPPORT SYSTEM =========\n";
        std::cout << "1. Register customer\n";
        std::cout << "2. Create ticket\n";
        std::cout << "3. Register customer + create ticket (Facade)\n";
        std::cout << "4. List notification channels (Adapter demo)\n";
        std::cout << "5. Show all customers\n";  // ⭐ NEW
        std::cout << "6. Show all tickets\n";    // ⭐ NEW
        std::cout << "0. Exit\n";
        std::cout << "Choose: ";
    }

    void run() {
        int choice = -1;
        while (choice != 0) {
            showMenu();
            std::cin >> choice;

            switch (choice) {
                case 1: handleCreateCustomer(); break;
                case 2: handleCreateTicket(); break;
                case 3: handleFacadeWorkflow(); break;
                case 4: handleListNotificationChannels(); break;
                case 5: handlePrintAllCustomers(); break;   // ⭐ NEW
                case 6: handlePrintAllTickets(); break;     // ⭐ NEW
                case 0: break;
                default: std::cout << "Invalid option.\n";
            }
        }
    }

    // ---------------------------------------------
    // COMMANDS
    // ---------------------------------------------
    void handleCreateCustomer() {
        std::string name, email, phone;

        std::cout << "Customer name: ";
        std::cin >> name;
        std::cout << "Email: ";
        std::cin >> email;
        std::cout << "Phone: ";
        std::cin >> phone;

        customerService->registerCustomer(name, email, phone);
    }

    void handleCreateTicket() {
        std::string customerId, issue;
        int priorityInt, categoryInt;

        std::cout << "Customer ID: ";
        std::cin >> customerId;

        std::cout << "Issue: ";
        std::cin.ignore();
        std::getline(std::cin, issue);

        std::cout << "Priority (0=LOW,1=MED,2=HIGH,3=CRITICAL): ";
        std::cin >> priorityInt;

        std::cout << "Category (0=TECH,1=BILLING,2=GENERAL,3=COMPLAINT,4=FEATURE_REQUEST): ";
        std::cin >> categoryInt;

        ticketService->createTicket(
            customerId,
            issue,
            static_cast<domain::Priority>(priorityInt),
            static_cast<domain::TicketCategory>(categoryInt)
        );
    }

    // -------------------------
    // ⭐ FACADE
    // -------------------------
    void handleFacadeWorkflow() {
        std::string name, email, phone, issue;
        int priorityInt, categoryInt;

        std::cout << "Customer name: ";
        std::cin >> name;
        std::cout << "Email: ";
        std::cin >> email;
        std::cout << "Phone: ";
        std::cin >> phone;

        std::cout << "Issue: ";
        std::cin.ignore();
        std::getline(std::cin, issue);

        std::cout << "Priority (0=LOW,1=MED,2=HIGH,3=CRITICAL): ";
        std::cin >> priorityInt;

        std::cout << "Category (0=TECH,1=BILLING,2=GENERAL,3=COMPLAINT,4=FEATURE_REQUEST): ";
        std::cin >> categoryInt;

        auto [customerId, ticketId] = facade.registerCustomerAndOpenTicket(
            name,
            email,
            phone,
            issue,
            static_cast<domain::Priority>(priorityInt),
            static_cast<domain::TicketCategory>(categoryInt)
        );

        std::cout << "Customer ID: " << customerId << "\n";
        std::cout << "Ticket ID: " << ticketId << "\n";
    }

    // -------------------------
    // ⭐ ADAPTER
    // -------------------------
    void handleListNotificationChannels() {
        std::cout << "\nNotification channels:\n";
        for (const auto& c : notifier.getChannels()) {
            if (c)
                std::cout << " - " << c->getChannelName() << "\n";
        }
    }

    // -------------------------
    // ⭐ NEW FEATURE: print all customers
    // -------------------------
    void handlePrintAllCustomers() {
        std::cout << "\nRegistered customers:\n";

        auto customers = customerService->getAllCustomers();
        for (const auto& customer : customers) {
            if (!customer) continue;
            std::cout << "ID: " << customer->getId()
                    << " | Name: " << customer->getName()
                    << " | Email: " << customer->getEmail()
                    << " | Phone: " << customer->getPhone()
                    << "\n";
        }
    }

    // -------------------------
    // ⭐ NEW FEATURE: print all tickets
    // -------------------------
    void handlePrintAllTickets() {
        std::cout << "\nAll tickets:\n";

        auto tickets = ticketService->getAllTickets();
        for (const auto& ticket : tickets) {
            if (!ticket) continue;

            std::cout << "ID: " << ticket->getId()
                    << " | CustomerID: " << ticket->getCustomerId()
                    << " | Description: " << ticket->getDescription()   // FIXED
                    << " | Status: " << static_cast<int>(ticket->getStatus())
                    << " | Priority: " << static_cast<int>(ticket->getPriority())
                    << " | Category: " << static_cast<int>(ticket->getCategory())
                    << "\n";
        }
    }

};

} // namespace client

#endif
