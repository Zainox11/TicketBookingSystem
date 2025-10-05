#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <algorithm>
#include <utility> // For std::pair and std::make_pair

using namespace std;

// --- Base Class: Event ---
/**
 * @class Event
 * @brief Abstract base class for all types of events (Movies, Concerts, etc.).
 * Handles common event properties and provides a virtual interface for derived classes.
 */
class Event {
public:
    // Event Data Members
    int id;
    string name;
    string date;
    int availableTickets;
    int totalTickets;

    // Default Constructor
    Event() : id(0), name(""), date(""), availableTickets(0), totalTickets(0) {}

    // Parameterized Constructor
    Event(int id, string name, string date, int tickets) 
        : id(id), name(name), date(date), availableTickets(tickets), totalTickets(tickets) {}

    // Virtual Destructor: Essential for proper cleanup of derived classes stored via base class pointers.
    virtual ~Event() = default;

    // Virtual Display Function: Overridden by derived classes for specific output
    virtual void display() {
        cout << "\n_______________________________";
        cout << "\nEvent ID: " << id;
        cout << "\nEvent Name: " << name;
        cout << "\nDate: " << date;
        cout << "\nAvailable Tickets: " << availableTickets;
        cout << "\nTotal Tickets: " << totalTickets << endl;
        cout << "_______________________________";
    }

    // Overloaded equality operator to find an event by ID
    bool operator==(const Event &e) const {
        return id == e.id;
    }

    // Pure Virtual Function: Forces derived classes to implement a method to return their type
    virtual string getType() const = 0;
};

// --- Derived Class: Movie ---
/**
 * @class Movie
 * @brief Represents a movie event.
 */
class Movie : public Event {
public:
    Movie() : Event() {}
    Movie(int id, string name, string date, int tickets) : Event(id, name, date, tickets) {}

    void display() override {
        cout << "\n_______________________________";
        cout << "\nMovie ID: " << id;
        cout << "\nMovie Name: " << name;
        cout << "\nDate: " << date;
        cout << "\nAvailable Tickets: " << availableTickets;
        cout << "\nTotal Tickets: " << totalTickets << endl;
        cout << "_______________________________";
    }

    string getType() const override {
        return "Movie";
    }
};

// --- Derived Class: Concert ---
/**
 * @class Concert
 * @brief Represents a concert event.
 */
class Concert : public Event {
public:
    Concert() : Event() {}
    Concert(int id, string name, string date, int tickets) : Event(id, name, date, tickets) {}

    void display() override {
        cout << "\n_______________________________";
        cout << "\nConcert ID: " << id;
        cout << "\nConcert Name: " << name;
        cout << "\nDate: " << date;
        cout << "\nAvailable Tickets: " << availableTickets;
        cout << "\nTotal Tickets: " << totalTickets << endl;
        cout << "_______________________________";
    }

    string getType() const override {
        return "Concert";
    }
};

// --- Core System Class: TicketBookingSystem ---
/**
 * @class TicketBookingSystem
 * @brief Manages the collection of events, handles file I/O for persistence,
 * and executes core operations like adding, updating, booking, and canceling.
 */
class TicketBookingSystem {
private:
    vector<Event *> events; // Stores pointers to the base class Event
    const string eventFile = "events.txt";
    const string ticketFile = "tickets.txt";

    /**
     * @brief Loads event data from the persistence file (events.txt).
     * Clears existing events and reconstructs Event objects based on their stored type.
     */
    void loadEvents() {
        ifstream file(eventFile);
        // Clear existing events and free memory before loading new data
        for (auto event : events) {
            delete event;
        }
        events.clear();

        if (file.is_open()) {
            string type;
            // The file format is: [Type] [ID] [Name];[Date];[Available] [Total]
            while (file >> type) {
                int id, availableTickets, totalTickets;
                string name, date;
                
                file >> id >> ws; // Read ID, then consume whitespace (including newline)
                
                // Read Name until the ';' delimiter
                getline(file, name, ';'); 
                
                // Read Date until the ';' delimiter
                getline(file, date, ';'); 
                
                // Read the two integer ticket counts
                file >> availableTickets >> totalTickets;

                // Dynamically create the correct derived object
                if (type == "Movie") {
                    // Note: availableTickets is passed as the initial tickets value, but
                    // the totalTickets needs to be manually set because the Movie/Concert constructor 
                    // resets both to the same value.
                    events.push_back(new Movie(id, name, date, availableTickets)); 
                } else if (type == "Concert") {
                    events.push_back(new Concert(id, name, date, availableTickets));
                }
                
                // Correctly set the total tickets value read from the file
                if (!events.empty()) {
                    events.back()->totalTickets = totalTickets;
                }
            }
            file.close();
        }
    }

    /**
     * @brief Saves the current list of events to the persistence file (events.txt).
     */
    void saveEvents() {
        ofstream file(eventFile);
        if (file.is_open()) {
            for (const auto &event : events) {
                // Write the event details using ';' as delimiters for strings to handle names with spaces
                file << event->getType() << " " 
                     << event->id << " " 
                     << event->name << ";" 
                     << event->date << ";" 
                     << event->availableTickets << " " 
                     << event->totalTickets << "\n";
            }
            file.close();
        }
    }

    /**
     * @brief Saves the current ticket bookings (event ID and quantity) to tickets.txt.
     * @param tickets A vector of pairs (Event ID, Ticket Count)
     */
    void saveTicketsToFile(const vector<pair<int, int>> &tickets) {
        ofstream file(ticketFile);
        if (file.is_open()) {
            for (const auto &ticket : tickets) {
                file << ticket.first << " " << ticket.second << "\n";
            }
            file.close();
        }
    }

    /**
     * @brief Loads all ticket bookings from tickets.txt.
     * @return A vector of pairs (Event ID, Ticket Count)
     */
    vector<pair<int, int>> loadTicketsFromFile() {
        vector<pair<int, int>> tickets;
        ifstream file(ticketFile);
        if (file.is_open()) {
            int eventId, ticketCount;
            while (file >> eventId >> ticketCount) {
                tickets.push_back(make_pair(eventId, ticketCount));
            }
            file.close();
        }
        return tickets;
    }

public:
    // Constructor: Load data when the system is initialized
    TicketBookingSystem() {
        loadEvents();
    }

    // Destructor: Clean up dynamically allocated Event objects
    ~TicketBookingSystem() {
        for (auto event : events) {
            delete event;
        }
    }

    /**
     * @brief Prompts the user for event details and adds a new event.
     */
    void addEvent() {
        int id, tickets;
        string name, date, type;

        cout << "\n___________________________________";
        cout << "\nEnter Event Type (Movie/Concert): ";
        cin >> type;
        cout << "Enter Event ID: ";
        // Basic error check for ID type, assumes user enters an integer
        if (!(cin >> id)) {
            cout << "\nInvalid input for ID. Returning.";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        cout << "Enter Event Name: ";
        cin >> ws; // Consume any leading whitespace before getline
        getline(cin, name);
        cout << "Enter Event Date (YYYY-MM-DD): ";
        cin >> date;
        cout << "Enter Number of Tickets: ";
        if (!(cin >> tickets)) {
            cout << "\nInvalid input for tickets. Returning.";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return;
        }

        // Check if event ID already exists
        if (std::any_of(events.begin(), events.end(), [id](Event* e){ return e->id == id; })) {
            cout << "\n_______________________________";
            cout << "\nAn event with this ID already exists.";
            cout << "\n_______________________________";
            return;
        }

        if (type == "Movie") {
            events.push_back(new Movie(id, name, date, tickets));
        } else if (type == "Concert") {
            events.push_back(new Concert(id, name, date, tickets));
        } else {
            cout << "\n_______________________________";
            cout << "\nInvalid event type. Event not added.";
            cout << "\n_______________________________";
            return;
        }

        saveEvents();
        cout << "\n_______________________________";
        cout << "\nEvent Added Successfully!";
        cout << "\n_______________________________";
    }

    /**
     * @brief Displays details for all available events.
     */
    void viewEvents() {
        loadEvents(); // Ensure events are up-to-date from file
        if (events.empty()) {
            cout << "\n_______________________________";
            cout << "\nNo events available." << endl;
            cout << "_______________________________" << endl;
        } else {
            cout << "\n--- Available Events ---" << endl;
            for (auto &event : events) {
                event->display();
            }
            cout << "\n-----------------------" << endl;
        }
    }

    /**
     * @brief Updates the details of an existing event identified by ID.
     */
    void updateEvent() {
        int id;
        cout << "\n_______________________________";
        cout << "\nEnter Event ID to update: ";
        cin >> id;

        for (auto &event : events) {
            if (event->id == id) {
                int newTickets;
                cout << "\n_______________________________\n";
                cout << "Enter new Event Name: ";
                cin >> ws;
                getline(cin, event->name);
                cout << "Enter new Event Date (YYYY-MM-DD): ";
                cin >> event->date;
                cout << "Enter new Total Number of Tickets: ";
                if (!(cin >> newTickets)) {
                    cout << "\nInvalid input for tickets. Update cancelled.";
                    cin.clear();
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    return;
                }
                
                // Calculate the difference in tickets and update available/total
                int ticketsSold = event->totalTickets - event->availableTickets;
                
                if (newTickets >= ticketsSold) {
                    event->totalTickets = newTickets;
                    event->availableTickets = newTickets - ticketsSold;

                    saveEvents();
                    cout << "\n_______________________________";
                    cout << "\nEvent Updated Successfully! Available tickets adjusted based on sold tickets.";
                    cout << "\n_______________________________";
                } else {
                    cout << "\n_______________________________";
                    cout << "\nError: New total tickets (" << newTickets << ") cannot be less than tickets already sold (" << ticketsSold << ").";
                    cout << "\n_______________________________";
                }
                return;
            }
        }
        cout << "\n_______________________________";
        cout << "\nEvent not found.";
        cout << "\n_______________________________";
    }

    /**
     * @brief Deletes an event identified by ID and frees its memory.
     */
    void deleteEvent() {
        int id;
        cout << "\n_______________________________";
        cout << "\nEnter Event ID to delete: ";
        cin >> id;

        for (auto it = events.begin(); it != events.end(); ++it) {
            if ((*it)->id == id) {
                delete *it; // Free the allocated memory
                events.erase(it); // Remove the pointer from the vector
                saveEvents();
                cout << "\n_______________________________";
                cout << "\nEvent Deleted Successfully!";
                cout << "\n_______________________________";
                
                // NOTE: This implementation does not clear existing bookings for the deleted event in tickets.txt
                return;
            }
        }
        cout << "\n_______________________________";
        cout << "\nEvent not found.";
        cout << "\n_______________________________";
    }

    /**
     * @brief Books a specified number of tickets for an event.
     */
    void bookTicket() {
        int id, ticketsToBook;
        cout << "\n____________________________________";
        cout << "\nEnter Event ID to book tickets for: ";
        cin >> id;
        cout << "Enter Number of Tickets to book: ";
        cin >> ticketsToBook;
        cout << "____________________________________";

        for (auto &event : events) {
            if (event->id == id) {
                if (ticketsToBook <= 0) {
                    cout << "\nInvalid number of tickets requested.";
                    return;
                }

                if (event->availableTickets >= ticketsToBook) {
                    event->availableTickets -= ticketsToBook;
                    saveEvents();

                    // Update the tickets.txt file by loading all, modifying, and saving all back
                    auto allTickets = loadTicketsFromFile();
                    bool found = false;
                    for (auto &ticket : allTickets) {
                        if (ticket.first == id) {
                            ticket.second += ticketsToBook;
                            found = true;
                            break;
                        }
                    }
                    if (!found) {
                        allTickets.push_back(make_pair(id, ticketsToBook));
                    }
                    saveTicketsToFile(allTickets);

                    cout << "\n-------------------------------";
                    cout << "\n Tickets Booked Successfully! (" << ticketsToBook << " for Event ID " << id << ")";
                    cout << "\n-------------------------------";
                } else {
                    cout << "\n_______________________________";
                    cout << "\n Not enough tickets available. Only " << event->availableTickets << " remaining.";
                    cout << "\n_______________________________";
                }
                return;
            }
        }
        cout << "\n___________________";
        cout << "\nEvent not found." << endl;
    }

    /**
     * @brief Views a summary of all existing ticket bookings.
     */
    void viewTickets() {
        auto tickets = loadTicketsFromFile();
        if (tickets.empty()) {
            cout << "\n_______________________________";
            cout << "\nNo booked tickets found.";
            cout << "\n_______________________________";
            return;
        }

        cout << "\n--- Booked Tickets Summary ---\n";
        for (const auto &ticket : tickets) {
            cout << "\nEvent ID: " << ticket.first << ", Tickets Booked: " << ticket.second;
        }
        cout << "\n\n------------------------------";
    }

    /**
     * @brief Cancels a specified number of tickets for an event.
     */
    void cancelTicket() {
        int id, ticketsToCancel;
        cout << "\n_______________________________________";
        cout << "\nEnter Event ID to cancel tickets for: ";
        cin >> id;
        cout << "Enter Number of Tickets to cancel: ";
        cin >> ticketsToCancel;
        cout << "_______________________________________";

        if (ticketsToCancel <= 0) {
            cout << "\nInvalid number of tickets to cancel.";
            return;
        }

        for (auto &event : events) {
            if (event->id == id) {
                auto allTickets = loadTicketsFromFile();
                auto it = find_if(allTickets.begin(), allTickets.end(), 
                                [id](const pair<int, int> &ticket) { 
                                    return ticket.first == id; 
                                });

                if (it != allTickets.end()) {
                    if (it->second >= ticketsToCancel) {
                        // 1. Update event's available tickets
                        event->availableTickets += ticketsToCancel;
                        saveEvents();

                        // 2. Update booked tickets file
                        it->second -= ticketsToCancel;
                        if (it->second == 0) {
                            allTickets.erase(it); // Remove entry if all are cancelled
                        }
                        saveTicketsToFile(allTickets);

                        cout << "\n_________________________________";
                        cout << "\nTickets Cancelled Successfully! (" << ticketsToCancel << " for Event ID " << id << ")";
                        cout << "\n________________________________";
                    } else {
                        cout << "\n________________________________";
                        cout << "\nCannot cancel " << ticketsToCancel << " tickets. Only " << it->second << " are booked.";
                        cout << "\n________________________________";
                    }
                } else {
                    cout << "\n__________________________________________________";
                    cout << "\nNo booked tickets found for the given event ID (" << id << ").";
                    cout << "\n__________________________________________________";
                }
                return;
            }
        }
        cout << "\n___________________";
        cout << "\nEvent not found.";
        cout << "\n___________________";
    }

    /**
     * @brief Views the total number of seats/tickets for all events.
     */
    void viewTotalSeats() {
        loadEvents();
        if (events.empty()) {
            cout << "\n______________________";
            cout << "\nNo events available.";
            cout << "\n______________________";
        } else {
            cout << "\n___________________________________________\n";
            cout << "--- Total Seats by Event ---" << endl;
            for (auto &event : events) {
                cout << "Event Name: " << event->name << ", Total Seats: " << event->totalTickets << endl;
            }
            cout << "___________________________________________\n";
        }
    }

    /**
     * @brief Views the total number of booked seats/tickets for all events.
     */
    void viewBookedSeats() {
        auto tickets = loadTicketsFromFile();
        loadEvents();

        if (events.empty()) {
            cout << "\n____________________";
            cout << "\nNo events available.";
            cout << "\n____________________";
        } else {
            cout << "\n_____________________________________________\n";
            cout << "--- Booked Seats by Event ---" << endl;
            for (auto &event : events) {
                int bookedSeats = 0;
                for (const auto &ticket : tickets) {
                    if (ticket.first == event->id) {
                        bookedSeats += ticket.second;
                    }
                }
                cout << "Event Name: " << event->name << ", Booked Seats: " << bookedSeats << endl;
            }
            cout << "_____________________________________________\n";
        }
    }

    /**
     * @brief Views the remaining available seats/tickets for all events.
     */
    void viewRemainingSeats() {
        loadEvents();
        if (events.empty()) {
            cout << "\n______________________";
            cout << "\nNo events available.";
            cout << "\n______________________";
        } else {
            cout << "\n___________________________________________\n";
            cout << "--- Remaining Seats by Event ---" << endl;
            for (auto &event : events) {
                cout << "Event Name: " << event->name << ", Remaining Seats: " << event->availableTickets;
                cout << "\n___________________";
            }
            cout << "\n\n---------------------------" << endl;
        }
    }
};

// --- Admin Class ---
/**
 * @class Admin
 * @brief Handles administrative login and navigation through the admin menus.
 */
class Admin {
private:
    TicketBookingSystem system;
    string username;
    string password;

    /**
     * @brief Handles admin login authentication.
     * @return true if login is successful, false otherwise.
     */
    bool login() {
        string input;
        cout << "\n______________________";
        cout << "\nEnter Admin Username: ";
        cin >> input;
        if (input != username) {
            return false;
        }
        cout << "Enter Admin Password: ";
        cin >> input;
        return input == password;
    }

public:
    // Constructor
    Admin(string uname, string pass) : username(uname), password(pass) {}

    /**
     * @brief Displays the main administrative menu for managing events.
     */
    void adminMenu() {
        if (!login()) {
            cout << "\n_________________________________";
            cout << "\nIncorrect Username or Password!";
            cout << "\n_________________________________";
            return;
        }

        int choice;
        do {
            cout << "\n===============================";
            cout << "\n        Admin Menu";
            cout << "\n===============================";
            cout << "\n1. Add New Event";
            cout << "\n2. View All Events";
            cout << "\n3. Update Event Details";
            cout << "\n4. Delete Event";
            cout << "\n5. Go to Ticket Management Menu";
            cout << "\n6. Return to Main Menu";
            cout << "\n===============================";
            cout << "\nEnter choice: ";

            if (!(cin >> choice)) {
                cout << "\n___________________";
                cout << "\nInvalid input. Please enter a number.";
                cout << "\n___________________";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                choice = 0; // Force loop continuation
                continue;
            }

            switch (choice) {
                case 1:
                    system.addEvent();
                    break;
                case 2:
                    system.viewEvents();
                    break;
                case 3:
                    system.updateEvent();
                    break;
                case 4:
                    system.deleteEvent();
                    break;
                case 5:
                    ticketMenu();
                    break;
                case 6:
                    cout << "\nReturning to Main Menu...";
                    return;
                default:
                    cout << "\n___________________";
                    cout << "\nInvalid choice. Try again.";
                    cout << "\n___________________";
                    break;
            }
        } while (choice != 6);
    }

    /**
     * @brief Displays the menu for managing and viewing ticket bookings/seats.
     */
    void ticketMenu() {
        int choice;
        do {
            cout << "\n===================================";
            cout << "\n      Ticket Management Menu";
            cout << "\n===================================";
            cout << "\n1. Book Ticket";
            cout << "\n2. View Booked Tickets Summary";
            cout << "\n3. Cancel Ticket";
            cout << "\n4. View Total Seats (Capacity)";
            cout << "\n5. View Booked Seats Count";
            cout << "\n6. View Remaining Seats Count";
            cout << "\n7. Return to Admin Menu";
            cout << "\n===================================";
            cout << "\nEnter choice: ";

            if (!(cin >> choice)) {
                cout << "\n___________________";
                cout << "\nInvalid input. Please enter a number.";
                cout << "\n___________________";
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                choice = 0; // Force loop continuation
                continue;
            }

            switch (choice) {
                case 1:
                    system.bookTicket();
                    break;
                case 2:
                    system.viewTickets();
                    break;
                case 3:
                    system.cancelTicket();
                    break;
                case 4:
                    system.viewTotalSeats();
                    break;
                case 5:
                    system.viewBookedSeats();
                    break;
                case 6:
                    system.viewRemainingSeats();
                    break;
                case 7:
                    cout << "\nReturning to Admin Menu...";
                    return;
                default:
                    cout << "\n___________________";
                    cout << "\nInvalid choice. Try again.";
                    cout << "\n___________________";
                    break;
            }
        } while (choice != 7);
    }
};

// --- Main Function ---
int main() {
    // Define the default admin credentials
    Admin admin("zain", "iamzain"); 
    int choice;

    do {
        cout << "\n\n=======================================================";
        cout << "\n\t\t\t\tTicket Booking System";
        cout << "\n=======================================================";
        cout << "\n\n\t1. Admin Login";
        cout << "\n\t2. Exit";
        cout << "\n___________________";
        cout << "\n\nEnter choice : ";

        if (!(cin >> choice)) {
            cout << "\n___________________";
            cout << "\nInvalid input. Please enter a number.";
            cout << "\n___________________";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (choice) {
            case 1:
                admin.adminMenu();
                break;
            case 2:
                cout << "\n___________________";
                cout << "\nExiting application. Goodbye!" << endl;
                cout << "___________________" << endl;
                break;
            default:
                cout << "\n___________________";
                cout << "\nInvalid choice. Try again." << endl;
                cout << "___________________" << endl;
                break;
        }
    } while (choice != 2);

    return 0;
}
