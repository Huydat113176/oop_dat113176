#include <iostream>
#include <string>
#include <iomanip>
#include <cstdlib>
#include <ctime>
#include <limits>

using namespace std;

class Vehicle {
protected:
    int vehicleID;
    int entryTime;
    int parkingDuration;

public:
    Vehicle(int id, int entry, int duration) {
        vehicleID = id;
        entryTime = entry;
        parkingDuration = duration;
    }

    virtual ~Vehicle() {}

    int getVehicleID() const {
        return vehicleID;
    }

    int getEntryTime() const {
        return entryTime;
    }

    int getParkingDuration() const {
        return parkingDuration;
    }

    void setVehicleID(int id) {
        vehicleID = id;
    }

    void setEntryTime(int entry) {
        entryTime = entry;
    }

    void setParkingDuration(int duration) {
        parkingDuration = duration;
    }

    virtual double calculateFee() const = 0;

    virtual void display() const = 0;

    virtual string getType() const = 0;

    virtual Vehicle* clone() const = 0;
};

class Car : public Vehicle {
private:
    int numberOfSeats;

public:
    Car(int id, int entry, int duration, int seats)
        : Vehicle(id, entry, duration) {
        numberOfSeats = seats;
    }

    double calculateFee() const override {
        double price = 6.0;
        double total = 0;

        bool peak =
            (entryTime >= 6 && entryTime <= 9) ||
            (entryTime >= 15 && entryTime <= 18);

        for (int i = 0; i < parkingDuration; i++) {
            if (i < 2)
                total += price * (peak ? 1.30 : 0.95);
            else
                total += price * 0.90;
        }

        return total;
    }

    void display() const override {
        cout << "ID: " << vehicleID
             << " | Loai xe: " << getType()
             << " | Gio vao: " << entryTime
             << "h | Thoi gian: " << parkingDuration
             << "h | So cho: " << numberOfSeats
             << " | Phi: $"
             << fixed << setprecision(2)
             << calculateFee() << endl;
    }

    string getType() const override {
        return "Car";
    }

    Vehicle* clone() const override {
        return new Car(*this);
    }
};

class Motorcycle : public Vehicle {
private:
    int engineCapacity;

public:
    Motorcycle(int id, int entry, int duration, int cc)
        : Vehicle(id, entry, duration) {
        engineCapacity = cc;
    }

    double calculateFee() const override {
        double price = 4.0;
        double total = 0;

        bool peak =
            (entryTime >= 6 && entryTime <= 9) ||
            (entryTime >= 15 && entryTime <= 18);

        for (int i = 0; i < parkingDuration; i++) {
            if (i < 2)
                total += price * (peak ? 1.30 : 0.95);
            else
                total += price * 0.90;
        }

        return total;
    }

    void display() const override {
        cout << "ID: " << vehicleID
             << " | Loai xe: " << getType()
             << " | Gio vao: " << entryTime
             << "h | Thoi gian: " << parkingDuration
             << "h | Dung tich: " << engineCapacity
             << "cc | Phi: $"
             << fixed << setprecision(2)
             << calculateFee() << endl;
    }

    string getType() const override {
        return "Motorcycle";
    }

    Vehicle* clone() const override {
        return new Motorcycle(*this);
    }
};

class Bicycle : public Vehicle {
private:
    bool isElectric;

public:
    Bicycle(int id, int entry, int duration, bool electric)
        : Vehicle(id, entry, duration) {
        isElectric = electric;
    }

    double calculateFee() const override {
        double price = 2.0;
        double total = 0;

        bool peak =
            (entryTime >= 6 && entryTime <= 9) ||
            (entryTime >= 15 && entryTime <= 18);

        for (int i = 0; i < parkingDuration; i++) {
            if (i < 2)
                total += price * (peak ? 1.30 : 0.95);
            else
                total += price * 0.90;
        }

        return total;
    }

    void display() const override {
        cout << "ID: " << vehicleID
             << " | Loai xe: " << getType()
             << " | Gio vao: " << entryTime
             << "h | Thoi gian: " << parkingDuration
             << "h | Loai xe dap: "
             << (isElectric ? "Xe dap dien" : "Xe dap thuong")
             << " | Phi: $"
             << fixed << setprecision(2)
             << calculateFee() << endl;
    }

    string getType() const override {
        return "Bicycle";
    }

    Vehicle* clone() const override {
        return new Bicycle(*this);
    }
};

class ParkingLot {
private:
    int parkID;
    char size;
    int capacity;
    int currentVehicleCount;
    Vehicle** vehicles;

public:
    ParkingLot() {
        parkID = 0;
        size = 'S';
        capacity = 1;
        currentVehicleCount = 0;

        vehicles = new Vehicle*[capacity];

        for (int i = 0; i < capacity; i++) {
            vehicles[i] = nullptr;
        }
    }

    ParkingLot(int id, char s) {
        parkID = id;
        size = s;

        if (size == 'S')
            capacity = 1;
        else if (size == 'M')
            capacity = 2;
        else
            capacity = 3;

        currentVehicleCount = 0;

        vehicles = new Vehicle*[capacity];

        for (int i = 0; i < capacity; i++) {
            vehicles[i] = nullptr;
        }
    }

    ~ParkingLot() {
        for (int i = 0; i < currentVehicleCount; i++) {
            delete vehicles[i];
            vehicles[i] = nullptr;
        }

        delete[] vehicles;
        vehicles = nullptr;
    }

    ParkingLot(const ParkingLot& other) {
        parkID = other.parkID;
        size = other.size;
        capacity = other.capacity;
        currentVehicleCount = other.currentVehicleCount;

        vehicles = new Vehicle*[capacity];

        for (int i = 0; i < capacity; i++) {
            vehicles[i] = nullptr;
        }

        try {
            for (int i = 0; i < currentVehicleCount; i++) {
                vehicles[i] = other.vehicles[i]->clone();
            }
        }
        catch (...) {
            for (int i = 0; i < currentVehicleCount; i++) {
                delete vehicles[i];
            }

            delete[] vehicles;
            throw;
        }
    }

    ParkingLot& operator=(const ParkingLot& other) {
        if (this == &other)
            return *this;

        ParkingLot temp(other);

        int tempID = parkID;
        parkID = temp.parkID;
        temp.parkID = tempID;

        char tempSize = size;
        size = temp.size;
        temp.size = tempSize;

        int tempCapacity = capacity;
        capacity = temp.capacity;
        temp.capacity = tempCapacity;

        int tempCount = currentVehicleCount;
        currentVehicleCount = temp.currentVehicleCount;
        temp.currentVehicleCount = tempCount;

        Vehicle** tempVehicles = vehicles;
        vehicles = temp.vehicles;
        temp.vehicles = tempVehicles;

        return *this;
    }

    int getParkID() const {
        return parkID;
    }

    int getCurrentVehicleCount() const {
        return currentVehicleCount;
    }

    void resize(int newCapacity) {
        Vehicle** newVehicles = new Vehicle*[newCapacity];

        for (int i = 0; i < newCapacity; i++) {
            newVehicles[i] = nullptr;
        }

        for (int i = 0; i < currentVehicleCount; i++) {
            newVehicles[i] = vehicles[i];
        }

        delete[] vehicles;
        vehicles = nullptr;

        vehicles = newVehicles;
        capacity = newCapacity;

        cout << "Da mo rong suc chua bai "
             << parkID << " len "
             << capacity << " xe!\n";
    }

    int findVehicleIndex(int id) const {
        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i]->getVehicleID() == id)
                return i;
        }

        return -1;
    }

    bool addVehicle(Vehicle* v) {
        if (v == nullptr)
            return false;

        if (currentVehicleCount == capacity) {
            resize(capacity * 2);
        }

        vehicles[currentVehicleCount] = v;
        currentVehicleCount++;

        return true;
    }

    bool removeVehicle(int id) {
        int index = findVehicleIndex(id);

        if (index == -1)
            return false;

        delete vehicles[index];
        vehicles[index] = nullptr;

        for (int i = index; i < currentVehicleCount - 1; i++) {
            vehicles[i] = vehicles[i + 1];
        }

        currentVehicleCount--;

        vehicles[currentVehicleCount] = nullptr;

        return true;
    }

    void displayLotInfo() const {
        cout << "\nBai do: " << parkID
             << " [" << size << "] "
             << currentVehicleCount << "/"
             << capacity << " xe\n";

        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i] != nullptr) {
                vehicles[i]->display();
            }
        }
    }

    void displayVehiclesByType(string type) const {
        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i] != nullptr &&
                vehicles[i]->getType() == type) {

                vehicles[i]->display();
            }
        }
    }

    void getTypeSummary(
        string type,
        int& count,
        double& total
    ) const {

        count = 0;
        total = 0;

        for (int i = 0; i < currentVehicleCount; i++) {
            if (vehicles[i] != nullptr &&
                vehicles[i]->getType() == type) {

                count++;
                total += vehicles[i]->calculateFee();
            }
        }
    }
};

class SystemInterface {
private:
    int lotCapacity;
    int currentLotCount;
    ParkingLot** parkingLots;

    int findLotIndex(int id) const {
        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i] != nullptr &&
                parkingLots[i]->getParkID() == id) {

                return i;
            }
        }

        return -1;
    }

public:
    SystemInterface() {
        lotCapacity = 5;
        currentLotCount = 0;

        parkingLots = new ParkingLot*[lotCapacity];

        for (int i = 0; i < lotCapacity; i++) {
            parkingLots[i] = nullptr;
        }
    }

    ~SystemInterface() {
        for (int i = 0; i < currentLotCount; i++) {
            delete parkingLots[i];
            parkingLots[i] = nullptr;
        }

        delete[] parkingLots;
        parkingLots = nullptr;
    }

    SystemInterface(const SystemInterface& other) {
        lotCapacity = other.lotCapacity;
        currentLotCount = other.currentLotCount;

        parkingLots = new ParkingLot*[lotCapacity];

        for (int i = 0; i < lotCapacity; i++) {
            parkingLots[i] = nullptr;
        }

        try {
            for (int i = 0; i < currentLotCount; i++) {
                parkingLots[i] =
                    new ParkingLot(*other.parkingLots[i]);
            }
        }
        catch (...) {
            for (int i = 0; i < currentLotCount; i++) {
                delete parkingLots[i];
            }

            delete[] parkingLots;
            throw;
        }
    }

    SystemInterface& operator=(const SystemInterface& other) {
        if (this == &other)
            return *this;

        SystemInterface temp(other);

        int tempCapacity = lotCapacity;
        lotCapacity = temp.lotCapacity;
        temp.lotCapacity = tempCapacity;

        int tempCount = currentLotCount;
        currentLotCount = temp.currentLotCount;
        temp.currentLotCount = tempCount;

        ParkingLot** tempLots = parkingLots;
        parkingLots = temp.parkingLots;
        temp.parkingLots = tempLots;

        return *this;
    }

    bool isParkIDExists(int id) const {
        return findLotIndex(id) != -1;
    }

    bool isVehicleIDExists(int id) const {
        for (int i = 0; i < currentLotCount; i++) {
            if (parkingLots[i]->findVehicleIndex(id) != -1)
                return true;
        }

        return false;
    }

    int generateRandomID() {
        return 100000 + rand() % 900000;
    }

    int generateUniqueParkID() {
        int id;

        do {
            id = generateRandomID();
        } while (isParkIDExists(id));

        return id;
    }

    int generateUniqueVehicleID() {
        int id;

        do {
            id = generateRandomID();
        } while (isVehicleIDExists(id));

        return id;
    }

    int inputInt(string message) {
        int x;

        while (true) {
            cout << message;
            cin >> x;

            if (cin.fail()) {
                cout << "Du lieu khong hop le! Nhap lai.\n";

                cin.clear();

                cin.ignore(
                    numeric_limits<streamsize>::max(),
                    '\n'
                );
            }
            else {
                return x;
            }
        }
    }

    void resizeSystem(int newCapacity) {
        ParkingLot** newLots =
            new ParkingLot*[newCapacity];

        for (int i = 0; i < newCapacity; i++) {
            newLots[i] = nullptr;
        }

        for (int i = 0; i < currentLotCount; i++) {
            newLots[i] = parkingLots[i];
        }

        delete[] parkingLots;
        parkingLots = nullptr;

        parkingLots = newLots;
        lotCapacity = newCapacity;

        cout << "Da mo rong suc chua he thong len "
             << lotCapacity << " bai!\n";
    }

    void runMenu() {
        int choice;

        while (true) {
            cout << "\n========== QUAN LY BAI DO XE ==========\n";
            cout << "1. Tao bai do xe moi\n";
            cout << "2. Them xe vao bai do\n";
            cout << "3. Xoa bai do xe\n";
            cout << "4. Lay xe ra khoi bai\n";
            cout << "5. Hien thi tat ca bai do\n";
            cout << "6. Hien thi xe theo bai\n";
            cout << "7. Liet ke xe theo loai\n";
            cout << "8. Bao cao phi do xe trung binh\n";
            cout << "9. Thoat\n";

            choice = inputInt("Chon chuc nang: ");

            switch (choice) {

                case 1: {
                    if (currentLotCount == lotCapacity) {
                        resizeSystem(lotCapacity * 2);
                    }

                    int id = inputInt("Nhap ma bai: ");

                    if (isParkIDExists(id)) {
                        cout << "Ma bai bi trung! Tu dong tao ma moi.\n";

                        id = generateUniqueParkID();

                        cout << "Ma bai moi: " << id << endl;
                    }

                    char s;

                    while (true) {
                        cout << "Kich thuoc (S/M/L): ";
                        cin >> s;

                        if (s == 'S' || s == 'M' || s == 'L')
                            break;

                        cout << "Kich thuoc khong hop le!\n";
                    }

                    parkingLots[currentLotCount] =
                        new ParkingLot(id, s);

                    currentLotCount++;

                    cout << "Tao bai do thanh cong!\n";

                    break;
                }

                case 2: {
                    if (currentLotCount == 0) {
                        cout << "Chua co bai do nao!\n";
                        break;
                    }

                    int id = inputInt("Nhap ma xe: ");

                    if (isVehicleIDExists(id)) {
                        cout << "Ma xe bi trung! Tu dong tao ma moi.\n";

                        id = generateUniqueVehicleID();

                        cout << "Ma xe moi: " << id << endl;
                    }

                    cout << "\nChon loai xe:\n";
                    cout << "1. Car\n";
                    cout << "2. Motorcycle\n";
                    cout << "3. Bicycle\n";

                    int type;

                    do {
                        type = inputInt("Lua chon: ");

                        if (type < 1 || type > 3)
                            cout << "Lua chon khong hop le!\n";

                    } while (type < 1 || type > 3);

                    int entry;

                    do {
                        entry = inputInt("Gio vao (0-23): ");

                        if (entry < 0 || entry > 23)
                            cout << "Gio vao khong hop le!\n";

                    } while (entry < 0 || entry > 23);

                    int duration;

                    do {
                        duration = inputInt("Thoi gian do (1-23): ");

                        if (duration < 1 || duration > 23)
                            cout << "Thoi gian do khong hop le!\n";

                    } while (duration < 1 || duration > 23);

                    Vehicle* newVehicle = nullptr;

                    switch (type) {

                        case 1: {
                            int seats;

                            do {
                                seats = inputInt("Nhap so cho ngoi: ");

                                if (seats <= 0)
                                    cout << "So cho khong hop le!\n";

                            } while (seats <= 0);

                            newVehicle =
                                new Car(id, entry, duration, seats);

                            break;
                        }

                        case 2: {
                            int cc;

                            do {
                                cc = inputInt("Nhap dung tich xi-lanh (cc): ");

                                if (cc <= 0)
                                    cout << "Dung tich khong hop le!\n";

                            } while (cc <= 0);

                            newVehicle =
                                new Motorcycle(id, entry, duration, cc);

                            break;
                        }

                        case 3: {
                            int electric;

                            do {
                                electric = inputInt(
                                    "Xe dap dien? (1. Co / 0. Khong): "
                                );

                                if (electric != 0 && electric != 1)
                                    cout << "Lua chon khong hop le!\n";

                            } while (electric != 0 && electric != 1);

                            newVehicle =
                                new Bicycle(id, entry, duration, electric == 1);

                            break;
                        }
                    }

                    bool success = false;

                    for (int i = 0; i < currentLotCount; i++) {
                        if (parkingLots[i]->addVehicle(newVehicle)) {
                            success = true;

                            cout << "Da them xe vao bai "
                                 << parkingLots[i]->getParkID()
                                 << endl;

                            break;
                        }
                    }

                    if (success) {
                        cout << "Phi gui xe: $"
                             << fixed << setprecision(2)
                             << newVehicle->calculateFee()
                             << endl;
                    }

                    break;
                }

                case 3: {
                    int id = inputInt("Nhap ma bai can xoa: ");

                    int index = findLotIndex(id);

                    if (index == -1) {
                        cout << "Khong tim thay bai do!\n";
                        break;
                    }

                    delete parkingLots[index];
                    parkingLots[index] = nullptr;

                    for (int i = index; i < currentLotCount - 1; i++) {
                        parkingLots[i] = parkingLots[i + 1];
                    }

                    currentLotCount--;

                    parkingLots[currentLotCount] = nullptr;

                    cout << "Xoa bai do thanh cong!\n";

                    break;
                }

                case 4: {
                    int id = inputInt("Nhap ma xe can lay ra: ");

                    bool success = false;

                    for (int i = 0; i < currentLotCount; i++) {
                        if (parkingLots[i]->removeVehicle(id)) {
                            success = true;
                            break;
                        }
                    }

                    if (success)
                        cout << "Lay xe ra thanh cong!\n";
                    else
                        cout << "Khong tim thay xe!\n";

                    break;
                }

                case 5: {
                    if (currentLotCount == 0) {
                        cout << "He thong chua co bai do!\n";
                        break;
                    }

                    for (int i = 0; i < currentLotCount; i++) {
                        if (parkingLots[i] != nullptr) {
                            parkingLots[i]->displayLotInfo();
                        }
                    }

                    break;
                }

                case 6: {
                    int id = inputInt("Nhap ma bai: ");

                    int index = findLotIndex(id);

                    if (index == -1)
                        cout << "Khong tim thay bai do!\n";
                    else
                        parkingLots[index]->displayLotInfo();

                    break;
                }

                case 7: {
                    cout << "Chon loai xe:\n";
                    cout << "1. Car\n";
                    cout << "2. Motorcycle\n";
                    cout << "3. Bicycle\n";

                    int choiceType = inputInt("Lua chon: ");

                    string type;

                    if (choiceType == 1)
                        type = "Car";
                    else if (choiceType == 2)
                        type = "Motorcycle";
                    else if (choiceType == 3)
                        type = "Bicycle";
                    else {
                        cout << "Loai xe khong hop le!\n";
                        break;
                    }

                    bool found = false;

                    for (int i = 0; i < currentLotCount; i++) {
                        int count;
                        double total;

                        parkingLots[i]->getTypeSummary(
                            type, count, total
                        );

                        if (count > 0) {
                            cout << "\nBai "
                                 << parkingLots[i]->getParkID()
                                 << ":\n";

                            parkingLots[i]->displayVehiclesByType(type);

                            found = true;
                        }
                    }

                    if (!found)
                        cout << "Khong co xe thuoc loai nay!\n";

                    break;
                }

                case 8: {
                    string types[3] = {
                        "Car",
                        "Motorcycle",
                        "Bicycle"
                    };

                    for (int t = 0; t < 3; t++) {
                        int totalCount = 0;
                        double totalFee = 0;

                        cout << "\nLoai xe: "
                             << types[t] << endl;

                        for (int i = 0; i < currentLotCount; i++) {
                            int count;
                            double fee;

                            parkingLots[i]->getTypeSummary(
                                types[t], count, fee
                            );

                            if (count > 0) {
                                cout << "Bai "
                                     << parkingLots[i]->getParkID()
                                     << ": " << count
                                     << " xe | Tong phi: $"
                                     << fixed << setprecision(2)
                                     << fee << endl;
                            }

                            totalCount += count;
                            totalFee += fee;
                        }

                        if (totalCount == 0) {
                            cout << "Khong co xe!\n";
                        }
                        else {
                            cout << "Tong so xe: "
                                 << totalCount << endl;

                            cout << "Phi trung binh: $"
                                 << fixed << setprecision(2)
                                 << totalFee / totalCount
                                 << endl;
                        }
                    }

                    break;
                }

                case 9:
                    cout << "Thoat chuong trinh!\n";
                    return;

                default:
                    cout << "Lua chon khong hop le!\n";
            }
        }
    }
};

int main() {
    srand(time(0));

    SystemInterface system;

    system.runMenu();

    return 0;
}
