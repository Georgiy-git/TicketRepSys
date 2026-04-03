#include <memory>
#include <algorithm>
#include <locale>
#include "TicketBase.hpp"
#include "build_sqlite3.hpp"
#include "start_program.hpp"

int main() {

    sqlite3* db = build_sqlite3();

    TicketBase ticketBase(db);

    start_program(ticketBase);

    sqlite3_close(db);

    return 0;
}