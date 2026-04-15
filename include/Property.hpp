#ifndef __Property__hpp__
#define __Property__hpp__

#include "reports.hpp"

struct Property {
    Property() = default;
    ~Property() = default;

    std::string __name_;
    std::string __entrata_name_;
    unsigned    __id_;

    std::vector<HouseholdDocuments> __household_documents_;
    std::vector<LeaseData>          __lease_data_;
    std::vector<MoveIns>            __move_ins_;
    std::vector<ResidentData>       __resident_data_;
    std::vector<Transfers>          __transfers_;
    std::vector<WorkOrderDetails>   __work_order_details_;
};

#endif // __Property__hpp__