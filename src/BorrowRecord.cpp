#include "BorrowRecord.h"

#include <cstdlib>
#include <iomanip>
#include <sstream>
#include <vector>

#include "Resource.h"
#include "Utils.h"

BorrowRecord::BorrowRecord()
    : returned_(true), fine_(0.0) {}

BorrowRecord::BorrowRecord(const std::string& borrowerId, const std::string& resourceId,
                           const Date& borrowDate, int maxBorrowDays)
    : borrowerId_(borrowerId), resourceId_(resourceId),
      borrowDate_(borrowDate), dueDate_(borrowDate.addDays(maxBorrowDays)),
      returnDate_(borrowDate), returned_(false), fine_(0.0) {}

int BorrowRecord::overdueDays(const Date& today) const {
    const Date endDate = returned_ ? returnDate_ : today;
    const int days = endDate.daysBetween(dueDate_);
    return days > 0 ? days : 0;
}

double BorrowRecord::estimatedFine(const Resource& resource, const Date& today) const {
    return resource.fine(overdueDays(today));
}

bool BorrowRecord::markReturned(const Date& returnDate, const Resource& resource,
                                double& fineAmount) {
    if (returned_) {
        fineAmount = 0.0;
        return false;
    }
    returnDate_ = returnDate;
    returned_ = true;
    fine_ = resource.fine(overdueDays(returnDate));
    fineAmount = fine_;
    return true;
}

std::string BorrowRecord::toRecord() const {
    std::ostringstream out;
    out << borrowerId_ << '|' << resourceId_ << '|' << borrowDate_.toString() << '|'
        << dueDate_.toString() << '|'
        << (returned_ ? returnDate_.toString() : std::string("-")) << '|'
        << std::fixed << std::setprecision(2) << fine_;
    return out.str();
}

bool BorrowRecord::fromRecord(const std::string& line, BorrowRecord& record) {
    const std::vector<std::string> parts = utils::split(line, '|');
    if (parts.size() != 6) {
        return false;
    }
    BorrowRecord temp;
    temp.borrowerId_ = parts[0];
    temp.resourceId_ = parts[1];
    temp.borrowDate_ = Date::fromString(parts[2]);
    temp.dueDate_ = Date::fromString(parts[3]);
    temp.fine_ = std::atof(parts[5].c_str());
    if (parts[4] == "-") {
        temp.returned_ = false;
        temp.returnDate_ = temp.borrowDate_;
    } else {
        temp.returned_ = true;
        temp.returnDate_ = Date::fromString(parts[4]);
    }
    record = temp;
    return true;
}
