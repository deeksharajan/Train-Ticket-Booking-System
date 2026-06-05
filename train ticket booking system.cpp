#include <iostream>
#include <string>
using namespace std;

class TrainSystem {
private:
    int totalSeats;
    int bookedSeats;

    struct Passenger {
        string name;
        int age;
        char gender;
        int seatNo;
    };

    Passenger passengers[100];
    int count;

public:
    TrainSystem(int seats = 10) {
        totalSeats = seats;
        bookedSeats = 0;
        count = 0;
    }

    void showAvailableSeats() {
        cout << "\nAvailable Seats: " << (totalSeats - bookedSeats) << endl;
    }

    void bookTicket() {
        if (bookedSeats >= totalSeats) {
            cout << "No seats available!\n";
            return;
        }

        Passenger p;

        cout << "\nEnter Passenger Name: ";
        cin >> p.name;

        cout << "Enter Age: ";
        cin >> p.age;

        cout << "Enter Gender (M/F): ";
        cin >> p.gender;

        cout << "Enter Seat Number (1-" << totalSeats << "): ";
        cin >> p.seatNo;

        if (p.seatNo < 1 || p.seatNo > totalSeats) {
            cout << "Invalid seat number!\n";
            return;
        }

        // Check duplicate seat
        for (int i = 0; i < count; i++) {
            if (passengers[i].seatNo == p.seatNo) {
                cout << "Seat already booked!\n";
                return;
            }
        }

        passengers[count++] = p;
        bookedSeats++;

        cout << "Ticket booked successfully!\n";
    }

    void cancelTicket() {
        int seatNo;
        cout << "\nEnter seat number to cancel: ";
        cin >> seatNo;

        int index = -1;

        for (int i = 0; i < count; i++) {
            if (passengers[i].seatNo == seatNo) {
                index = i;
                break;
            }
        }

        if (index == -1) {
            cout << "Booking not found!\n";
            return;
        }

        for (int i = index; i < count - 1; i++) {
            passengers[i] = passengers[i + 1];
        }

        count--;
        bookedSeats--;

        cout << "Ticket cancelled successfully!\n";
    }

    void showBookings() {
        cout << "\n===== Passenger Details =====\n";

        if (count == 0) {
            cout << "No bookings yet.\n";
            return;
        }

        for (int i = 0; i < count; i++) {
            cout << "\nPassenger " << i + 1 << endl;
            cout << "Name  : " << passengers[i].name << endl;
            cout << "Age   : " << passengers[i].age << endl;
            cout << "Gender: " << passengers[i].gender << endl;
            cout << "Seat  : " << passengers[i].seatNo << endl;
        }
    }
};

int main() {
    TrainSystem train(10);
    int choice;

    do {
        cout << "\n===== Train Ticket Booking System =====\n";
        cout << "1. Book Ticket\n";
        cout << "2. Cancel Ticket\n";
        cout << "3. View Available Seats\n";
        cout << "4. View Passenger Details\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                train.bookTicket();
                break;
            case 2:
                train.cancelTicket();
                break;
            case 3:
                train.showAvailableSeats();
                break;
            case 4:
                train.showBookings();
                break;
            case 5:
                cout << "Thank you for using Train System.\n";
                break;
            default:
                cout << "Invalid choice!\n";
        }

    } while (choice != 5);

    return 0;
}
