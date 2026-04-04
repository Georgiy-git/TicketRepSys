#include "TicketBase.hpp"

TicketBase::TicketBase(sqlite3* database) : db(database) 
{
    syncWithFilesystem();
}

void TicketBase::syncWithFilesystem()
{
    std::string path = "C:\\home\\Билеты";

    for (const auto& entry : std::filesystem::directory_iterator(path)) {
        if (!entry.is_regular_file()) continue;

        std::string filename = entry.path().stem().string();

        auto it = std::find_if(tickets.begin(), tickets.end(),
            [&filename](std::shared_ptr<Ticket> ticket) {
                return ticket->filename == filename;
            });

        if (it == tickets.end()) {

            auto ftime = entry.last_write_time();
            auto sys_time = std::chrono::clock_cast<std::chrono::system_clock>(ftime);
            auto date = std::format("{:%Y-%m-%d}", sys_time);

            std::string sql = "INSERT INTO Tickets (filename, date, rep_number, priority) VALUES (";
            sql += "'" + filename + "', ";
            sql += "'" + date + "', 0, 0);";

            rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err_msg);
            if (rc != SQLITE_OK) {
                std::cerr << "Ошибка загрузки данных: " << err_msg << std::endl;
                sqlite3_free(err_msg);
            }

            auto newTicket = std::make_shared<Ticket>();
            newTicket->filename = filename;
            newTicket->date = date;
            newTicket->rep_number = 0;
            newTicket->priority = 0;
            tickets.push_back(newTicket);
        }
    }

    std::vector<std::string> not_exist_files;
    for (auto it = tickets.begin(); it != tickets.end(); ++it) {
        bool file_exist = false;
        for (const auto& entry : std::filesystem::directory_iterator(path)) {
            if ((*it).get()->filename == entry.path().stem().string()) {
                file_exist = true;
                break;
            }
        }
        if (!file_exist) {
            std::string sql = "DELETE FROM Tickets WHERE filename='" + (*it).get()->filename + "';";
            not_exist_files.push_back((*it).get()->filename);
        }
    }

    for (auto& filename : not_exist_files) {
        tickets.erase(std::find_if(tickets.begin(), tickets.end(), 
            [&filename](std::shared_ptr<Ticket> ticket) { return ticket.get()->filename == filename; }));
    }
}

Ticket* TicketBase::nextTicket()
{
    if (tickets.size() == 0)
        return nullptr;

    Ticket* nTicket = (*tickets.begin()).get();
    int score = daysFromZero(nTicket->date);
    score -= nTicket->priority * 3;

    for (const auto& ticket : tickets) {
        int t_score = daysFromZero(ticket.get()->date);
        t_score -= ticket.get()->priority * 3;
        if (score > t_score) {
            nTicket = ticket.get();
            score = t_score;
        }
    }

    return nTicket;
}

void TicketBase::updateTicketPriority(Ticket* ticket, int newPriority)
{
    std::string sql = std::format("UPDATE Tickets SET priority = '{}' WHERE filename = '{}';", newPriority, ticket->filename);
    rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "Ошибка загрузки данных: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    }
    ticket->priority = newPriority;
}

void TicketBase::updateTicketRepNumber(Ticket* ticket, int newRepNumber)
{
    std::string sql = std::format("UPDATE Tickets SET rep_number = '{}' WHERE filename = '{}';", newRepNumber, ticket->filename);
    rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "Ошибка загрузки данных: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    }
    ticket->rep_number = newRepNumber;
}

void TicketBase::updateTicketDate(Ticket* ticket, const std::string& newDate)
{
    std::string sql = std::format("UPDATE Tickets SET date = '{}' WHERE filename = '{}';", newDate, ticket->filename);
    rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "Ошибка загрузки данных: " << err_msg << std::endl;
        sqlite3_free(err_msg);
    }
    ticket->date = newDate;
}

int TicketBase::dbCallback(void* data, int argc, char** argv, char** azColName)
{
    if (argc < 5) return 1;

    auto ticket = std::make_shared<Ticket>();
    ticket->filename = argv[1] ? argv[1] : "";
    ticket->date = argv[2] ? argv[2] : "";
    ticket->rep_number = argv[3] ? std::stoi(argv[3]) : 0;
    ticket->priority = argv[4] ? std::stoi(argv[4]) : 0;

    tickets.push_back(ticket);
    return 0;
}

std::vector<std::shared_ptr<Ticket>>& TicketBase::getTickets()
{
    return tickets;
}
