#include "build_sqlite3.hpp"
#include "TicketBase.hpp"

#include <iostream>

sqlite3* build_sqlite3()
{
    std::setlocale(LC_ALL, "ru_RU.UTF-8");

    sqlite3* db;
    char* err_msg = nullptr;

    int rc = sqlite3_open("TicketRepSys.db", &db);
    if (rc != SQLITE_OK) {
        std::cerr << "Ошибка подключения базы данных: " << sqlite3_errmsg(db) << std::endl;
        sqlite3_close(db);
        exit(1);
    }

    std::string sql = "CREATE TABLE IF NOT EXISTS Tickets ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT, "
        "filename TEXT UNIQUE, "
        "date TEXT, "
        "rep_number INTEGER, "
        "priority INTEGER);";

    rc = sqlite3_exec(db, sql.c_str(), nullptr, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "Ошибка создания таблицы: " << err_msg << std::endl;
        sqlite3_free(err_msg);
        sqlite3_close(db);
        exit(1);
    }

    sql = "SELECT * FROM Tickets;";
    rc = sqlite3_exec(db, sql.c_str(), TicketBase::dbCallback, nullptr, &err_msg);
    if (rc != SQLITE_OK) {
        std::cerr << "Ошибка загрузки данных: " << err_msg << std::endl;
        sqlite3_free(err_msg);
        sqlite3_close(db);
        exit(1);
    }

    return db;
}