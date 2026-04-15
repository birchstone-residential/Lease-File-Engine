#ifndef __helper_functions__hpp__
#define __helper_functions__hpp__

#include <filesystem>
#include <fstream>
#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <sstream>
#include <initializer_list>
#include <algorithm>
#include <unordered_map>
#include <random>
#include <limits.h>

static std::string sExportDate;
static std::string sExportDate_Forward_Slash_Format;
static std::string sRoutineType;

static unsigned sNumFilesGenerated = 0;
static unsigned sNumRowsProcessed = 0;

#define PRINT_FUNCTION_START() std::cout << "\033[32m" << "~ Starting" << "\e[0m" << " - " << __func__ << "()" << std::endl;
#define PRINT_FUNCTION_STOP() std::cout << "\033[31m" << "~ Stopping" << "\e[0m" << " - " << __func__ << "()" << std::endl;
#define PRINT_NUM_ITEMS_PROCESSED(x) std::cout << "~\t (" << x << ") items processed" << std::endl;
#define PRINT_WRITE_FILE_SUCCESS_MSG(x) std::cout << "~ ✅ Success writing file: \"" << x << "\"" << std::endl;
#define PRINT_WRITE_FILE_FAILURE_MSG(x) std::cout << "~ ❌ Failed writing file: \"" << x << "\"" << std::endl;

#define PRINT_IN_BOLD_RED(x) std::cout << "\033[1m" << "\033[31m" << x << "\e[0m" << std::endl;
#define PRINT_IN_BOLD_GREEN(x) std::cout << "\033[1m" << "\033[32m" << x << "\e[0m" << std::endl;
#define PRINT_IN_BOLD_YELLOW(x) std::cout << "\033[1m" << "\033[33m" << x << "\e[0m" << std::endl;

namespace fs = std::filesystem;

struct flexDate
{
    flexDate(std::string str)
    {
        std::istringstream iss(str);
        std::string date_str, time_str, meridiem_str, tz_str;

        iss >> date_str >> time_str >> meridiem_str >> tz_str;

        std::tm tm_date = {};

        // Parse date
        std::istringstream date_stream(date_str);
        date_stream >> std::get_time(&tm_date, "%m/%d/%Y");

        // Parse time (convert to 24-hour format if needed)
        int hour, minute, second;
        char colon;
        std::istringstream time_stream(time_str);
        time_stream >> hour >> colon >> minute >> colon >> second;

        if (meridiem_str == "PM" && hour != 12) {
            hour += 12;
        } else if (meridiem_str == "AM" && hour == 12) {
            hour = 0;
        }

        tm_date.tm_hour = hour;
        tm_date.tm_min = minute;
        tm_date.tm_sec = second;

        __date_ = tm_date;
        __meridiem_ = meridiem_str;
        __time_zone_ = tz_str;
    }

    std::tm     __date_;
    std::string __meridiem_;
    std::string __time_zone_;

    friend std::ostream& operator<<(std::ostream& os, const flexDate& fd)
    {
        // Format date as MM/DD/YYYY
        os << std::setfill('0') << std::setw(2) << fd.__date_.tm_mon + 1 << "/"
        << std::setw(2) << fd.__date_.tm_mday << "/"
        << fd.__date_.tm_year + 1900 << " ";

        // Convert to 12-hour format
        int hour = fd.__date_.tm_hour;
        std::string meridiem = "AM";
        if (hour == 0) {
            hour = 12;
        } else if (hour == 12) {
            meridiem = "PM";
        } else if (hour > 12) {
            hour -= 12;
            meridiem = "PM";
        }

        os << std::setw(2) << hour << ":"
        << std::setw(2) << std::setfill('0') << fd.__date_.tm_min << ":"
        << std::setw(2) << fd.__date_.tm_sec << " "
        << meridiem << " "
        << fd.__time_zone_;

        return os;
    }
};

// Helper function to find the first .zip file in a directory
std::string findZipFile(const std::string& dir) {
    for (const auto& entry : fs::directory_iterator(dir)) {
        if (entry.is_regular_file() && entry.path().extension() == ".zip") {
            return entry.path().string();  // Return the first .zip file found
        }
    }
    return "";  // Return empty string if no .zip file is found
}

// Helper function to unzip a file
bool unzipFile(const std::string& zipFilePath, const std::string& destDir) {
        // Ensure the zip file exists
    if (!fs::exists(zipFilePath)) {
        std::cerr << "ZIP file does not exist: " << zipFilePath << std::endl;
        return false;
    }

    // Create the destination directory if it doesn't exist
    if (!fs::exists(destDir)) {
        fs::create_directories(destDir);
    }

    // Use the system command to call an external unzip tool, handling spaces in filenames
    std::string command = "unzip -o \"" + zipFilePath + "\" -d \"" + destDir + "\"";
    int result = system(command.c_str());

    if (result != 0) {
        std::cerr << "Failed to unzip the file. Command exited with code " << result << std::endl;
        return false;
    }

    return true;
}


void merge_csv_files(const std::string& dateStr,
    const std::string& fileAName,
    const std::string& fileBName,
    const std::string& fileCName) {
    fs::path projectRoot = fs::current_path();
    fs::path dataDir = projectRoot / "data" / dateStr / "clean";

    fs::path fileA = dataDir / fileAName;
    fs::path fileB = dataDir / fileBName;
    fs::path fileC = dataDir / fileCName;

    // Check if source files exist
    if (!fs::exists(fileA)) {
        std::cerr << "❌ File A not found: " << fileA << "\n";
        return;
    }

    if (!fs::exists(fileB)) {
        std::cerr << "❌ File B not found: " << fileB << "\n";
        return;
    }

    // Ensure destination directory exists
    if (!fs::exists(dataDir)) 
    {
        std::cout << "📁 Creating directory: " << dataDir << "\n";
        fs::create_directories(dataDir);
    }

    // Copy File A to File C
    try {
        fs::copy_file(fileA, fileC, fs::copy_options::overwrite_existing);
    } catch (const fs::filesystem_error& e) {
        std::cerr << "❌ Failed to copy File A to File C: " << e.what() << "\n";
        return;
    }

    // Append File B content (excluding header) to File C
    std::ifstream inputB(fileB);
    std::ofstream outputC(fileC, std::ios::app);
    std::string line;
    bool isFirstLine = true;

    while (std::getline(inputB, line)) 
    {
        if (isFirstLine) 
        {
            isFirstLine = false;
            continue; // skip header
        }

        outputC << line << "\n";
    }

    std::cout << "✅ Successfully merged into: " << fileC << "\n";
}

// Counts the number of rows with data in a file
int countRowsWithData(const std::string& filename) {
    std::ifstream file(filename);
    if (!file.is_open()) {
        std::cerr << "Failed to open file: " << filename << std::endl;
        return 0;
    }

    std::string line;
    int rowCount = 0;

    while (std::getline(file, line)) {
        // Trim whitespace (optional, removes blank-looking lines)
        line.erase(0, line.find_first_not_of(" \t\r\n"));
        line.erase(line.find_last_not_of(" \t\r\n") + 1);

        if (!line.empty()) {
            ++rowCount;
        }
    }

    file.close();
    return rowCount;
}


// Helper function to get the current date in "YYYY/MM/DD" format
std::string getFormattedDate(const std::string& delimiter = "/")
{
    std::time_t t = std::time(nullptr);
    std::tm currentDate;
    #ifdef _WIN32
        localtime_s(&currentDate, &t); // For Windows
    #else
        currentDate = *std::localtime(&t); // For Unix-based systems
    #endif

    std::stringstream ss;
    ss << (1900 + currentDate.tm_year) << delimiter
       << std::setfill('0') << std::setw(2) << (1 + currentDate.tm_mon) << delimiter
       << std::setfill('0') << std::setw(2) << currentDate.tm_mday;

    return ss.str();
}

// Helper function to remove commas and parentheses, then convert to float
float parseFloatWithCommaAndParentheses(const std::string& str)
{
    std::string cleanStr = str;

    // Remove commas
    cleanStr.erase(std::remove(cleanStr.begin(), cleanStr.end(), ','), cleanStr.end());

    // If the string has parentheses (indicating negative value), handle it
    if (cleanStr.front() == '(' && cleanStr.back() == ')')
    {
        cleanStr = cleanStr.substr(1, cleanStr.size() - 2); // Remove the parentheses
        return -std::stof(cleanStr);
    }

    return std::stof(cleanStr);
}

// Utility to replace dots with slashes in a string
void replaceDotsWithSlashes(std::string& str) {
    for (char& ch : str) {
        if (ch == '.') {
            ch = '/';
        }
    }
}

// Utility to convert string to std::tm for dates
std::tm stotm(const std::string& dateStr, const char* format = "%Y/%m/%d") {
    std::tm tm = {};
    std::istringstream ss(dateStr);
    ss >> std::get_time(&tm, format);  // Parses the date string into std::tm
    return tm;
}

// Utility to convert std::tm to string
std::string tmtostr(std::tm& timeStruct) {
    char buffer[100]; // Buffer to hold the formatted date string
    // Format the date as "YYYY/M/D"
    std::strftime(buffer, sizeof(buffer), "%Y/%m/%d", &timeStruct);
    return std::string(buffer); // Convert buffer to std::string
}

// Utility to enclose a string in double quotes
std::string encloseInQuotes(const std::string& str) {
    return "\"" + str + "\"";
}

// Utility to replace double quotes with two single quotes
std::string replaceDoubleQuotes(const std::string& input) {
    std::string result;
    result.reserve(input.size()); // Reserve space to optimize performance

    for (char ch : input) {
        if (ch == '"') {
            result += "''"; // Replace double quote with two single quotes
        } else {
            result += ch;
        }
    }
    
    return result;
}

// Helper function to remove double quotes from a string
std::string removeDoubleQuotes(const std::string& str) 
{
    std::string::size_type start = str.find_first_not_of('"');
    std::string::size_type end = str.find_last_not_of('"');

    if (start == std::string::npos || end == std::string::npos) 
    {
        return ""; // Return empty string if there are only quotes
    }

    return str.substr(start, end - start + 1);
}

// Helper function to remove commas from a string
std::string removeCommas(const std::string &str)
{
    std::string result = str;
    result.erase(std::remove(result.begin(), result.end(), ','), result.end());
    return result;
}

// Helper function to remove spaces from a string
std::string removeSpaces(const std::string &str)
{
    std::string result = str;
    result.erase(std::remove(result.begin(), result.end(), ' '), result.end());
    return result;
}

// Utility to format an integer with commas
std::string formatWithCommas(int number) {
    std::string numStr = std::to_string(number);
    int len = numStr.length();
    int commasNeeded = (len - 1) / 3;

    if (commasNeeded == 0) {
        return numStr;
    }

    std::string result = "";
    int count = 0;
    for (int i = len - 1; i >= 0; --i) {
        result += numStr[i];
        count++;
        if (count % 3 == 0 && i != 0) {
            result += ',';
        }
    }

    std::reverse(result.begin(), result.end());
    return result;
}

// Utility to check if a date is the epoch date "1900/01/00"
std::string checkIfDateIsEpoch(const std::string& str) {
    return str == "1900/01/00" ? "" : str;
}

std::string transformDatePeriodStr(const std::string& input) {
    // Map of month abbreviations to numbers
    std::unordered_map<std::string, int> monthMap = {
        {"Jan", 1}, {"Feb", 2}, {"Mar", 3}, {"Apr", 4},
        {"May", 5}, {"Jun", 6}, {"Jul", 7}, {"Aug", 8},
        {"Sep", 9}, {"Oct", 10}, {"Nov", 11}, {"Dec", 12}
    };

    std::istringstream iss(input);
    std::string monthStr;
    int year;

    // Parse the month and year from the input string
    iss >> monthStr >> year;

    // Check if the month string is valid
    if (monthMap.find(monthStr) == monthMap.end()) {
        return ""; // Per Savannah King, return empty string if month is invalid
    }

    // Format the output as "YYYY/MM/DD" with leading zeros
    std::ostringstream oss;
    oss << year << "/"
        << std::setw(2) << std::setfill('0') << monthMap[monthStr] << "/"
        << "01"; // Always pad day as "01"
    
    return oss.str();
}

// Utility to check if all values in an initializer_list are the same
bool allValuesSame(std::initializer_list<int> values) {
    if (values.size() < 2) return true; // If there's 0 or 1 element, they are "the same" by default.

    auto first = *values.begin(); // Get the first element

    for (int value : values) {
        if (value != first) {
            return false; // Found a different value
        }
    }

    return true; // All values matched
}

int daysBetween(const std::tm& date1, const std::tm& date2) {
    // Convert std::tm to time_t
    std::time_t time1 = std::mktime(const_cast<std::tm*>(&date1));
    std::time_t time2 = std::mktime(const_cast<std::tm*>(&date2));

    // Compute difference in seconds and convert to days
    return std::difftime(time2, time1) / (60 * 60 * 24);
}

bool isBeforeOrEqual(const tm& date1, const tm& date2) {
    time_t t1 = mktime(const_cast<tm*>(&date1));
    time_t t2 = mktime(const_cast<tm*>(&date2));
    return difftime(t1, t2) <= 0;
}

bool isAfterOrEqual(const tm& date1, const tm& date2) {
    time_t t1 = mktime(const_cast<tm*>(&date1));
    time_t t2 = mktime(const_cast<tm*>(&date2));
    return difftime(t1, t2) >= 0;
}

bool isBefore(const tm& date1, const tm& date2) {
    time_t t1 = mktime(const_cast<tm*>(&date1));
    time_t t2 = mktime(const_cast<tm*>(&date2));
    return difftime(t1, t2) < 0;
}

bool isAfter(const tm& date1, const tm& date2) {
    time_t t1 = mktime(const_cast<tm*>(&date1));
    time_t t2 = mktime(const_cast<tm*>(&date2));
    return difftime(t1, t2) > 0;
}

std::tm subtractDays(std::tm timeinfo, int daysToSubtract) {
    // Convert tm to time_t
    std::time_t time = std::mktime(&timeinfo);
    if (time == -1) {
        throw std::runtime_error("mktime failed");
    }
    
    // Convert time_t to std::chrono::system_clock::time_point
    auto timePoint = std::chrono::system_clock::from_time_t(time);
    
    // Subtract days
    auto subtractedTimePoint = timePoint - std::chrono::hours(daysToSubtract * 24);
    
    // Convert back to time_t
    std::time_t subtractedTime = std::chrono::system_clock::to_time_t(subtractedTimePoint);
    
    // Convert time_t to tm
    std::tm subtractedTimeInfo = *std::localtime(&subtractedTime);

    return subtractedTimeInfo;
}

// Finds the most recent Monday from a std::tm object (returns same day if it's Monday)
std::tm mostRecentMonday(const std::tm& original) {
    std::time_t time = std::mktime(const_cast<std::tm*>(&original));
    std::tm localTime = *std::localtime(&time);
    int wday = localTime.tm_wday;

    // Adjust for Sunday (tm_wday == 0), want it to be treated as 7
    if (wday == 0) wday = 7;

    // Go back (wday - 1) days to get to Monday
    time -= (wday - 1) * 24 * 60 * 60;
    std::tm result = *std::localtime(&time);
    return result;
}


// Returns true if the first date is within x days after or equal to the second date.
// Returns false otherwise.
bool isWithinDaysAfter(const std::tm& date1, const std::tm& date2, int days) {
    std::time_t time1 = std::mktime(const_cast<std::tm*>(&date1));
    std::time_t time2 = std::mktime(const_cast<std::tm*>(&date2));

    if (time1 == -1 || time2 == -1) {
        return false; // invalid date
    }

    double diffSeconds = std::difftime(time1, time2);
    int diffDays = static_cast<int>(diffSeconds / (60 * 60 * 24));

    return diffDays >= 0 && diffDays <= days;
}

// Returns true if date1 is within `days` non-Sunday days after or equal to date2.
bool isWithinDaysAfter_NoSundays(const std::tm& date1, const std::tm& date2, int days) {
    std::tm start = date2;
    std::tm end = date1;

    std::time_t startTime = std::mktime(&start);
    std::time_t endTime = std::mktime(&end);

    if (startTime == -1 || endTime == -1 || endTime < startTime) {
        return false; // invalid or reversed date range
    }

    int countedDays = 0;
    while (startTime <= endTime) {
        std::tm* current = std::localtime(&startTime);
        if (current->tm_wday != 0) { // Not Sunday
            countedDays++;
        }
        if (countedDays > days) {
            return false;
        }

        startTime += 60 * 60 * 24; // add one day
    }

    return true;
}

// Returns true if the two dates are on the same day (ignoring time).
bool isSameDay(const std::tm& date1, const std::tm& date2) {
    return (date1.tm_year == date2.tm_year) &&
           (date1.tm_mon == date2.tm_mon) &&
           (date1.tm_mday == date2.tm_mday);
}

//////////////////////////////////////////////////////////////////////////////////////////
/// @brief Generates a randomly distributed unsigned integer value across a range
/// @param min Minimum generated unsigned integer value possible
/// @param max Maxmimum generated unsigned integer value possible
/// @returns Random unsigned integer from min to max inclusively 
//////////////////////////////////////////////////////////////////////////////////////////
unsigned int random_uint(unsigned int min = 0, unsigned int max = UINT_MAX) noexcept {
    std::mt19937 gen32(std::random_device{}());
    std::uniform_int_distribution<unsigned int> distrib(min, max);
    return distrib(gen32);
}

#endif // __helper_functions__hpp__