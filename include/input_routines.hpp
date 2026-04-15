#ifndef __input_routines__hpp__
#define __input_routines__hpp__

#include "PropertyList.hpp"
#include "helper_functions.hpp"
#include "rapidcsv.h"
#include "dictionaries.hpp"

void injectHouseholdDocuments(PropertyList& propList) noexcept(false)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/clean/Household Documents.csv";

    // Load the CSV file into a rapidcsv::Document
    rapidcsv::Document doc(FILENAME);

    // Get the number of rows (excluding the header)
    int numRows = doc.GetRowCount();

    // Create a vector of HouseholdDocuments structs to store the results
    std::vector<HouseholdDocuments> vect;

    // Loop through each row and extract the data
    for (int i = 0; i < numRows; i++)
    {
        HouseholdDocuments data;
        data.__property_            = doc.GetCell<std::string>("Property", i);
        data.__bldg_unit_           = doc.GetCell<std::string>("Bldg-Unit", i);
        data.__primary_resident_    = doc.GetCell<std::string>("Primary Resident", i);
        data.__document_type_       = doc.GetCell<std::string>("Document Type", i);
        data.__document_title_      = doc.GetCell<std::string>("Document Title", i);
        data.__document_name_       = doc.GetCell<std::string>("Document Name", i);
        data.__document_applies_to_ = doc.GetCell<std::string>("Document Applies To", i);
        data.__date_added_          = stotm(doc.GetCell<std::string>("Date Added", i), "%m/%d/%Y");
        data.__in_resident_portal_  = doc.GetCell<std::string>("In Resident Portal?", i);
        data.__days_unsigned_       = doc.GetCell<int>("Days Unsigned", i);

        if (doc.GetCell<std::string>("Expiration Date", i) != "")
            data.__expiration_date_ = stotm(doc.GetCell<std::string>("Expiration Date", i), "%m/%d/%Y");
        else
            data.__expiration_date_str_ = "";

        if (doc.GetCell<std::string>("Date Signed", i) != "")
            data.__date_signed_ = stotm(doc.GetCell<std::string>("Date Signed", i), "%m/%d/%Y");
        else
            data.__date_signed_str_ = "";

        if (doc.GetCell<std::string>("Date Countersigned", i) != "")
            data.__date_countersigned_ = stotm(doc.GetCell<std::string>("Date Countersigned", i), "%m/%d/%Y");
        else
            data.__date_countersigned_str_ = "";

        vect.push_back(data);
    }

    // Inject the vector into the PropertyList by matching the property name 
    for (auto &item: vect)
        for (auto &prop: propList())
            if (item.__property_ == prop.__entrata_name_)
                prop.__household_documents_.push_back(item);

    // Print the number of "items" (rows of data) processed
    PRINT_NUM_ITEMS_PROCESSED(vect.size());

    sNumRowsProcessed += vect.size();

    PRINT_FUNCTION_STOP();
}

void injectLeaseData(PropertyList& propList) noexcept(false)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/clean/Lease Data.csv";

    // Load the CSV file into a rapidcsv::Document
    rapidcsv::Document doc(FILENAME);

    // Get the number of rows (excluding the header)
    int numRows = doc.GetRowCount();

    // Create a vector of LeaseData structs to store the results
    std::vector<LeaseData> vect;

    // Loop through each row and extract the data
    for (int i = 0; i < numRows; i++)
    {
        LeaseData data;
        data.__property_                 = doc.GetCell<std::string>("Property Name", i);
        data.__bldg_unit_                = doc.GetCell<std::string>("Bldg-Unit", i);
        data.__resident_                 = doc.GetCell<std::string>("Resident", i);

        if (doc.GetCell<std::string>("Application Started", i) != "")
            data.__application_started_ = stotm(doc.GetCell<std::string>("Application Started", i), "%m/%d/%Y");
        else
            data.__application_started_str_ = "";

        if (doc.GetCell<std::string>("Application Approved", i) != "")
            data.__application_approved_ = stotm(doc.GetCell<std::string>("Application Approved", i), "%m/%d/%Y");
        else
            data.__application_approved_str_ = "";

        data.__scheduled_rent_charges_   = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Scheduled Rent Charges", i));
        data.__lease_status_             = doc.GetCell<std::string>("Lease Status", i);

        if (doc.GetCell<std::string>("Lease Start", i) != "")
            data.__lease_start_ = stotm(doc.GetCell<std::string>("Lease Start", i), "%m/%d/%Y");
        else
            data.__lease_start_str_ = "";

        if (doc.GetCell<std::string>("Move-In", i) != "")
            data.__move_in_ = stotm(doc.GetCell<std::string>("Move-In", i), "%m/%d/%Y");
        else
            data.__move_in_str_ = "";

        if (doc.GetCell<std::string>("Move-In Processed", i) != "")
            data.__move_in_processed_ = stotm(doc.GetCell<std::string>("Move-In Processed", i), "%m/%d/%Y");
        else
            data.__move_in_processed_str_ = "";

        data.__leasing_agent_ = doc.GetCell<std::string>("Leasing Agent", i);
        data.__total_deposits_ = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Total Deposits", i));

        if (doc.GetCell<std::string>("Deposits Paid", i) != "")
            data.__deposits_paid_ = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Deposits Paid", i));
        else
            data.__deposits_paid_ = 0.0f;

        data.__ending_deposits_held_ = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Ending Deposits Held", i));

        vect.push_back(data);
    }

    // Inject the vector into the PropertyList by matching the property name
    for (auto &item: vect)
        for (auto &prop: propList())
            if (item.__property_ == prop.__entrata_name_)
                prop.__lease_data_.push_back(item);
    
    // Print the number of "items" (rows of data) processed
    PRINT_NUM_ITEMS_PROCESSED(vect.size());

    sNumRowsProcessed += vect.size();

    PRINT_FUNCTION_STOP();
}

void injectMoveIns(PropertyList& propList) noexcept(false)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/clean/Move-Ins.csv";

    // Load the CSV file into a rapidcsv::Document
    rapidcsv::Document doc(FILENAME);

    // Get the number of rows (excluding the header)
    int numRows = doc.GetRowCount();

    // Create a vector of MoveIns structs to store the results
    std::vector<MoveIns> vect;

    // Loop through each row and extract the data
    for (int i = 0; i < numRows; i++)
    {
        MoveIns data;
        
        data.__property_            = doc.GetCell<std::string>("Property", i);
        data.__bldg_unit_           = doc.GetCell<std::string>("Bldg-Unit", i);
        data.__unit_type_           = doc.GetCell<std::string>("Unit Type", i);
        data.__resident_            = doc.GetCell<std::string>("Resident", i);
        data.__email_               = doc.GetCell<std::string>("Email", i);
        data.__primary_phone_       = doc.GetCell<std::string>("Primary Phone", i);

        if (doc.GetCell<std::string>("Scheduled Move-In Date", i) != "")
            data.__move_in_date_ = stotm(doc.GetCell<std::string>("Scheduled Move-In Date", i), "%m/%d/%Y");
        else
            data.__move_in_date_str_ = "";

        if (doc.GetCell<std::string>("Lease Start Date", i) != "")
            data.__lease_start_date_ = stotm(doc.GetCell<std::string>("Lease Start Date", i), "%m/%d/%Y");
        else
            data.__lease_start_date_str_ = "";

        if (doc.GetCell<std::string>("Lease End Date", i) != "")
            data.__lease_end_date_ = stotm(doc.GetCell<std::string>("Lease End Date", i), "%m/%d/%Y");
        else
            data.__lease_end_date_str_ = "";

        data.__source_            = doc.GetCell<std::string>("Source", i);
        data.__leasing_agent_     = doc.GetCell<std::string>("Leasing Agent", i);
        data.__market_rent_       = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Market Rent", i));
        data.__scheduled_charges_ = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Scheduled Charges", i));
        data.__deposit_held_      = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Deposit Held", i));
        data.__balance_           = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Balance", i));

        vect.push_back(data);
    }

    // Inject the vector into the PropertyList by matching the property name
    for (auto &item: vect)
        for (auto &prop: propList())
            if (item.__property_ == prop.__entrata_name_)
                prop.__move_ins_.push_back(item);

    // Print the number of "items" (rows of data) processed
    PRINT_NUM_ITEMS_PROCESSED(vect.size());

    sNumRowsProcessed += vect.size();

    PRINT_FUNCTION_STOP();
}

void injectResidentData(PropertyList& propList) noexcept(false)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/clean/Resident Data.csv";

    // Load the CSV file into a rapidcsv::Document
    rapidcsv::Document doc(FILENAME);

    // Get the number of rows (excluding the header)
    int numRows = doc.GetRowCount();

    // Create a vector of ResidentData structs to store the results
    std::vector<ResidentData> vect;

    // Loop through each row and extract the data
    for (int i = 0; i < numRows; i++)
    {
        ResidentData data;

        data.__property_            = doc.GetCell<std::string>("Property", i);
        data.__name_                = doc.GetCell<std::string>("Name", i);
        data.__occupant_status_     = doc.GetCell<std::string>("Occupant Status", i);
        data.__bldg_unit_           = doc.GetCell<std::string>("Bldg-Unit", i);

        if (doc.GetCell<std::string>("Application Completed", i) != "")
            data.__application_completed_ = stotm(doc.GetCell<std::string>("Application Completed", i), "%m/%d/%Y");
        else
            data.__application_completed_str_ = "";

        if (doc.GetCell<std::string>("Application Approved", i) != "")
            data.__application_approved_ = stotm(doc.GetCell<std::string>("Application Approved", i), "%m/%d/%Y");
        else
            data.__application_approved_str_ = "";

        if (doc.GetCell<std::string>("Lease Started", i) != "")
            data.__lease_started_ = stotm(doc.GetCell<std::string>("Lease Started", i), "%m/%d/%Y");
        else
            data.__lease_started_str_ = "";

        if (doc.GetCell<std::string>("Lease Completed", i) != "")
            data.__lease_completed_ = stotm(doc.GetCell<std::string>("Lease Completed", i), "%m/%d/%Y");
        else
            data.__lease_completed_str_ = "";

        if (doc.GetCell<std::string>("Lease Approved", i) != "")
            data.__lease_approved_ = stotm(doc.GetCell<std::string>("Lease Approved", i), "%m/%d/%Y");
        else
            data.__lease_approved_str_ = "";

        if (doc.GetCell<std::string>("Current Lease Start", i) != "")
            data.__current_lease_start_ = stotm(doc.GetCell<std::string>("Current Lease Start", i), "%m/%d/%Y");
        else
            data.__current_lease_start_str_ = "";

        if (doc.GetCell<std::string>("Move-In Date", i) != "")
            data.__move_in_date_ = stotm(doc.GetCell<std::string>("Move-In Date", i), "%m/%d/%Y");
        else
            data.__move_in_date_str_ = "";

        data.__scheduled_rent_ = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Scheduled Rent", i));
        data.__leasing_agent_  = doc.GetCell<std::string>("Leasing Agent (Assigned)", i);

        vect.push_back(data);
    }

    // Inject the vector into the PropertyList by matching the property name
    for (auto &item: vect)
        for (auto &prop: propList())
            if (item.__property_ == prop.__entrata_name_)
                prop.__resident_data_.push_back(item);

    // Print the number of "items" (rows of data) processed
    PRINT_NUM_ITEMS_PROCESSED(vect.size());

    sNumRowsProcessed += vect.size();

    PRINT_FUNCTION_STOP();
}

void injectTransfers(PropertyList& propList) noexcept(false)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/clean/Transfers.csv";

    // Load the CSV file into a rapidcsv::Document
    rapidcsv::Document doc(FILENAME);

    // Get the number of rows (excluding the header)
    int numRows = doc.GetRowCount();

    // Create a vector of Transfers structs to store the results
    std::vector<Transfers> vect;

    // Loop through each row and extract the data
    for (int i = 0; i < numRows; i++)
    {
        Transfers data;
        data.__property_            = doc.GetCell<std::string>("Property", i);
        data.__bldg_unit_           = doc.GetCell<std::string>("Bldg-Unit", i);
        data.__unit_type_           = doc.GetCell<std::string>("Unit Type", i);
        data.__resident_            = doc.GetCell<std::string>("Resident", i);
        data.__email_               = doc.GetCell<std::string>("Email", i);
        data.__prior_bldg_unit_     = doc.GetCell<std::string>("Prior Bldg-Unit", i);
        data.__current_lease_dates_ = doc.GetCell<std::string>("Current Lease Dates", i);
        data.__prior_lease_dates_   = doc.GetCell<std::string>("Prior Lease Dates", i);
        data.__leasing_agent_       = doc.GetCell<std::string>("Leasing Agent", i);
        data.__prior_lease_rent_    = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Prior Lease Rent", i));
        data.__primary_phone_       = doc.GetCell<std::string>("Primary Phone", i);
        data.__scheduled_charges_   = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Scheduled Charges", i));
        data.__deposit_held_        = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Deposit Held", i));
        data.__balance_             = parseFloatWithCommaAndParentheses(doc.GetCell<std::string>("Balance", i));

        vect.push_back(data);
    }

    // Inject the vector into the PropertyList by matching the property name
    for (auto &item: vect)
        for (auto &prop: propList())
            if (item.__property_ == prop.__entrata_name_)
                prop.__transfers_.push_back(item);

    // Print the number of "items" (rows of data) processed
    PRINT_NUM_ITEMS_PROCESSED(vect.size());

    sNumRowsProcessed += vect.size();

    PRINT_FUNCTION_STOP();
}

void injectWorkOrderDetails(PropertyList& propList) noexcept(false)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/clean/Work Order Details_clean.csv";

    // Load the CSV file into a rapidcsv::Document
    rapidcsv::Document doc(FILENAME);

    // Get the number of rows (excluding the header)
    int numRows = doc.GetRowCount();

    // Create a vector of WorkOrderDetails structs to store the results
    std::vector<WorkOrderDetails> vect;

    // Loop through each row and extract the data
    for (int i = 0; i < numRows; i++)
    {
        WorkOrderDetails data;

        data.__property_          = doc.GetCell<std::string>("Property", i);
        data.__reference_         = doc.GetCell<std::string>("Reference", i);
        data.__bldg_unit_         = doc.GetCell<std::string>("BLDG-Unit", i);

        if (doc.GetCell<std::string>("Move-In Date", i) != "")
            data.__move_in_date_ = stotm(doc.GetCell<std::string>("Move-In Date", i), "%m/%d/%Y");
        else
            data.__move_in_date_str_ = "";
        
        data.__created_           = doc.GetCell<std::string>("Created", i);
        data.__status_            = doc.GetCell<std::string>("Status", i);
        data.__priority_          = doc.GetCell<std::string>("Priority", i);
        data.__work_order_type_   = doc.GetCell<std::string>("Work Order Type", i);
        data.__problem_           = doc.GetCell<std::string>("Problem", i);
        data.__location_          = doc.GetCell<std::string>("Location", i);
        data.__description_       = doc.GetCell<std::string>("Description", i);
        data.__closed_            = doc.GetCell<std::string>("Closed", i);
        
        vect.push_back(data);
    }

    // Inject the vector into the PropertyList by matching the property name
    for (auto &item: vect)
        for (auto &prop: propList())
            if (item.__property_ == prop.__entrata_name_)
                prop.__work_order_details_.push_back(item);

    // Print the number of "items" (rows of data) processed
    PRINT_NUM_ITEMS_PROCESSED(vect.size());

    sNumRowsProcessed += vect.size();

    PRINT_FUNCTION_STOP();
}

#endif // __input_routines__hpp__