#include <iostream>
#include <vector>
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

vector<Train> trains;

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

void trainManagementMenu()
{
    int trainChoice = 0;

    while (trainChoice != 3)
    {
        cout << endl;
        cout << "====================================" << endl;
        cout << "        TRAIN MANAGEMENT" << endl;
        cout << "====================================" << endl;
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

int main()
{
    trainManagementMenu();
    return 0;
}
