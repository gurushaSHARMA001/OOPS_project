#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>
#include <limits>

using namespace std;

// ============================================================================
// UTILITY FUNCTIONS (Date & Input Helpers)
// ============================================================================

// Returns current system date as YYYY-MM-DD
string getCurrentDate() {
    time_t now = time(0);
    tm* ltm = localtime(&now);
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", ltm);
    return string(buffer);
}

// Adds a given number of days to the current date and returns YYYY-MM-DD
string calculateExpiryDate(int daysToAdd) {
    time_t now = time(0);
    now += static_cast<time_t>(daysToAdd) * 24 * 60 * 60;
    tm* ltm = localtime(&now);
    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", ltm);
    return string(buffer);
}

// Clears invalid input buffer
void clearInputBuffer() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

// ============================================================================
// MODULE 2 MODEL: Membership Plan Class
// ============================================================================
class Plan {
private:
    int planId;
    string planName;
    int durationDays;
    double fee;

public:
    Plan(int id, string name, int days, double cost)
        : planId(id), planName(name), durationDays(days), fee(cost) {}

    // Getters
    int getPlanId() const { return planId; }
    string getPlanName() const { return planName; }
    int getDurationDays() const { return durationDays; }
    double getFee() const { return fee; }

    // Setters
    void setFee(double newFee) { fee = newFee; }
    void setDurationDays(int days) { durationDays = days; }

    void display() const {
        cout << left << setw(8) << planId
             << setw(20) << planName
             << setw(15) << (to_string(durationDays) + " Days")
             << "$" << fixed << setprecision(2) << fee << endl;
    }
};

// ============================================================================
// MODULE 1 & 3 MODEL: Member Class
// ============================================================================
class Member {
private:
    int memberId;
    string name;
    string phone;
    int planId;
    string planName;
    string joinDate;
    string expiryDate;
    bool isActive;

public:
    Member(int id, string memberName, string memberPhone, int pId, string pName, int durationDays)
        : memberId(id), name(memberName), phone(memberPhone), planId(pId), planName(pName), isActive(true) {
        joinDate = getCurrentDate();
        expiryDate = calculateExpiryDate(durationDays);
    }

    // Getters
    int getMemberId() const { return memberId; }
    string getName() const { return name; }
    string getPhone() const { return phone; }
    string getPlanName() const { return planName; }
    string getExpiryDate() const { return expiryDate; }
    bool getStatus() const { return isActive; }

    // Setters & Updaters
    void updatePhone(const string& newPhone) { phone = newPhone; }

    // Module 3: Renews membership from today's date
    void renewMembership(int newPlanId, const string& newPlanName, int durationDays) {
        planId = newPlanId;
        planName = newPlanName;
        expiryDate = calculateExpiryDate(durationDays);
        isActive = true;
    }

    // Checks validity against current system date (Lexicographical comparison works for YYYY-MM-DD)
    void refreshValidityStatus() {
        string today = getCurrentDate();
        isActive = (expiryDate >= today);
    }

    void display() const {
        cout << left << setw(8) << memberId
             << setw(20) << name
             << setw(15) << phone
             << setw(18) << planName
             << setw(14) << expiryDate
             << (isActive ? "ACTIVE" : "EXPIRED") << endl;
    }
};

// ============================================================================
// MODULE 4 MODEL: Payment Record Class
// ============================================================================
class Payment {
private:
    int paymentId;
    int memberId;
    string memberName;
    string planName;
    double amount;
    string paymentDate;

public:
    Payment(int payId, int mId, string mName, string pName, double amt)
        : paymentId(payId), memberId(mId), memberName(mName), planName(pName), amount(amt) {
        paymentDate = getCurrentDate();
    }

    double getAmount() const { return amount; }

    void display() const {
        cout << left << setw(10) << paymentId
             << setw(10) << memberId
             << setw(20) << memberName
             << setw(18) << planName
             << setw(14) << paymentDate
             << "$" << fixed << setprecision(2) << amount << endl;
    }
};

// ============================================================================
// CONTROLLER CLASS: Gym Management System
// ============================================================================
class GymSystem {
private:
    vector<Plan> plans;
    vector<Member> members;
    vector<Payment> payments;

    int nextPlanId = 101;
    int nextMemberId = 1001;
    int nextPaymentId = 5001;

    // Helper: Find Plan by ID
    Plan* findPlanById(int id) {
        for (auto& plan : plans) {
            if (plan.getPlanId() == id) return &plan;
        }
        return nullptr;
    }

    // Helper: Find Member by ID
    Member* findMemberById(int id) {
        for (auto& member : members) {
            if (member.getMemberId() == id) return &member;
        }
        return nullptr;
    }

public:
    // Constructor seeds default membership plans so the system is ready on startup
    GymSystem() {
        plans.emplace_back(nextPlanId++, "Monthly Basic", 30, 40.00);
        plans.emplace_back(nextPlanId++, "Quarterly Pro", 90, 105.00);
        plans.emplace_back(nextPlanId++, "Annual Elite", 365, 360.00);
    }

    // ------------------------------------------------------------------------
    // MODULE 1: Register and Manage Members
    // ------------------------------------------------------------------------
    void registerMember() {
        if (plans.empty()) {
            cout << "\n[!] No membership plans available. Please create a plan first.\n";
            return;
        }

        string name, phone;
        int selectedPlanId;

        cout << "\n--- Register New Member ---\n";
        clearInputBuffer();
        cout << "Enter Full Name: ";
        getline(cin, name);
        cout << "Enter Phone Number: ";
        getline(cin, phone);

        viewAllPlans();
        cout << "Select Plan ID: ";
        cin >> selectedPlanId;

        Plan* chosenPlan = findPlanById(selectedPlanId);
        if (!chosenPlan) {
            cout << "[!] Invalid Plan ID. Registration aborted.\n";
            return;
        }

        // Create Member
        Member newMember(nextMemberId, name, phone, chosenPlan->getPlanId(),
                         chosenPlan->getPlanName(), chosenPlan->getDurationDays());
        members.push_back(newMember);

        // Automatically record initial payment (Module 4 integration)
        payments.emplace_back(nextPaymentId++, nextMemberId, name,
                              chosenPlan->getPlanName(), chosenPlan->getFee());

        cout << "\n[+] Member Registered Successfully! Assigned Member ID: " << nextMemberId << "\n";
        cout << "[+] Payment of $" << chosenPlan->getFee() << " recorded.\n";
        nextMemberId++;
    }

    void viewAllMembers() {
        cout << "\n=======================================================================================\n";
        cout << left << setw(8) << "ID" << setw(20) << "Name" << setw(15) << "Phone"
             << setw(18) << "Plan" << setw(14) << "Expiry Date" << "Status\n";
        cout << "=======================================================================================\n";

        if (members.empty()) {
            cout << "No members registered yet.\n";
            return;
        }

        for (auto& member : members) {
            member.refreshValidityStatus();
            member.display();
        }
    }

    void updateMemberPhone() {
        int id;
        cout << "\nEnter Member ID to update: ";
        cin >> id;

        Member* member = findMemberById(id);
        if (!member) {
            cout << "[!] Member not found.\n";
            return;
        }

        string newPhone;
        clearInputBuffer();
        cout << "Enter New Phone Number for " << member->getName() << ": ";
        getline(cin, newPhone);
        member->updatePhone(newPhone);
        cout << "[+] Contact details updated successfully.\n";
    }

    // ------------------------------------------------------------------------
    // MODULE 2: Manage Membership Plans
    // ------------------------------------------------------------------------
    void addPlan() {
        string name;
        int days;
        double fee;

        cout << "\n--- Create New Membership Plan ---\n";
        clearInputBuffer();
        cout << "Enter Plan Name (e.g., Student Special): ";
        getline(cin, name);
        cout << "Enter Duration (in days): ";
        cin >> days;
        cout << "Enter Fee ($): ";
        cin >> fee;

        if (days <= 0 || fee < 0) {
            cout << "[!] Invalid duration or fee.\n";
            return;
        }

        plans.emplace_back(nextPlanId++, name, days, fee);
        cout << "[+] Plan '" << name << "' added successfully!\n";
    }

    void viewAllPlans() const {
        cout << "\n-----------------------------------------------------\n";
        cout << left << setw(8) << "Plan ID" << setw(20) << "Plan Name"
             << setw(15) << "Duration" << "Fee\n";
        cout << "-----------------------------------------------------\n";
        for (const auto& plan : plans) {
            plan.display();
        }
        cout << "-----------------------------------------------------\n";
    }

    // ------------------------------------------------------------------------
    // MODULE 3: Track Membership Validity & Renewals
    // ------------------------------------------------------------------------
    void checkMemberValidity() {
        int id;
        cout << "\nEnter Member ID to check validity: ";
        cin >> id;

        Member* member = findMemberById(id);
        if (!member) {
            cout << "[!] Member not found.\n";
            return;
        }

        member->refreshValidityStatus();
        cout << "\nMember: " << member->getName()
             << " | Plan: " << member->getPlanName()
             << " | Expires On: " << member->getExpiryDate()
             << " | Status: " << (member->getStatus() ? "VALID (Active)" : "EXPIRED") << "\n";
    }

    void renewMemberPlan() {
        int memberId, planId;
        cout << "\n--- Renew Membership ---\n";
        cout << "Enter Member ID: ";
        cin >> memberId;

        Member* member = findMemberById(memberId);
        if (!member) {
            cout << "[!] Member not found.\n";
            return;
        }

        viewAllPlans();
        cout << "Select Plan ID for Renewal: ";
        cin >> planId;

        Plan* chosenPlan = findPlanById(planId);
        if (!chosenPlan) {
            cout << "[!] Invalid Plan ID.\n";
            return;
        }

        member->renewMembership(chosenPlan->getPlanId(), chosenPlan->getPlanName(), chosenPlan->getDurationDays());
        payments.emplace_back(nextPaymentId++, member->getMemberId(), member->getName(),
                              chosenPlan->getPlanName(), chosenPlan->getFee());

        cout << "[+] Membership renewed until " << member->getExpiryDate() << ".\n";
        cout << "[+] Renewal payment of $" << chosenPlan->getFee() << " recorded.\n";
    }

    // ------------------------------------------------------------------------
    // MODULE 4: Manage Payments & Generate Reports
    // ------------------------------------------------------------------------
    void generateFinancialAndMemberReport() {
        double totalRevenue = 0.0;
        int activeCount = 0;
        int expiredCount = 0;

        for (auto& m : members) {
            m.refreshValidityStatus();
            if (m.getStatus()) activeCount++;
            else expiredCount++;
        }

        cout << "\n==================== PAYMENT TRANSACTION LOG ====================\n";
        cout << left << setw(10) << "Pay ID" << setw(10) << "Mem ID" << setw(20) << "Member Name"
             << setw(18) << "Plan" << setw(14) << "Date" << "Amount\n";
        cout << "=================================================================\n";

        for (const auto& pay : payments) {
            pay.display();
            totalRevenue += pay.getAmount();
        }

        cout << "\n==================== GYM EXECUTIVE SUMMARY ======================\n";
        cout << "Report Generated On : " << getCurrentDate() << "\n";
        cout << "Total Members       : " << members.size() << "\n";
        cout << "Active Members      : " << activeCount << "\n";
        cout << "Expired Memberships : " << expiredCount << "\n";
        cout << "Total Transactions  : " << payments.size() << "\n";
        cout << "Total Revenue       : $" << fixed << setprecision(2) << totalRevenue << "\n";
        cout << "=================================================================\n";
    }

    // ------------------------------------------------------------------------
    // MAIN MENU LOOP
    // ------------------------------------------------------------------------
    void run() {
        int choice;
        while (true) {
            cout << "\n=========================================\n";
            cout << "     GYM MEMBERSHIP MANAGEMENT SYSTEM    \n";
            cout << "=========================================\n";
            cout << " [Module 1: Members]\n";
            cout << "  1. Register New Member\n";
            cout << "  2. View All Members\n";
            cout << "  3. Update Member Contact\n";
            cout << " [Module 2: Membership Plans]\n";
            cout << "  4. View Membership Plans\n";
            cout << "  5. Add New Membership Plan\n";
            cout << " [Module 3: Validity & Renewals]\n";
            cout << "  6. Check Membership Validity\n";
            cout << "  7. Renew Membership\n";
            cout << " [Module 4: Payments & Reports]\n";
            cout << "  8. View Payment History & Summary Report\n";
            cout << "  0. Exit\n";
            cout << "-----------------------------------------\n";
            cout << "Enter your choice: ";

            if (!(cin >> choice)) {
                cout << "[!] Please enter a valid number.\n";
                clearInputBuffer();
                continue;
            }

            switch (choice) {
                case 1: registerMember(); break;
                case 2: viewAllMembers(); break;
                case 3: updateMemberPhone(); break;
                case 4: viewAllPlans(); break;
                case 5: addPlan(); break;
                case 6: checkMemberValidity(); break;
                case 7: renewMemberPlan(); break;
                case 8: generateFinancialAndMemberReport(); break;
                case 0:
                    cout << "Exiting system. Goodbye!\n";
                    return;
                default:
                    cout << "[!] Invalid option. Try again.\n";
            }
        }
    }
};

// ============================================================================
// ENTRY POINT
// ============================================================================
int main() {
    GymSystem gym;
    gym.run();
    return 0;
}