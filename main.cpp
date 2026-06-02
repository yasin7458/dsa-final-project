#include <iostream>
#include <vector>
#include <queue>
#include <stack>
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
stack<Ticket> cancelledTickets;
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
    cout << "Source: ";
    cin >> t.source;
    cout << "Destination: ";
    cin >> t.destination;
    cout << "Departure Time: ";
    cin >> t.departureTime;
    cout << "Arrival Time: ";
    cin >> t.arrivalTime;
    cout << "Total Seats: ";
    cin >> t.totalSeats;
    t.availableSeats = t.totalSeats;
    cout << "Fare: ";
    cin >> t.fare;

    trains.push_back(t);
    cout << endl;
    cout << "Train Added Successfully" << endl;
}

void displayTrains()
{
    if (trains.empty())
    {
        cout << endl;
        cout << "Trains List Is Empty" << endl;
        return;
    }

    for (int i = 0; i < trains.size(); i++)
    {
        cout << endl;
        cout << "Train No: " << trains[i].trainNumber << endl;
        cout << "Train Name: " << trains[i].trainName << endl;
        cout << "Source: " << trains[i].source << endl;
        cout << "Destination: " << trains[i].destination << endl;
        cout << "Departure: " << trains[i].departureTime << endl;
        cout << "Arrival: " << trains[i].arrivalTime << endl;
        cout << "Total Seats: " << trains[i].totalSeats << endl;
        cout << "Available Seats: " << trains[i].availableSeats << endl;
        cout << "Fare: " << trains[i].fare << endl;
    }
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

void cancelTicket()
{
    string pnr;
    cout << endl;
    cout << "Enter PNR: ";
    cin >> pnr;

    for (int i = 0; i < bookings.size(); i++)
    {
        if (bookings[i].pnr == pnr)
        {
            cancelledTickets.push(bookings[i]);
            bookings.erase(bookings.begin() + i);
            cout << endl;
            cout << "Ticket Cancelled" << endl;
            return;
        }
    }
    cout << endl;
    cout << "PNR Not Found" << endl;
}

void undoCancellation()
{
    if (cancelledTickets.empty())
    {
        cout << endl;
        cout << "No Cancellation Found" << endl;
        return;
    }

    bookings.push_back(cancelledTickets.top());
    cout << endl;
    cout << "Undo Successful For " << cancelledTickets.top().pnr << endl;
    cancelledTickets.pop();
}

void cancellationHistory()
{
    if (cancelledTickets.empty())
    {
        cout << endl;
        cout << "Cancellation History Is Empty" << endl;
        return;
    }

    stack<Ticket> temp = cancelledTickets;

    while (!temp.empty())
    {
        cout << endl;
        cout << "PNR: " << temp.top().pnr
             << " Passenger: " << temp.top().passenger.name << endl;
        temp.pop();
    }
}

void displayPassengers()
{
    if (head == NULL)
    {
        cout << endl;
        cout << "Passengers List Is Empty" << endl;
        return;
    }

    Node *temp = head;

    while (temp)
    {
        cout << endl;
        cout << "Name: " << temp->data.name << endl;
        cout << "Age: " << temp->data.age << endl;
        cout << "Gender: " << temp->data.gender << endl;
        cout << "Phone: " << temp->data.phone << endl;
        temp = temp->next;
    }
}

int main()
{
    int mainChoice = 0;

    while (mainChoice != 5)
    {
        cout << endl;
        cout << "======== Railway Booking System ========" << endl;
        cout << "1. Train Management" << endl;
        cout << "2. Ticket Booking" << endl;
        cout << "3. Cancellation" << endl;
        cout << "4. Search & Reports" << endl;
        cout << "5. Exit" << endl;
        cout << endl;
        cout << "Enter Your Choice : ";
        cin >> mainChoice;

        // TRAIN MANAGEMENT

        if (mainChoice == 1)
        {
            int trainChoice = 0;

            while (trainChoice != 3)
            {
                cout << endl;
                cout << "======== TRAIN MANAGEMENT ========" << endl;
                cout << "1. Add Train" << endl;
                cout << "2. Display Trains" << endl;
                cout << "3. Back" << endl;
                cout << endl;
                cout << "Enter Your Choice : ";
                cin >> trainChoice;

                if (trainChoice == 1)
                {
                    addTrain();
                }
                else if (trainChoice == 2)
                {
                    displayTrains();
                }
                else if (trainChoice == 3)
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

        // TICKET BOOKING

        else if (mainChoice == 2)
        {
            int bookingChoice = 0;

            while (bookingChoice != 4)
            {
                cout << endl;
                cout << "======== TICKET BOOKING ========" << endl;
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

        // CANCELLATION

        else if (mainChoice == 3)
        {
            int cancelChoice = 0;

            while (cancelChoice != 4)
            {
                cout << endl;
                cout << "======== CANCELLATION ========" << endl;
                cout << "1. Cancel Ticket" << endl;
                cout << "2. Undo Cancellation" << endl;
                cout << "3. Cancellation History" << endl;
                cout << "4. Back" << endl;
                cout << endl;
                cout << "Enter Your Choice : ";
                cin >> cancelChoice;

                if (cancelChoice == 1)
                {
                    cancelTicket();
                }
                else if (cancelChoice == 2)
                {
                    undoCancellation();
                }
                else if (cancelChoice == 3)
                {
                    cancellationHistory();
                }
                else if (cancelChoice == 4)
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

        // SEARCH & REPORTS

        else if (mainChoice == 4)
        {
            int reportChoice = 0;

            while (reportChoice != 4)
            {
                cout << endl;
                cout << "======== SEARCH & REPORTS ========" << endl;
                cout << "1. Display Passengers" << endl;
                cout << "2. Display Bookings" << endl;
                cout << "3. Display Trains" << endl;
                cout << "4. Back" << endl;
                cout << endl;
                cout << "Enter Your Choice : ";
                cin >> reportChoice;

                if (reportChoice == 1)
                {
                    displayPassengers();
                }
                else if (reportChoice == 2)
                {
                    displayBookings();
                }
                else if (reportChoice == 3)
                {
                    displayTrains();
                }
                else if (reportChoice == 4)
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

        else if (mainChoice == 5)
        {
            cout << endl;
            cout << "Thank You For Using Railway Booking System" << endl;
        }

        else
        {
            cout << endl;
            cout << "Invalid Choice" << endl;
        }
    }
}