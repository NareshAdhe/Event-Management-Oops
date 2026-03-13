#include <bits/stdc++.h>
using namespace std;

class User
{
private:
    string name;
    string address;
    string phone;
    string date;
    float payment_advance;
    int booking_id;

public:
    User()
    {
        payment_advance = 0;
        booking_id = 0;
    }

    void input()
    {
        cout << "\nEnter Booking ID: ";
        cin >> booking_id;
        cout << "Enter User Name: ";
        cin >> name;
        cout << "Enter City: ";
        cin >> address;
        cout << "Enter Phone: ";
        cin >> phone;
        cout << "Enter Date: ";
        cin >> date;
        cout << "Enter Advance Payment: ";
        cin >> payment_advance;
    }

    void display() const
    {
        cout << "\nUser Name: " << name;
        cout << "\nCity: " << address;
        cout << "\nPhone: " << phone;
        cout << "\nDate: " << date;
        cout << "\nAdvance Paid: " << payment_advance;
    }

    string getName() const
    {
        return name;
    }

    float getAdvance() const
    {
        return payment_advance;
    }
};

class Event
{
private:
    int eventNumber;
    int guests;
    int time;
    string venue;
    bool booked;
    User user;

public:
    Event()
    {
        booked = false;
        guests = 0;
        time = 0;
        eventNumber = 0;
    }

    void createEvent(int num)
    {
        eventNumber = num;
        cout << "Total Guests: ";
        cin >> guests;
        cout << "Total Time (minutes): ";
        cin >> time;
        cout << "Venue Name: ";
        cin >> venue;
        booked = false;
    }

    void display() const
    {
        cout << "\nEvent Number: " << eventNumber;
        cout << "\nGuests: " << guests;
        cout << "\nTime: " << time;
        cout << "\nVenue: " << venue;
        if (booked)
        {
            cout << "\nStatus: Booked\n";
            user.display();
        }
        else
        {
            cout << "\nStatus: Available\n";
        }
    }

    int getEventNumber() const
    {
        return eventNumber;
    }

    bool isBooked() const
    {
        return booked;
    }

    void book()
    {
        if (booked)
        {
            cout << "\nEvent already booked\n";
            return;
        }
        user.input();
        booked = true;
        cout << "\nEvent booked successfully\n";
    }

    bool searchUser(const string &uname) const
    {
        if (booked && user.getName() == uname)
        {
            display();
            return true;
        }
        return false;
    }

    int getGuests() const
    {
        return guests;
    }

    int getTime() const
    {
        return time;
    }

    User getUser() const
    {
        return user;
    }

    void checkout()
    {
        booked = false;
    }
};

class Account
{
private:
    int acc_no;

public:
    Account()
    {
        cout << "\nEnter Account Number: ";
        cin >> acc_no;
    }

    void deposit(int num)
    {
        if (num == acc_no)
        {
            double amount;
            string date;
            cout << "Enter Amount: ";
            cin >> amount;
            cout << "Enter Transaction Date: ";
            cin >> date;
            cout << "\nPayment Successful\n";
        }
        else
        {
            cout << "\nIncorrect Account Number\n";
        }
    }
};

class EventManager
{
private:
    vector<Event> events;

public:
    void addEvent()
    {
        int num;
        cout << "\nEnter Event Number: ";
        cin >> num;

        for (auto &e : events)
        {
            if (e.getEventNumber() == num)
            {
                cout << "\nEvent number already exists\n";
                return;
            }
        }

        Event e;
        e.createEvent(num);
        events.push_back(e);
        cout << "\nEvent added successfully\n";
    }

    void showEvents()
    {
        if (events.empty())
        {
            cout << "\nNo events available\n";
            return;
        }

        for (const auto &e : events)
        {
            e.display();
            cout << endl;
        }
    }

    void bookEvent()
    {
        int num;
        cout << "\nEnter Event Number: ";
        cin >> num;

        for (auto &e : events)
        {
            if (e.getEventNumber() == num)
            {
                e.book();
                return;
            }
        }

        cout << "\nEvent not found\n";
    }

    void searchUser()
    {
        string name;
        cout << "\nEnter User Name: ";
        cin >> name;

        bool found = false;

        for (const auto &e : events)
        {
            if (e.searchUser(name))
            {
                found = true;
            }
        }

        if (!found)
        {
            cout << "\nUser not found\n";
        }
    }

    void checkout()
    {
        int num;
        cout << "\nEnter Event Number: ";
        cin >> num;

        for (auto &e : events)
        {
            if (e.getEventNumber() == num && e.isBooked())
            {
                int TotalGuests, TotalTime;
                cout << "Enter Number Of Guests: ";
                cin >> TotalGuests;
                cout << "Enter Total Time (minutes): ";
                cin >> TotalTime;

                double PerHourCost = 30.0;
                double PerMinCost = 0.5;
                double CostOfMeal = 100.0;
                double CarParking = 1000.0;
                double Lighting = 1500.0;

                double staff = ceil((double)TotalGuests / 10);
                double CostM = (TotalTime % 60) * PerMinCost;
                double CostH = (TotalTime / 60) * PerHourCost;
                double staffCost = CostM + CostH;

                double foodCost = TotalGuests * CostOfMeal;
                double totalCost = foodCost + (staffCost * staff) + Lighting + CarParking;

                cout << "\nTotal Staff: " << staff;
                cout << "\nFood Cost: " << foodCost;
                cout << "\nTotal Cost: " << totalCost;

                Account acc;
                int num2;
                cout << "\nRe-enter Account Number: ";
                cin >> num2;
                acc.deposit(num2);

                e.checkout();
                return;
            }
        }

        cout << "\nEvent not found or not booked\n";
    }
};

int main()
{
    EventManager manager;
    int opt;

    do
    {
        cout << "\n\nEVENT MANAGEMENT SYSTEM\n";
        cout << "\n1. Add Event";
        cout << "\n2. Show Events";
        cout << "\n3. Book Event";
        cout << "\n4. Search User";
        cout << "\n5. Checkout";
        cout << "\n6. Exit";
        cout << "\nEnter Option: ";
        cin >> opt;

        switch (opt)
        {
        case 1:
            manager.addEvent();
            break;
        case 2:
            manager.showEvents();
            break;
        case 3:
            manager.bookEvent();
            break;
        case 4:
            manager.searchUser();
            break;
        case 5:
            manager.checkout();
            break;
        case 6:
            cout << "\nThank You\n";
            break;
        default:
            cout << "\nInvalid Option\n";
        }

    } while (opt != 6);
}