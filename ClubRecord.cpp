#include "ClubRecord.h"
#include <ctime>
#include <iomanip>
#include <sstream>

std::string ClubRecord::currentDateText() {
    std::time_t now = std::time(nullptr);
    std::tm tmBuf{};
    localtime_s(&tmBuf, &now);
    std::ostringstream oss;
    oss << std::setfill('0') << std::setw(2) << tmBuf.tm_mday << "."
        << std::setw(2) << (tmBuf.tm_mon + 1) << "."
        << (tmBuf.tm_year + 1900);
    return oss.str();
}

ClubRecord::ClubRecord(int id)
    : id_(id), createdDate_(currentDateText()) {}

int ClubRecord::getId() const {
    return id_;
}

const std::string& ClubRecord::getCreatedDate() const {
    return createdDate_;
}
