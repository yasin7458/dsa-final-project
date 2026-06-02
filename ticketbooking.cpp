#include <iostream>
#include <vector>
#include <queue>
using namespace std;

class Train
{
public:
    int trainNumber;
    string trainName, source, destination, departureTime, arrivalTime;
    float fare;
    int totalSeats;
    int availableSeats;
};

class Passenger
{
public:
    string name, gender, birthPreference, phone;
    int age;
};

class Ticket
{
public:
    string pnr;
    int trainNumber;
    Passenger passenger;
    string status;
};

class Node
{
public:
    Passenger data;
    Node *next;
    Node(Passenger p)
    {
        data = p;
        next = NULL;
    }
};

vector<Train> trains;
vector<Ticket> bookings;
queue<Passenger> waitlist;
Node *head = NULL;
int pnrCounter = 1001;

void addPassengerRecord(Passenger p)
{
    Node *n = new Node(p);
    if (head == NULL)
    {
        head = n;
        return;
    }
    Node *t = head;
    while (t->next)
    {
        t = t->next;
    }
    t->next = n;
}

string generatePNR()
{
    return "PNR" + to_string(pnrCounter++);
}

void addTrain()
{
    Train t;
    cout << endl;
    cout << "Train Number: ";
    cin >> t.trainNumber;
    cout << "Train Name: ";
    cin >> t.trainName;
    cout << "Total Seats: ";
    cin >> t.totalSeats;
    t.availableSeats = t.totalSeats;
    cout << "Fare: ";
    cin >> t.fare;
    trains.push_back(t);
    cout << endl;
    cout << "Train Added Successfully" << endl;
}

void bookTicket()
{
    int trainNo;
    cout << endl;
    cout << "Train Number: ";
    cin >> trainNo;

    Train *selectedTrain = NULL;

    for (int i = 0; i < trains.size(); i++)
    {
        if (trains[i].trainNumber == trainNo)
        {
            selectedTrain = &trains[i];
            break;
        }
    }

    if (selectedTrain == NULL)
    {
        cout << endl;
        cout << "Train Not Found" << endl;
        return;
    }

    Ticket t;
    t.pnr = generatePNR();
    t.trainNumber = trainNo;

    cout << "Passenger Name: ";
    cin >> t.passenger.name;

    cout << "Age: ";
    cin >> t.passenger.age;

    cout << "Gender: ";
    cin >> t.passenger.gender;

    cout << "Birth Preference: ";
    cin >> t.passenger.birthPreference;

    cout << "Phone Number: ";
    cin >> t.passenger.phone;

    addPassengerRecord(t.passenger);

    if (selectedTrain->availableSeats > 0)
    {
        selectedTrain->availableSeats--;
        t.status = "CONFIRMED";
        cout << endl;
        cout << "Ticket Confirmed" << endl;
    }
    else
    {
        t.status = "WAITLIST";
        waitlist.push(t.passenger);
        cout << endl;
        cout << "No Seats Available - Added To Waitlist" << endl;
    }

    bookings.push_back(t);

    cout << "PNR: " << t.pnr << endl;
    cout << "Status: " << t.status << endl;
}

void displayBookings()
{
    if (bookings.empty())
    {
        cout << endl;
        cout << "Bookings List Is Empty" << endl;
        return;
    }

    for (int i = 0; i < bookings.size(); i++)
    {
        cout << endl;
        cout << "PNR: " << bookings[i].pnr << endl;
        cout << "Train Number: " << bookings[i].trainNumber << endl;
        cout << "Status: " << bookings[i].status << endl;
        cout << "Passenger: " << bookings[i].passenger.name << endl;
        cout << "Age: " << bookings[i].passenger.age << endl;
        cout << "Gender: " << bookings[i].passenger.gender << endl;
        cout << "Birth Preference: " << bookings[i].passenger.birthPreference << endl;
        cout << "Phone: " << bookings[i].passenger.phone << endl;
    }
}

void displayWaitlist()
{
    if (waitlist.empty())
    {
        cout << endl;
        cout << "Waitlist Is Empty" << endl;
        return;
    }

    queue<Passenger> temp = waitlist;

    cout << endl;
    cout << "===== WAITLIST =====" << endl;

    int pos = 1;
    while (!temp.empty())
    {
        Passenger p = temp.front();
        cout << endl;
        cout << "Position: " << pos << endl;
        cout << "Name: " << p.name << endl;
        cout << "Phone: " << p.phone << endl;
        temp.pop();
        pos++;
    }
}

void ticketBookingMenu()
{
    int bookingChoice = 0;

    while (bookingChoice != 4)
    {
        cout << endl;
        cout << "====================================" << endl;
        cout << "         TICKET BOOKING" << endl;
        cout << "====================================" << endl;
        cout << "1. Book Ticket" << endl;
        cout << "2. Display Bookings" << endl;
        cout << "3. Display Waitlist" << endl;
        cout << "4. Back" << endl;
        cout << endl;
        cout << "Enter Your Choice : ";
        cin >> bookingChoice;

        if (bookingChoice == 1)
        {
            bookTicket();
        }
        else if (bookingChoice == 2)
        {
            displayBookings();
        }
        else if (bookingChoice == 3)
        {
            displayWaitlist();
        }
        else if (bookingChoice == 4)
        {
            cout << endl;
            cout << "Back To Main Menu" << endl;
        }
        else
        {
            cout << endl;
            cout << "Invalid Choice" << endl;
        }
    }
}

int main()
{
    cout << endl;
    cout << "Add A Train First To Book Ticket" << endl;
    addTrain();
    ticketBookingMenu();
    return 0;
}
