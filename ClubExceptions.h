#ifndef CLUB_EXCEPTIONS_H
#define CLUB_EXCEPTIONS_H

#include <stdexcept>
#include <string>

class ClubException : public std::runtime_error {
public:
    explicit ClubException(const std::string& message)
        : std::runtime_error(message) {}
};

class RecordNotFoundException : public ClubException {
private:
    std::string recordType_;
    int recordId_;

public:
    RecordNotFoundException(const std::string& recordType, int recordId)
        : ClubException(recordType + " с ID=" + std::to_string(recordId) + " не найден(а)!"),
          recordType_(recordType),
          recordId_(recordId) {}

    const std::string& getRecordType() const { return recordType_; }
    int getRecordId() const { return recordId_; }
};

class BookingConflictException : public ClubException {
private:
    std::string conflictReason_;

public:
    explicit BookingConflictException(const std::string& reason)
        : ClubException("Конфликт записи: " + reason),
          conflictReason_(reason) {}

    const std::string& getConflictReason() const { return conflictReason_; }
};

class ValidationException : public ClubException {
private:
    std::string rejectedInput_;

public:
    ValidationException(const std::string& message, const std::string& rejectedInput = "")
        : ClubException(message),
          rejectedInput_(rejectedInput) {}

    const std::string& getRejectedInput() const { return rejectedInput_; }
};

#endif
