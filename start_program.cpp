#include "start_program.hpp"

void start_program(TicketBase& ticketBase)
{
    char answer = 'y';
    int result = -1;
    std::cout << "Количество билетов: " << TicketBase::getTickets().size() << std::endl;
    std::cout << "Получить новый билет? [Y/n]\n";
    std::cin >> answer;
    while (answer == 'Y' || answer == 'y') {
        auto ticket = ticketBase.nextTicket();
        if (ticket == nullptr) {
            std::cout << "Билетов нет.\n";
            break;
        }
        std::cout << "\n=== Следующий билет ===\n"
            << ticket->filename << std::endl
            << "Последнее повторение: " << ticket->date << std::endl
            << "Приоритет: " << ticket->priority << std::endl
            << "Количество повторений: " << ticket->rep_number << std::endl << std::endl
            << "Результат повторения: ";
        std::cin >> result;
        if (result >= 0) {
            auto now = std::chrono::system_clock::now();
            std::string date = std::format("{:%Y-%m-%d}", now);
            ticketBase.updateTicketDate(ticket, date);
            ticketBase.updateTicketPriority(ticket, result);
            ticketBase.updateTicketRepNumber(ticket, ticket->rep_number + 1);
        }
        else if (result == -1) {
            auto now = std::chrono::system_clock::now();
            std::string date = std::format("{:%Y-%m-%d}", now);
            ticketBase.updateTicketDate(ticket, date);
            ticketBase.updateTicketRepNumber(ticket, ticket->rep_number + 1);
        }
        result = -1;
        std::cout << "\nПолучить следующий билет? [Y/n]\n";
        std::cin >> answer;
    }
}