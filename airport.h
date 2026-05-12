#ifndef AIRPORT_H
#define AIRPORT_H

#include <iostream> // input/output
#include <vector> // dynamic arrays
#include <queue> // FIFO structure
#include <fstream> // file handling
#include <stdexcept> // exceptions
#include <ctime> // time functions
#include <string> // string handling 
#include <iomanip> //formatting output
#include <map>     //key-value storage
#include <cstdlib>	//random numbers, utilities

using namespace std;

// UTILITY FUNCTION
string toLowerCase(string str);

// ENUM: FLIGHT PRIORITY
enum Priority { TAKEOFF   = 1, LANDING   = 2, EMERGENCY = 3 };

// ABSTRACT BASE CLASS: Aircraft
class Aircraft {
protected:
    string   flightID;
    string   airline;
    int      scheduledTime;
    Priority priority;

public:
    Aircraft(string id = "", string air = "", int time = 0, Priority p = TAKEOFF);	// constructor

    virtual void display() const = 0;	// makes class abstract
// getters
    string   getID()       const;	
    int      getTime()     const;
    Priority getPriority() const;

    virtual ~Aircraft();	// destructor
};

// DERIVED CLASS: Flight
class Flight : public Aircraft {
private:
    string source;
    string destination;
    string gate;
    bool   isHardcoded;

public:
    static int totalFlights;

    Flight(string id  = "", string air = "", string src = "", string des = "", // constructor
           int time   = 0,  Priority p = TAKEOFF,
           string g   = "Not Assigned", bool hard = false);

    string getGate() const;
    void   display() const override;

    friend void showStats(); //Friend function
};

// FRIEND FUNCTION: showStats
void showStats();

// COMPARATOR FOR PRIORITY QUEUE
class CompareFlight {		// Used in priority queue sorting.
public:
    bool operator()(Flight* a, Flight* b);
};

// TEMPLATE CLASS: RecordBook
template <class T>
class RecordBook {
private:
    vector<T> records;

public:
    void add(T obj)  { records.push_back(obj); }
    void showAll()   { for (auto x : records) x.display(); }
};

// SINGLETON: ControlTower
class ControlTower {
private:
    static ControlTower* instance;

    vector<Flight> allFlights;
    map<string, int> runwayMap;
    priority_queue<Flight*, vector<Flight*>, CompareFlight> scheduleQueue; //priority que for getting early time flights first

    bool runwayBusy;
    int  gateCounter;

    string assignGateAuto();
    int    getHardcodedRunway(string id);

public:
    ControlTower();

    static ControlTower* getInstance(); //static object for returning single shared instance of ControlTower

    void createFlight();
    void showFlights();
    void allocateRunway();
    void saveToFile();
};

// ABSTRACT BASE CLASS: Person
class Person {
protected:
    string name;
    int    id;

public:
    Person(string n = "", int i = 0); // constructor

    virtual void display() const = 0; // pure virtual function

    int    getID()   const;
    string getName() const;

    virtual ~Person();				// destructor
};

// DERIVED CLASS: Staff
class Staff : public Person {
private:
    string role;

public:
    static int totalStaff;

    Staff(string n = "", int i = 0, string r = "");

    void   display()  const override;
    string getRole()  const;

    friend void showStaffStats();
};

// FRIEND FUNCTION: showStaffStats
void showStaffStats();

// GATE CLASS
class Gate {
private:
    int    gateNumber;
    string assignedFlight;

public:
    Gate(int num = 0);           // constructor

    void assignFlight(string flightID);
    void display() const;
};

// TEMPLATE CLASS: Manager
template <class T>
class Manager {
private:
    vector<T> list;

public:
    void add(T obj)  { list.push_back(obj); }
    void showAll()   { for (auto x : list) x.display(); }
};

// TERMINAL CLASS (Composition with Gate)
class Terminal {
private:
    vector<Gate> gates;   // gates cannot exists independent of terminal(composition)

public:
    Terminal(int num = 3);    // constructor

    Gate& getGate(int index);
    void  showGates();
};

// SINGLETON pattern: ResourceManager
class ResourceManager {
private:
    static ResourceManager* instance;  // for returning single shared instance of ReasourceManager(singleton)

    vector<Staff> staffList;       // if resource manager destroyed staff wil also be destroyed(strong composition)
    map<int, vector<string>>  gateFlightMap;
    Terminal terminal;    //terminal lifetime dependent on Resource manager(compositon)

public:
    ResourceManager();

    static ResourceManager* getInstance();

    void addStaff();
    void showStaff();
    void assignGate();
    void showTerminal();
    void saveToFile();
    void showStats();
};

enum State { READY, NOT_READY, MAINTENANCE };   // ENUM: Aircraft State

// ABSTRACT CLASS: AircraftStatus
class AircraftStatus {
protected:
    string id;
    string model;
    State  state;

public:
    static int totalAircraft;

    AircraftStatus(string i, string m);   // constructor

    virtual void display()        const = 0;
    virtual void performService()       = 0;

    string getID()    const;
    State  getState() const;
    void   setState(State s);

    virtual ~AircraftStatus(); // destructor
};

// DERIVED: PassengerAircraft
class PassengerAircraft : public AircraftStatus {
    int seats;

public:
    PassengerAircraft(string i, string m, int s);	// constructor

    void display()        const override;
    void performService()       override;
};

// DERIVED: CargoAircraft
class CargoAircraft : public AircraftStatus {
    double capacity;

public:
    CargoAircraft(string i, string m, double c);  // constructor

    void display()        const override;
    void performService()       override;
};

// SERVICE CLASSES (Strategy Pattern)(to easily switch between any kind of service class)
class Service {
public:
    virtual void execute(AircraftStatus* a) = 0;	// pure virtual function 
    virtual ~Service() {}							// destructor
};

class CleaningService : public Service {
public:
    void execute(AircraftStatus* a) override;
};

class RepairService : public Service {
public:
    void execute(AircraftStatus* a) override;
};

// FUEL SYSTEM
class FuelSystem {
public:
    void refuel(AircraftStatus* a, double fuel);
};

// TEMPLATE CLASS: Repository
template <typename T>
class Repository {
    vector<T> data;

public:
    void      add(T item)       { data.push_back(item); }
    vector<T>& getAll()         { return data;           }
    void showAll()              { for (auto& x : data) x->display(); }
};

// SINGLETON: MaintenanceManager
class MaintenanceManager {
private:
    static MaintenanceManager* instance;  // for creating single instance of MaintenanceManager for avoiding conflicts(singleton)

    queue<AircraftStatus*> q;  // aggregation(weak ownership)
    FuelSystem fuel;  // fuel system managed and owned by MaintenanceManager(composition)

    MaintenanceManager();  // private constructor to prevent direct object creation from outside(singleton)

public:
    static MaintenanceManager* getInstance();

    Repository<AircraftStatus*> fleet;  //Repository holds aircraft references but does not fully own their lifecycle(aggregation)

    void addAircraftMenu();
    void addAircraft(AircraftStatus* a);
    void showAircraft();
    void displayFleet();
    void requestMaintenance(AircraftStatus* a);
    void processMaintenance();
    void refuelAircraft(AircraftStatus* a, double fuelAmount);
    void saveToFile();

    friend void systemStats();
};

// FRIEND FUNCTION: systemStats=
void systemStats();

void line();
void title(const string& t);

// ENUM: Flight Status
enum Status { SCHEDULED, AT_GATE, BOARDING, RUNWAY_ASSIGNED, TAKING_OFF, DEPARTED, ARRIVED, DELAYED };

string statusToString(Status s);

// TEMPLATE LOGGER
template <typename T>
class Logger {
public:
    static void log(const T& msg) {
        time_t now = time(0);
        cout << "[LOG " << ctime(&now) << "] " << msg << endl;
    }
};

// OBSERVER PATTERN
class Observer {
public:
    virtual void update(const string&, Status) = 0; // pure virtual function
};

class NotificationService : public Observer { // observer class that gets updates when subject state changes
public:
    void update(const string& id, Status s) override;
};

// AIRCRAFT CHECK
class AircraftCheck {
private:
    string id;
    bool   fuel;
    bool   crew;
    bool   maintenance;

public:
    AircraftCheck(string i = "", bool f = true, bool c = true, bool m = true); // constructor

    bool   isReady() const;
    string getId()   const;

    friend void inspect(const AircraftCheck& a); // friend function
};

void inspect(const AircraftCheck& a);

// ABSTRACT CLASS: Validator
class Validator {
public:
    virtual bool   validate() = 0; // pure virtual function
    virtual string getName()  = 0; // pure virtual function
    virtual ~Validator()      {}	// destructor
};

class FuelValidator : public Validator {
    AircraftCheck* a;  //holds aircraft references bue not owns the whole cycle(aggregation)
public:
    FuelValidator(AircraftCheck* a);  // FuelValidator holds aircraft references bue not owns the whole cycle(aggregation)
    bool   validate() override;
    string getName()  override;
};

class CrewValidator : public Validator {
    AircraftCheck* a;
public:
    CrewValidator(AircraftCheck* a);  // FuelValidator holds aircraft references bue not owns the whole cycle(aggregation)
    bool   validate() override;
    string getName()  override;
};

// Factory pattern
class ValidatorFactory {  
public:
    static vector<Validator*> createValidators(AircraftCheck* a);  //creates and returns a list of validators for AircraftCheck
};

// FLIGHT STATUS (Composition + Association)
class FlightStatus {
private:
    string         id;
    Status         status;
    AircraftCheck  aircraft;  // aircraft lifecycle depemnd on FlightStatus(composition)
    vector<Observer*> observers;  // FlightStatus not owns the whole lifecycle of Observers but access it from outside(aggregation)

public:
    FlightStatus(string i, AircraftCheck a);

    string getId()     const;
    Status getStatus() const;

    void attach(Observer* o);
    void notify();
    void setStatus(Status s);

    AircraftCheck* getAircraft();
};

// FLIGHT MANAGER (STL Map)
class FlightManager {
private:
    map<string, FlightStatus*> flights;  //stores pointers to FlightStatus objects(aggregation)

public:
    void add(FlightStatus* f);

    FlightStatus*  get(const string& id);
    vector<string> getAll();
    void           display();
};

// SINGLETON: Coordinator
class Coordinator {
private:
    static Coordinator* instance;  // for returning single shared instance of Coordinator
    FlightManager manager; // coordinator directly owns FlightManager(compostion)
    static int checks;

    Coordinator();  //prevents direct object creation from outside( private constructor)

public:
    static Coordinator* get();  //returns single shared instance of Coordinator(singleton access point)

    FlightManager& getManager();

    bool canFly(string id);
    static void showStats();

    void saveReport();
    void loadDummy();
};

// CONTROL TOWER QUEUE (Special Module)
class ControlTowerQue {
private:
    Coordinator*  c;  // ControlTower not owns the whole lifecycle of Coordinator but can access it from outside(aggregation)
    queue<string> priorityQueue; //for scheduling flights with respect to their time

public:
    ControlTowerQue(Coordinator* c);  //constructor

    void evaluateAll();
    void processQueue();
};

#endif // AIRPORT_H