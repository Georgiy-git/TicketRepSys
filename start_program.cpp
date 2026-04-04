#include "start_program.hpp"

void start_program(TicketBase& ticketBase)
{
    int result = 0;
    std::cout << "Количество билетов: " << TicketBase::getTickets().size() << std::endl;
    while (true) {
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
        auto now = std::chrono::system_clock::now();
        std::string date = std::format("{:%Y-%m-%d}", now);
        ticketBase.updateTicketDate(ticket, date);
        ticketBase.updateTicketPriority(ticket, result);
        ticketBase.updateTicketRepNumber(ticket, ticket->rep_number + 1);
        result = 0;
    }
}