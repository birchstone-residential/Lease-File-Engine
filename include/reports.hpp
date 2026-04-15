#ifndef __reports__hpp__
#define __reports__hpp__

#include <vector>

struct HouseholdDocuments
{
    std::string __property_;
    std::string __bldg_unit_;
    std::string __primary_resident_;
    std::string __document_type_;
    std::string __document_title_;
    std::string __document_name_;
    std::string __document_applies_to_;
    std::tm     __date_added_;
    std::string __in_resident_portal_;
    int         __days_unsigned_;
    std::tm     __expiration_date_;
    std::string __expiration_date_str_ = "~";
    std::tm     __date_signed_;
    std::string __date_signed_str_ = "~";
    std::tm     __date_countersigned_;
    std::string __date_countersigned_str_ = "~";
};

struct LeaseData
{
    std::string __property_;
    std::string __bldg_unit_;
    std::string __resident_;
    std::tm     __application_started_;
    std::string __application_started_str_ = "~";
    std::tm     __application_approved_;
    std::string __application_approved_str_ = "~";
    float       __scheduled_rent_charges_;
    std::string __lease_status_;
    std::tm     __lease_start_;
    std::string __lease_start_str_ = "~";
    std::tm     __move_in_;
    std::string __move_in_str_ = "~";
    std::tm     __move_in_processed_;
    std::string __move_in_processed_str_ = "~";
    std::string __leasing_agent_;
    float       __total_deposits_;
    float       __deposits_paid_;
    float       __ending_deposits_held_;
};

struct MoveIns
{
    std::string __property_;
    std::string __bldg_unit_;
    std::string __unit_type_;
    std::string __resident_;
    std::string __email_;
    std::string __primary_phone_;
    std::tm     __move_in_date_;
    std::string __move_in_date_str_ = "~";
    std::tm     __lease_start_date_;
    std::string __lease_start_date_str_ = "~";
    std::tm     __lease_end_date_;
    std::string __lease_end_date_str_ = "~";
    std::string __source_;
    std::string __leasing_agent_;
    float       __market_rent_;
    float       __scheduled_charges_;
    float       __deposit_held_;
    float       __balance_;
};

struct ResidentData
{
    std::string __property_;
    std::string __name_;
    std::string __occupant_status_;
    std::string __bldg_unit_;
    std::tm     __application_completed_;
    std::string __application_completed_str_ = "~";
    std::tm     __application_approved_;
    std::string __application_approved_str_ = "~";
    std::tm     __lease_started_;
    std::string __lease_started_str_ = "~";
    std::tm     __lease_completed_;
    std::string __lease_completed_str_ = "~";
    std::tm     __lease_approved_;
    std::string __lease_approved_str_ = "~";
    std::tm     __current_lease_start_;
    std::string __current_lease_start_str_ = "~";
    std::tm     __move_in_date_;
    std::string __move_in_date_str_ = "~";
    float       __scheduled_rent_;
    std::string __leasing_agent_;
};

struct Transfers
{
    std::string __property_;
    std::string __bldg_unit_;
    std::string __unit_type_;
    std::string __resident_;
    std::string __email_;
    std::string __prior_bldg_unit_;
    std::string __current_lease_dates_;
    std::string __prior_lease_dates_;
    std::string __leasing_agent_;
    float       __prior_lease_rent_;
    std::string __primary_phone_;
    float       __scheduled_charges_;
    float       __deposit_held_;
    float       __balance_;
};

struct WorkOrderDetails
{
    // Property,Reference,BLDG-Unit,"Move-In Date",Created,Status,Priority,"Work Order Type",Problem,Location,Description,Closed
    std::string __property_;
    std::string __reference_;
    std::string __bldg_unit_;
    std::tm     __move_in_date_;
    std::string __move_in_date_str_ = "~";
    std::string __created_;
    std::string __status_;
    std::string __priority_;
    std::string __work_order_type_;
    std::string __problem_;
    std::string __location_;
    std::string __description_;
    std::string __closed_;
};

#endif // __reports__hpp__