#pragma once
#include <ctime>
#include <string>

// Every file the program reads or writes lives under data/, relative to the
// folder the program is started from (run it from the project root).
namespace paths {

// Login accounts: one "email password" pair per line
inline const std::string DATA_DIR    = "data/";
inline const std::string ADMINS      = DATA_DIR + "admins.txt";
inline const std::string INSTRUCTORS = DATA_DIR + "instructors.txt";
inline const std::string STUDENTS    = DATA_DIR + "students.txt";

// Files the program writes while it runs (file handling for the data classes)
inline const std::string OUTPUT_DIR    = DATA_DIR + "output/";
inline const std::string NOTIFICATIONS = OUTPUT_DIR + "notifications.txt";
inline const std::string COURSE_LOG    = OUTPUT_DIR + "course_log.txt";
inline const std::string REPORT        = OUTPUT_DIR + "report.txt";
inline const std::string SUBMISSIONS   = OUTPUT_DIR + "submissions.txt";
inline const std::string DISCUSSIONS   = OUTPUT_DIR + "discussions.txt";

// Today's date as DD-MM-YYYY
inline std::string today()
{
    std::time_t now = std::time(nullptr);
    char buf[16];
    std::strftime(buf, sizeof buf, "%d-%m-%Y", std::localtime(&now));
    return buf;
}

}  // namespace paths
