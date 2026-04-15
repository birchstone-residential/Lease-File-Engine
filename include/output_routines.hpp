#ifndef __output_routines__hpp__
#define __output_routines__hpp__

#include "PropertyList.hpp"
#include "dictionaries.hpp"
#include "helper_functions.hpp"

static const unsigned int MAX_RANDOM_PROPERTY_ID   = 10;
static const unsigned int LEASE_GENERATED_TIMELINE = 3;
static const unsigned int RESIDENT_SIGNED_TIMELINE = 5;
static const unsigned int LEASE_APPROVED_TIMELINE  = 5;

enum class ApprovalTimelineCaseScenarios : unsigned
{
    ApprovalTimelineCorrect   = 0,
    ApprovalTimelineIncorrect = 1,
    Transfer                  = 2,
    InvalidData               = 3, 
};


std::vector<MoveIns> getSelectedLeases() noexcept(false)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/bin/Selected Leases.csv";

    // Load the CSV file into a rapidcsv::Document
    rapidcsv::Document doc(FILENAME);

    // Get the number of rows (excluding the header)
    int numRows = doc.GetRowCount();

    // Create a vector of MoveIns structs to store the results
    std::vector<MoveIns> selectedLeases;

    for (int i = 0; i < numRows; i++)
    {
        MoveIns data;

        data.__property_          = doc.GetCell<std::string>("Property", i);
        data.__bldg_unit_         = doc.GetCell<std::string>("Bldg-Unit", i);
        data.__unit_type_         = doc.GetCell<std::string>("Unit Type", i);
        data.__resident_          = doc.GetCell<std::string>("Resident", i);
        data.__move_in_date_      = stotm(doc.GetCell<std::string>("Move-In Date", i), "%Y/%m/%d");
        data.__lease_start_date_  = stotm(doc.GetCell<std::string>("Lease Start Date", i), "%Y/%m/%d");
        data.__lease_end_date_    = stotm(doc.GetCell<std::string>("Lease End Date", i), "%Y/%m/%d");
        data.__source_            = doc.GetCell<std::string>("Source", i);
        data.__leasing_agent_     = doc.GetCell<std::string>("Leasing Agent", i);
        data.__market_rent_       = doc.GetCell<float>("Market Rent", i);
        data.__scheduled_charges_ = doc.GetCell<float>("Scheduled Charges", i);
        data.__deposit_held_      = doc.GetCell<float>("Deposit Held", i);
        data.__balance_           = doc.GetCell<float>("Balance", i);

        selectedLeases.push_back(data);
    }

    PRINT_FUNCTION_STOP();

    return selectedLeases;
}

Property& getPropertyFromPropList(PropertyList& propList, const std::string& name)
{
    for (auto &prop: propList())
    {
        if (prop.__name_ == name)
        {
            return prop;
        }
    }
}

bool checkIDUploaded(Property& prop, const MoveIns& lease)
{
    if (prop.__name_ == lease.__property_)
    {
        for (auto& item: prop.__household_documents_)
        {
            if (item.__bldg_unit_ == lease.__bldg_unit_  &&  item.__document_type_ == "Applicant identification")
            {
                //std::cout << "Found ID Upload for " << lease.__bldg_unit_ << std::endl;
                return true;
            }
        }
    }

    return false;
}

ApprovalTimelineCaseScenarios checkApprovalTimelineAccuracy(Property& prop, const MoveIns& lease)
{
    std::cout << "Checking approval timeline accuracy for " << lease.__property_ << "'s: " << lease.__bldg_unit_ << std::endl;
    bool foundInResidentData = false;

    for (auto &item: prop.__resident_data_)
    {
        if (item.__bldg_unit_ == lease.__bldg_unit_)
        {
            std::cout << "Found unit in Resident Data: " << item.__bldg_unit_ << std::endl;

            ///< TODO: Search for app submitted versus approved
            bool isWithinTimeline = isWithinDaysAfter(item.__application_approved_, item.__application_completed_, 7);
            
            if (isWithinTimeline)
            {
                return ApprovalTimelineCaseScenarios::ApprovalTimelineCorrect;
            }
            else
            {
                return ApprovalTimelineCaseScenarios::ApprovalTimelineIncorrect;
            }
        }
    }

    if (!foundInResidentData)
    {
        for (auto &item: prop.__transfers_)
        {
            if (item.__prior_bldg_unit_ == lease.__bldg_unit_)
            {
                std::cout << "Found unit in Transfers: " << item.__bldg_unit_ << std::endl;
                return ApprovalTimelineCaseScenarios::Transfer;
            }
        }
    }

    std::cout << "No matching unit found in Resident Data or Transfers." << std::endl;
    return ApprovalTimelineCaseScenarios::InvalidData;
}

bool checkWelcomeLetter(Property& prop, const MoveIns& lease)
{
    for (auto& item: prop.__household_documents_)
    {
        if (item.__bldg_unit_ == lease.__bldg_unit_)
        {
            if (item.__document_type_ == "Welcome/Prorate Letter")
            {
                std::cout << "Found welcome letter for unit: " << item.__bldg_unit_ << std::endl;
                return true;
            }
            else if (item.__document_type_ == "Other eSigned Lease"  &&  item.__document_title_ == "Welcome Letter Statement - DepAlt")
            {
                return true;
            }

        }
    }
    return false;
}

bool checkLeaseGeneratedTimeline(Property& prop, const MoveIns& lease)
{
    for (auto &item: prop.__resident_data_)
    {
        if (item.__bldg_unit_ == lease.__bldg_unit_)
        {
            bool isWithinTimeline = isWithinDaysAfter_NoSundays(item.__application_approved_, item.__lease_started_, LEASE_GENERATED_TIMELINE);

            if (isWithinTimeline)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
    }

    return false;
}

bool checkResidentSignedTimeline(Property& prop, const MoveIns& lease)
{
    for (auto& item: prop.__resident_data_)
    {
        if (item.__bldg_unit_ == lease.__bldg_unit_)
        {
            bool isWithinTimeline = isWithinDaysAfter_NoSundays(item.__lease_started_, item.__lease_completed_, RESIDENT_SIGNED_TIMELINE);

            if (isWithinTimeline)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
    }

    return false;
}

bool checkLeaseApprovedTimeline(Property& prop, const MoveIns& lease)
{
    for (auto& item: prop.__resident_data_)
    {
        if (item.__bldg_unit_ == lease.__bldg_unit_)
        {
            bool isWithinTimeline = isWithinDaysAfter(item.__lease_completed_, item.__lease_approved_, LEASE_APPROVED_TIMELINE);

            if (isWithinTimeline)
            {
                return true;
            }
            else
            {
                return false;
            }
        }
    }

    return false;
}

bool checkLeaseFileChecklist(Property& prop, const MoveIns& lease)
{
    for (auto &item: prop.__household_documents_)
    {
        if (lease.__bldg_unit_ == item.__bldg_unit_)
        {
            if (item.__document_type_ == "Lease File Checklist")
            {
                return true;
            }
        }
    }

    return false;
}

/*
bool checkEntrataMoveInCompleted(Property& prop, const MoveIns& lease)
{
    for (auto &item: prop.__lease_data_)
    {
        if (lease.__bldg_unit_ == item.__bldg_unit_)
        {
            if (isSameDay(item.__move_in_, item.__move_in_processed_))
            {
                //std::cout << "Entrata Move-In Completed same day for unit: " << lease.__bldg_unit_ << std::endl;
                return true;
            }
            else
            {
                //std::cout << "Entrata Move-In NOT Completed same day for unit: " << lease.__bldg_unit_ << std::endl;
                return false;
            }
        }
    }

    return false;
}
*/

bool checkWorkOrderEntered(Property& prop, const MoveIns& lease)
{
    std::cout << "Checking work order entered for " << lease.__property_ << "'s: " << lease.__bldg_unit_ << std::endl;


    for (auto &item: prop.__work_order_details_)
    {
        if (lease.__bldg_unit_ == item.__bldg_unit_)
        {
            flexDate workOrderCreated = item.__created_;
            if (isWithinDaysAfter(workOrderCreated.__date_, lease.__move_in_date_, 2))
            {
                //std::cout << "Found work order created within 2 days after move-in date for unit: " << lease.__bldg_unit_ << std::endl;
                return true;
            }
            else
            {
                //std::cout << "No work order created within 2 days after move-in date for unit: " << lease.__bldg_unit_ << std::endl;
                return false;
            }
        }
    }

    return false;
}

bool checkCompletedInventoryAndConditionsUploaded(Property& prop, const MoveIns& lease)
{
    for (auto &item: prop.__household_documents_)
    {
        if (item.__bldg_unit_ == lease.__bldg_unit_)
        {
            if (item.__document_type_ == "Inventory and Conditions")
            {
                //std::cout << "Found completed inventory and conditions for unit: " << item.__bldg_unit_ << std::endl;
                return true;
            }

        }
    }

    return false;
}

//////////////////////////////////////////////

// Utility to create bin directory
void createBinDirectory()
{
    std::string path = "data/" + sExportDate + "/bin/";
    std::cout << "~ Creating directory: \t\t (" << path << ")" << std::endl;
    fs::create_directories(path);
}

void writeSelectedLeases(PropertyList& propList)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/bin/Selected Leases.csv";

    // Create a CSV file and write the header
    std::ofstream outFS(FILENAME);
    if (!outFS.is_open())
    {
        throw std::runtime_error("Failed to open file: " + FILENAME);
    }

    std::vector<std::pair<unsigned int, unsigned int> > randomPropertyIDs;

    for (int i = 0; i < MAX_RANDOM_PROPERTY_ID; i++)
    {
        unsigned int randomID = random_uint(1, static_cast<unsigned>(PropertyNameDictionary::Count) - 1);

        for (int i = 0; i < randomPropertyIDs.size(); i++)
        {
            // Check for duplicate random IDs
            if (randomPropertyIDs[i].first == randomID)
            {
                randomID = random_uint(1, static_cast<unsigned>(PropertyNameDictionary::Count) - 1);
                i = -1; // Reset loop to check again
            }

            // Verify selected property has 1+ move-ins, reroll if 0
            for (auto &prop: propList())
            {
                if (prop.__id_ == randomID  &&  prop.__move_ins_.size() == 0)
                {
                    std::cout << "Property ID " << randomID << " has no move-ins, generating a new random ID." << std::endl;
                    randomID = random_uint(1, static_cast<unsigned>(PropertyNameDictionary::Count) - 1);
                    i = -1; // Reset loop to check again
                    break;
                }
            }
        }

        // randomID represents the integer tied to property name in PropertyNameDictionary, the 0 is a placeholder for the quantity of move-ins; assigned later
        randomPropertyIDs.push_back(std::make_pair(randomID, 0));
        //std::cout << "Random property ID generated: " << randomID << " | " << propertyNameMap[static_cast<PropertyNameDictionary>(randomID)] << std::endl;
    }

    std::tm leasingWeek = stotm(sExportDate_Forward_Slash_Format, "%Y/%m/%d");
    std::tm lastWeek    = subtractDays(leasingWeek, 7); // Subtract 7 days to get the leasing week
    std::tm lastMonday  = mostRecentMonday(lastWeek); // Get the most recent Monday

    // Write the header to the CSV file
    outFS << "Leasing Week,Property,Bldg-Unit,Unit Type,Resident,Move-In Date,Lease Start Date,Lease End Date,Source,Leasing Agent,Market Rent,Scheduled Charges,Deposit Held,Balance" << std::endl;

    for (int i = 0; i < randomPropertyIDs.size(); i++)
    {
        unsigned int propertyID = randomPropertyIDs[i].first;
        std::cout << "ID: " << propertyID << " | " << propertyNameMap[static_cast<PropertyNameDictionary>(propertyID)] << std::endl;

        for (auto &prop: propList())
        {
            if (prop.__id_ == propertyID)
            {
                std::cout << "Number of move-ins: " << prop.__move_ins_.size() << std::endl;
                bool badSelection = false;
                bool foundInResidentData = false;

                do
                {
                    randomPropertyIDs[i].second = random_uint(0, prop.__move_ins_.size() - 1);
                    std::cout << "Selected move-in entry with index: " << randomPropertyIDs[i].second << std::endl;

                    std::string bldg_unit = prop.__move_ins_[randomPropertyIDs[i].second].__bldg_unit_;

                    while (bldg_unit == "")
                    {
                        std::cout << "Bldg-Unit is empty, selecting another move-in entry." << std::endl;
                        randomPropertyIDs[i].second = random_uint(0, prop.__move_ins_.size() - 1);
                        bldg_unit = prop.__move_ins_[randomPropertyIDs[i].second].__bldg_unit_;
                    }

                    for (auto &item: prop.__resident_data_)
                    {
                        if (item.__bldg_unit_ == bldg_unit)
                        {
                            foundInResidentData = true;
                            std::cout << "Found matching resident data for unit: " << bldg_unit << std::endl;
                            
                            if (item.__application_completed_str_ == "" || item.__application_approved_str_ == "")
                            {
                                std::cout << "Missing application dates for unit: " << bldg_unit << std::endl;
                                std::cout << "Skipping this move-in entry." << std::endl;
                                badSelection = true;
                                break;
                            }
                            else
                            {
                                badSelection = false;
                                std::cout << "Valid move-in entry selected." << std::endl;
                                break;
                            }
                        }
                    }

                    if (!foundInResidentData)
                    {
                        std::cout << "No matching resident data found for unit: " << bldg_unit << std::endl;
                        std::cout << "Searching Transfers Data..." << std::endl;
                        
                        for (auto &item: prop.__transfers_)
                        {
                            if (item.__prior_bldg_unit_ == bldg_unit)
                            {
                                std::cout << "Found matching transfer data for unit: " << bldg_unit << std::endl;
                                break;
                            }
                        }
                    }
                    
                } while (badSelection);

                std::cout << std::endl;

                outFS << tmtostr(lastMonday) << "," // Leasing Week
                      << prop.__name_ << ","
                      << prop.__move_ins_[randomPropertyIDs[i].second].__bldg_unit_ << ","
                      << prop.__move_ins_[randomPropertyIDs[i].second].__unit_type_ << ","
                      << encloseInQuotes(prop.__move_ins_[randomPropertyIDs[i].second].__resident_) << ",";

                if (prop.__move_ins_[randomPropertyIDs[i].second].__move_in_date_str_ == "~")
                    outFS << tmtostr(prop.__move_ins_[randomPropertyIDs[i].second].__move_in_date_) << ",";
                else
                    outFS << ",";

                if (prop.__move_ins_[randomPropertyIDs[i].second].__lease_start_date_str_ == "~")
                    outFS << tmtostr(prop.__move_ins_[randomPropertyIDs[i].second].__lease_start_date_) << ",";
                else
                    outFS << ",";

                if (prop.__move_ins_[randomPropertyIDs[i].second].__lease_end_date_str_ == "~")
                    outFS << tmtostr(prop.__move_ins_[randomPropertyIDs[i].second].__lease_end_date_) << ",";
                else
                    outFS << ",";

                outFS << prop.__move_ins_[randomPropertyIDs[i].second].__source_ << ","
                      << encloseInQuotes(prop.__move_ins_[randomPropertyIDs[i].second].__leasing_agent_) << ","
                      << prop.__move_ins_[randomPropertyIDs[i].second].__market_rent_ << ","
                      << prop.__move_ins_[randomPropertyIDs[i].second].__scheduled_charges_ << ","
                      << prop.__move_ins_[randomPropertyIDs[i].second].__deposit_held_ << ","
                      << prop.__move_ins_[randomPropertyIDs[i].second].__balance_ << std::endl;
            }
        }
    }

    if ( fs::exists(FILENAME) )
    {
        sNumFilesGenerated += 1;
        PRINT_WRITE_FILE_SUCCESS_MSG(FILENAME);
    }
    else
    {   
        PRINT_WRITE_FILE_FAILURE_MSG(FILENAME);
        throw std::runtime_error("❌ Failed to generate file: " + FILENAME);
    }

    outFS.close();

    PRINT_FUNCTION_STOP();
}

void writeAuditReview(PropertyList& propList) noexcept(false)
{
    PRINT_FUNCTION_START();

    static const std::string FILENAME = "data/" + sExportDate + "/bin/Audit Review.csv";

    std::ofstream outFS(FILENAME);
    if (!outFS)
    {
        PRINT_WRITE_FILE_FAILURE_MSG(FILENAME);
        throw std::runtime_error("❌ Failed to generate file: " + FILENAME);
    }

    std::vector<MoveIns> selectedLeases = getSelectedLeases();

    int numRowsInSheet = countRowsWithData("attachments/downloaded_sheet.csv");
    std::cout << numRowsInSheet << " rows in downloaded_sheet.csv" << std::endl;

    // Write the header to the CSV file
    outFS << "Leasing Week,"
          << "Property,"
          << "Bldg-Unit,"
          << "Resident,"
          << "Leasing Agent,"
          << "ID Uploaded,"
          << "Approval Timeline Accuracy,"
          << "Welcome Letter,"
          << "Application Approval Total,"
          << "Deposit Paid with 48 Hours of Approval,"
          << "Scheduled Billing Accuracy,"
          << "Lease Generated Within " << LEASE_GENERATED_TIMELINE << " Days,"
          << "Resident Signed Within " << RESIDENT_SIGNED_TIMELINE << " Days,"
          << "Lease Approved Within " << LEASE_APPROVED_TIMELINE << " Days,"
          << "Lease Packet Accuracy,"
          << "Electric Compliant,"
          << "Make Ready Checklist/Inspection Completion,"
          << "Pre-Move In Total,"
          << "Move In Charges & Credits Accuracy,"
          << "Move In Payment Matches Move In Charges & Credits,"
          << "Entrata Move In Completed,"
          << "At Move In Total,"
          << "Work Order Entered,"
          << "Completed Inventory and Conditions Uploaded,"
          << "Lease File Checklist Uploaded and Signed by PM,"
          << "Post Move In Total,"
          << "Overall Average,"
          << "Score,"
          << std::endl;

    int row = 2 + (numRowsInSheet - 1);
    for (auto &item: selectedLeases)
    {
        Property* pProp = &getPropertyFromPropList(propList, item.__property_);

        short int preMoveInTotal = 0;
        std::tm leasingWeek = stotm(sExportDate_Forward_Slash_Format, "%Y/%m/%d");
        std::tm lastWeek    = subtractDays(leasingWeek, 7); // Subtract 7 days to get the leasing week
        std::tm lastMonday  = mostRecentMonday(lastWeek); // Get the most recent Monday
        bool result;

        outFS << tmtostr(lastMonday) << ","
              << item.__property_ << ","
              << item.__bldg_unit_ << ","
              << encloseInQuotes(item.__resident_) << ","
              << encloseInQuotes(item.__leasing_agent_) << ",";

        ///< SECTION: Application Approval
        // ID Uploaded
        //result = checkIDUploaded(*pProp, item);
        //outFS << (result ? "0" : "1") << ",";
        outFS << ",";

        // Approval Timeline Accuracy
        ApprovalTimelineCaseScenarios approvalStatus = checkApprovalTimelineAccuracy(*pProp, item);
        switch (approvalStatus)
        {
            case ApprovalTimelineCaseScenarios::ApprovalTimelineCorrect:
                outFS << "0,";
                break;
            case ApprovalTimelineCaseScenarios::ApprovalTimelineIncorrect:
                outFS << "1,";
                break;
            case ApprovalTimelineCaseScenarios::Transfer:
                outFS << "Transfer,";
                break;
            case ApprovalTimelineCaseScenarios::InvalidData:
                outFS << "Error,";
                break;
        }

        // Welcome Letter
        result = checkWelcomeLetter(*pProp, item);
        outFS << (result ? "0," : "1,");

        ///< TOTAL: Application Approval
        outFS << "=sum(F" << row << ":H" << row << "),";

        ///< SECTION: Pre-Move In
        // Deposit Paid with 48 Hours of Approval
        outFS << ","; 

        // Scheduled Billing Accuracy
        outFS << ",";

        // Lease Generated Within X Amount of Days
        result = checkLeaseGeneratedTimeline(*pProp, item);
        outFS << (result ? "0," : "1,");
        
        // Resident Signed Within X Days
        result = checkResidentSignedTimeline(*pProp, item);
        outFS << (result ? "0," : "1,");

        // Lease Approved Within X Days
        result = checkLeaseApprovedTimeline(*pProp, item);
        outFS << (result ? "0," : "1,");

        // Lease Packet Accuracy
        outFS << ",";

        // Electric Compliant
        outFS << ",";

        // Make Ready Checklist/Inspection Completion
        result = checkLeaseFileChecklist(*pProp, item);
        outFS << (result ? "0," : "1,");

        ///< TOTAL: Pre-Move In
        outFS << "=sum(J" << row << ":Q" << row << "),";
        
        ///< SECTION: At Move In
        // Move In Charges & Credits Accuracy
        outFS << ",";

        // Move In Payment Matches Move In Charges & Credits
        outFS << ",";

        // Entrata Move In Completed
        //result = checkEntrataMoveInCompleted(*pProp, item);
        //outFS << (result ? "0," : "1,");
        outFS << ",";

        ///< TOTAL: At Move In
        outFS << "=sum(S" << row << ":U" << row << "),";

        // Work Order Entered
        result = checkWorkOrderEntered(*pProp, item);
        outFS << (result ? "1," : "0,");

        // Completed Inventory and Conditions Uploaded
        result = checkCompletedInventoryAndConditionsUploaded(*pProp, item);
        outFS << (result ? "0," : "1,");

        // Lease File Checklist Uploaded and Signed by PM
        outFS << ",";

        ///< TOTAL: Post Move In
        outFS << "=sum(W" << row << ":Y" << row << "),";

        // Overall Average
        std::string average = "=average(I" + std::to_string(row) + ",R" + std::to_string(row) + ",V" + std::to_string(row) + ",Z" + std::to_string(row) + ")";
        outFS << encloseInQuotes(average) << ",";

        // Score
        std::string score = "=IF(AA" + std::to_string(row) + "<=1.5,100,IF(AA" + std::to_string(row) + "<=2.5,75,IF(AA" + std::to_string(row) + "<=3.5,50,IF(AA" + std::to_string(row) + "<=4.5,25,0))))";
        outFS << encloseInQuotes(score) << ",";

        outFS << std::endl;

        row++;

        //std::cout << std::endl;
    }

    if ( fs::exists(FILENAME) )
    {
        sNumFilesGenerated += 1;
        PRINT_WRITE_FILE_SUCCESS_MSG(FILENAME);
    }
    else
    {   
        PRINT_WRITE_FILE_FAILURE_MSG(FILENAME);
        throw std::runtime_error("❌ Failed to generate file: " + FILENAME);
    }

    outFS.close();

    PRINT_FUNCTION_STOP();
}




#endif // __output_routines__hpp__
