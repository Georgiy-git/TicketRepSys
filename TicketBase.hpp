#pragma once

#include <filesystem>
#include <string>
#include <iostream>
#include "daysFromZero.hpp"
#include "sqlite3.h"

struct Ticket {
    std::string filename;
    std::string date;
    int rep_number;
    int priority;
};

class TicketBase {
private:
    sqlite3* db;
    static inline std::vector<std::shared_ptr<Ticket>> tickets;
    char* err_msg = nullptr;
    int rc;

public:
    TicketBase(sqlite3* database);

    void syncWithFilesystem();

    Ticket* nextTicket();

    void updateTicketPriority(Ticket* ticket, int newPriority);

    void updateTicketRepNumber(Ticket* ticket, int newRepNumber);

    void updateTicketDate(Ticket* ticket, const std::string& newDate);

    static int dbCallback(void* data, int argc, char** argv, char** azColName);

    static std::vector<std::shared_ptr<Ticket>>& getTickets();
};