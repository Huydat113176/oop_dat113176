#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <stdexcept>
#include <limits>

using namespace std;

class Vehicle {
protected:
    int vehicleID;
    int entryTime;
    int parkingDuration;

public:
    Vehicle(int id, int time, int duration) {
        if (time < 0 || time > 23) {
            throw invalid_argument("Gio vao bai khong hop le!");
        }

        if (duration <= 0) {
            throw invalid_argument("Thoi luong do xe khong hop le!");
        }

        if (id <= 0) {
            throw invalid_argument("Ma xe khong hop le!");
        }

        vehicleID = id;
        entryTime = time;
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

    virtual double calculateFee() const = 0;
    virtual void display() const = 0;
    virtual string getType() const = 0;
    virtual string toFileFormat() const = 0;
};

class Car : public Vehicle {
private:
    int numberOfSeats;

public:
    Car(int id, int time, int duration, int seats)
        : Vehicle(id, time, duration) {

        if (seats <= 0) {
            throw invalid_argument("So cho ngoi khong hop le!");
        }

        numberOfSeats = seats;
    }

    double calculateFee() const override {
        double rate = 6.0;
        double fee = 0;

        int firstHours = min(parkingDuration, 2);
        int remainingHours = max(0, parkingDuration - 2);

        bool peak = (entryTime >= 6 && entryTime <= 9) ||
                    (entryTime >= 15 && entryTime <= 18);

        double factor = peak ? 1.30 : 0.95;

        fee = firstHours * rate * factor;
        fee += remainingHours * rate * 0.90;

        return fee;
    }

    void display() const override {
        cout << left
             << setw(12) << "CAR"
             << setw(12) << vehicleID
             << setw(12) << entryTime
             << setw(12) << parkingDuration
             << setw(12) << numberOfSeats
             << setw(12) << fixed << setprecision(2)
             << calculateFee() << "\n";
    }

    string getType() const override {
        return "CAR";
    }

    string toFileFormat() const override {
        ostringstream out;

        out << "CAR "
            << vehicleID << " "
            << entryTime << " "
            << parkingDuration << " "
            << numberOfSeats;

        return out.str();
    }
};

class Motorcycle : public Vehicle {
private:
    int engineCapacity;

public:
    Motorcycle(int id, int time, int duration, int capacity)
        : Vehicle(id, time, duration) {

        if (capacity <= 0) {
            throw invalid_argument("Dung tich dong co khong hop le!");
        }

        engineCapacity = capacity;
    }

    double calculateFee() const override {
        double rate = 4.0;
        double fee = 0;

        int firstHours = min(parkingDuration, 2);
        int remainingHours = max(0, parkingDuration - 2);

        bool peak = (entryTime >= 6 && entryTime <= 9) ||
                    (entryTime >= 15 && entryTime <= 18);

        double factor = peak ? 1.30 : 0.95;

        fee = firstHours * rate * factor;
        fee += remainingHours * rate * 0.90;

        return fee;
    }

    void display() const override {
        cout << left
             << setw(12) << "MOTORCYCLE"
             << setw(12) << vehicleID
             << setw(12) << entryTime
             << setw(12) << parkingDuration
             << setw(12) << engineCapacity
             << setw(12) << fixed << setprecision(2)
             << calculateFee() << "\n";
    }

    string getType() const override {
        return "MOTORCYCLE";
    }

    string toFileFormat() const override {
        ostringstream out;

        out << "MOTORCYCLE "
            << vehicleID << " "
            << entryTime << " "
            << parkingDuration << " "
            << engineCapacity;

        return out.str();
    }
};

class Bicycle : public Vehicle {
private:
    bool isElectric;

public:
    Bicycle(int id, int time, int duration, bool electric)
        : Vehicle(id, time, duration) {

        isElectric = electric;
    }

    double calculateFee() const override {
        double rate = 2.0;
        double fee = 0;

        int firstHours = min(parkingDuration, 2);
        int remainingHours = max(0, parkingDuration - 2);

        bool peak = (entryTime >= 6 && entryTime <= 9) ||
                    (entryTime >= 15 && entryTime <= 18);

        double factor = peak ? 1.30 : 0.95;

        fee = firstHours * rate * factor;
        fee += remainingHours * rate * 0.90;

        return fee;
    }

    void display() const override {
        cout << left
             << setw(12) << "BICYCLE"
             << setw(12) << vehicleID
             << setw(12) << entryTime
             << setw(12) << parkingDuration
             << setw(12) << (isElectric ? "Electric" : "Normal")
             << setw(12) << fixed << setprecision(2)
             << calculateFee() << "\n";
    }

    string getType() const override {
        return "BICYCLE";
    }

    string toFileFormat() const override {
        ostringstream out;

        out << "BICYCLE "
            << vehicleID << " "
            << entryTime << " "
            << parkingDuration << " "
            << (isElectric ? 1 : 0);

        return out.str();
    }
};

class ParkingLot {
private:
    int parkID;
    char size;
    int capacity;

    vector<unique_ptr<Vehicle>> vehicles;

public:
    ParkingLot(int id, char s) {
        if (id <= 0) {
            throw invalid_argument("Ma bai do khong hop le!");
        }

        if (s != 'S' && s != 'M' && s != 'L') {
            throw invalid_argument("Kich thuoc bai do khong hop le!");
        }

        parkID = id;
        size = s;

        if (size == 'S') {
            capacity = 1;
        } else if (size == 'M') {
            capacity = 2;
        } else {
            capacity = 3;
        }
    }

    int getParkID() const {
        return parkID;
    }

    char getSize() const {
        return size;
    }

    int getCapacity() const {
        return capacity;
    }

    int getVehicleCount() const {
        return static_cast<int>(vehicles.size());
    }

    const vector<unique_ptr<Vehicle>>& getVehicles() const {
        return vehicles;
    }

    bool addVehicle(unique_ptr<Vehicle> v) {
        if (!v || static_cast<int>(vehicles.size()) >= capacity) {
            return false;
        }

        for (const auto& vehicle : vehicles) {
            if (vehicle->getVehicleID() == v->getVehicleID()) {
                throw invalid_argument("Ma xe da ton tai trong bai!");
            }
        }

        vehicles.push_back(move(v));

        return true;
    }

    bool removeVehicle(int id) {
        for (auto it = vehicles.begin(); it != vehicles.end(); ++it) {
            if ((*it)->getVehicleID() == id) {
                vehicles.erase(it);
                return true;
            }
        }

        return false;
    }

    void display() const {
        cout << "\nMa bai: " << parkID
             << " | Kich thuoc: " << size
             << " | So xe: " << vehicles.size()
             << "/" << capacity << "\n";
    }

    void displayVehicles() const {
        display();

        if (vehicles.empty()) {
            cout << "Bai do chua co xe!\n";
            return;
        }

        cout << left
             << setw(12) << "Loai xe"
             << setw(12) << "Ma xe"
             << setw(12) << "Gio vao"
             << setw(12) << "Thoi luong"
             << setw(12) << "Thuoc tinh"
             << setw(12) << "Phi\n";

        for (const auto& vehicle : vehicles) {
            vehicle->display();
        }
    }
};

class SystemInterface {
private:
    vector<ParkingLot> parkingLots;

    int findLot(int id) const {
        for (int i = 0; i < static_cast<int>(parkingLots.size()); i++) {
            if (parkingLots[i].getParkID() == id) {
                return i;
            }
        }

        return -1;
    }

    bool isVehicleIDExist(int id) const {
        for (const auto& lot : parkingLots) {
            for (const auto& vehicle : lot.getVehicles()) {
                if (vehicle->getVehicleID() == id) {
                    return true;
                }
            }
        }

        return false;
    }

    int readInt(const string& message) {
        int value;

        cout << message;

        if (!(cin >> value)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw invalid_argument("Du lieu nhap khong hop le!");
        }

        return value;
    }

    char readSize() {
        char s;

        cout << "Nhap kich thuoc bai (S/M/L): ";

        if (!(cin >> s)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            throw invalid_argument("Kich thuoc bai khong hop le!");
        }

        if (s >= 'a' && s <= 'z') {
            s = static_cast<char>(s - 'a' + 'A');
        }

        return s;
    }

    unique_ptr<Vehicle> createVehicle() {
        int type = readInt(
            "1. Car\n"
            "2. Motorcycle\n"
            "3. Bicycle\n"
            "Chon loai xe: "
        );

        int id = readInt("Nhap ma xe: ");
        int time = readInt("Nhap gio vao bai (0-23): ");
        int duration = readInt("Nhap thoi luong do: ");

        switch (type) {
            case 1: {
                int seats = readInt("Nhap so cho ngoi: ");

                return make_unique<Car>(
                    id, time, duration, seats
                );
            }

            case 2: {
                int capacity = readInt("Nhap dung tich dong co: ");

                return make_unique<Motorcycle>(
                    id, time, duration, capacity
                );
            }

            case 3: {
                int electric = readInt(
                    "Xe dien (1: Co, 0: Khong): "
                );

                if (electric != 0 && electric != 1) {
                    throw invalid_argument(
                        "Thuoc tinh xe dap khong hop le!"
                    );
                }

                return make_unique<Bicycle>(
                    id, time, duration, electric == 1
                );
            }

            default:
                throw invalid_argument("Loai xe khong hop le!");
        }
    }

public:
    void loadFromFile(const string& filename) {
        ifstream file(filename);

        if (!file.is_open()) {
            throw runtime_error(
                "Khong the mo tep ParkingLotInfo.txt!"
            );
        }

        vector<ParkingLot> loadedLots;
        ParkingLot* currentLot = nullptr;
        string line;

        while (getline(file, line)) {
            if (line.empty()) {
                continue;
            }

            istringstream iss(line);
            string type;

            if (!(iss >> type)) {
                continue;
            }

            if (type == "PARKING_LOT") {
                int id;
                char size;
                string extra;

                if (!(iss >> id >> size) || (iss >> extra)) {
                    throw runtime_error(
                        "Du lieu PARKING_LOT khong hop le!"
                    );
                }

                if (size >= 'a' && size <= 'z') {
                    size = static_cast<char>(size - 'a' + 'A');
                }

                for (const auto& lot : loadedLots) {
                    if (lot.getParkID() == id) {
                        throw runtime_error(
                            "Ma bai do bi trung trong tep!"
                        );
                    }
                }

                loadedLots.emplace_back(id, size);
                currentLot = &loadedLots.back();
            } else {
                if (currentLot == nullptr) {
                    throw runtime_error(
                        "Phuong tien chua thuoc bai do nao!"
                    );
                }

                int id, time, duration, attribute;
                string extra;

                if (!(iss >> id >> time >> duration >> attribute)
                    || (iss >> extra)) {
                    throw runtime_error(
                        "Du lieu phuong tien khong hop le!"
                    );
                }

                unique_ptr<Vehicle> vehicle;

                if (type == "CAR") {
                    vehicle = make_unique<Car>(
                        id, time, duration, attribute
                    );
                } else if (type == "MOTORCYCLE") {
                    vehicle = make_unique<Motorcycle>(
                        id, time, duration, attribute
                    );
                } else if (type == "BICYCLE") {
                    if (attribute != 0 && attribute != 1) {
                        throw runtime_error(
                            "Du lieu xe dap dien khong hop le!"
                        );
                    }

                    vehicle = make_unique<Bicycle>(
                        id, time, duration, attribute == 1
                    );
                } else {
                    throw runtime_error(
                        "Loai phuong tien trong tep khong hop le!"
                    );
                }

                for (const auto& lot : loadedLots) {
                    for (const auto& v : lot.getVehicles()) {
                        if (v->getVehicleID() == id) {
                            throw runtime_error(
                                "Ma xe bi trung trong tep!"
                            );
                        }
                    }
                }

                if (!currentLot->addVehicle(move(vehicle))) {
                    throw runtime_error(
                        "Bai do da vuot qua suc chua!"
                    );
                }
            }
        }

        if (file.bad()) {
            throw runtime_error("Loi khi doc tep du lieu!");
        }

        parkingLots = move(loadedLots);

        cout << "Doc du lieu tu tep thanh cong!\n";
    }

    void saveToFile(const string& filename) const {
        ofstream file(filename);

        if (!file.is_open()) {
            throw runtime_error(
                "Khong the mo tep ParkingLotInfo.txt!"
            );
        }

        for (const auto& lot : parkingLots) {
            file << "PARKING_LOT "
                 << lot.getParkID() << " "
                 << lot.getSize() << "\n";

            for (const auto& vehicle : lot.getVehicles()) {
                file << vehicle->toFileFormat() << "\n";
            }
        }

        if (!file) {
            throw runtime_error("Loi khi ghi tep du lieu!");
        }

        cout << "Luu du lieu thanh cong!\n";
    }

    void createLot() {
        int id = readInt("Nhap ma bai do: ");
        char size = readSize();

        if (findLot(id) != -1) {
            throw invalid_argument("Ma bai do da ton tai!");
        }

        parkingLots.emplace_back(id, size);

        cout << "Tao bai do thanh cong!\n";
    }

    void addVehicle() {
        int lotID = readInt("Nhap ma bai do: ");
        int index = findLot(lotID);

        if (index == -1) {
            throw invalid_argument("Khong tim thay bai do!");
        }

        unique_ptr<Vehicle> vehicle = createVehicle();

        if (isVehicleIDExist(vehicle->getVehicleID())) {
            throw invalid_argument("Ma xe da ton tai!");
        }

        if (!parkingLots[index].addVehicle(move(vehicle))) {
            cout << "Bai do da day!\n";
            return;
        }

        cout << "Them xe thanh cong!\n";
    }

    void deleteLot() {
        int id = readInt("Nhap ma bai do can xoa: ");
        int index = findLot(id);

        if (index == -1) {
            cout << "Khong tim thay bai do!\n";
            return;
        }

        parkingLots.erase(parkingLots.begin() + index);

        cout << "Xoa bai do thanh cong!\n";
    }

    void removeVehicle() {
        int lotID = readInt("Nhap ma bai do: ");
        int index = findLot(lotID);

        if (index == -1) {
            cout << "Khong tim thay bai do!\n";
            return;
        }

        int id = readInt("Nhap ma xe can lay ra: ");

        if (parkingLots[index].removeVehicle(id)) {
            cout << "Lay xe ra thanh cong!\n";
        } else {
            cout << "Khong tim thay xe!\n";
        }
    }

    void displayAllLots() const {
        if (parkingLots.empty()) {
            cout << "He thong chua co bai do!\n";
            return;
        }

        for (const auto& lot : parkingLots) {
            lot.display();
        }
    }

    void displayVehiclesByLot() const {
        int id = const_cast<SystemInterface*>(this)->readInt(
            "Nhap ma bai do: "
        );

        int index = findLot(id);

        if (index == -1) {
            cout << "Khong tim thay bai do!\n";
            return;
        }

        parkingLots[index].displayVehicles();
    }

    void displayVehiclesByType() const {
        cout << "\n1. Car\n";
        cout << "2. Motorcycle\n";
        cout << "3. Bicycle\n";

        int choice = const_cast<SystemInterface*>(this)->readInt(
            "Chon loai xe: "
        );

        string type;

        if (choice == 1) {
            type = "CAR";
        } else if (choice == 2) {
            type = "MOTORCYCLE";
        } else if (choice == 3) {
            type = "BICYCLE";
        } else {
            throw invalid_argument("Lua chon khong hop le!");
        }

        bool found = false;

        for (const auto& lot : parkingLots) {
            for (const auto& vehicle : lot.getVehicles()) {
                if (vehicle->getType() == type) {
                    vehicle->display();
                    found = true;
                }
            }
        }

        if (!found) {
            cout << "Khong co xe thuoc loai nay!\n";
        }
    }

    void feeSummary() const {
        double totalFee = 0;
        int totalVehicles = 0;

        for (const auto& lot : parkingLots) {
            for (const auto& vehicle : lot.getVehicles()) {
                totalFee += vehicle->calculateFee();
                totalVehicles++;
            }
        }

        if (totalVehicles == 0) {
            cout << "Chua co phuong tien trong he thong!\n";
            return;
        }

        cout << fixed << setprecision(2);
        cout << "Tong so xe: " << totalVehicles << "\n";
        cout << "Tong phi: " << totalFee << "\n";
        cout << "Phi trung binh: "
             << totalFee / totalVehicles << "\n";
    }

    void runMenu() {
        int choice;

        do {
            cout << "\n========== QUAN LY BAI DO XE ==========\n";
            cout << "1. Tao bai do xe moi\n";
            cout << "2. Them xe vao bai do\n";
            cout << "3. Xoa mot bai do xe\n";
            cout << "4. Lay xe ra khoi bai do\n";
            cout << "5. Hien thi danh sach bai do\n";
            cout << "6. Hien thi xe theo bai do\n";
            cout << "7. Liet ke xe theo loai\n";
            cout << "8. Tom tat phi do xe trung binh\n";
            cout << "9. Doc du lieu tu tep\n";
            cout << "10. Luu du lieu va thoat\n";
            cout << "======================================\n";

            try {
                choice = readInt("Nhap lua chon: ");

                switch (choice) {
                    case 1:
                        createLot();
                        break;

                    case 2:
                        addVehicle();
                        break;

                    case 3:
                        deleteLot();
                        break;

                    case 4:
                        removeVehicle();
                        break;

                    case 5:
                        displayAllLots();
                        break;

                    case 6:
                        displayVehiclesByLot();
                        break;

                    case 7:
                        displayVehiclesByType();
                        break;

                    case 8:
                        feeSummary();
                        break;

                    case 9:
                        loadFromFile("ParkingLotInfo.txt");
                        break;

                    case 10:
                        saveToFile("ParkingLotInfo.txt");
                        cout << "Ket thuc chuong trinh!\n";
                        break;

                    default:
                        cout << "Lua chon khong hop le!\n";
                }
            } catch (const exception& e) {
                cout << "[LOI HE THONG]: " << e.what() << "\n";
            }

        } while (choice != 10);
    }
};

int main() {
    SystemInterface system;

    try {
        system.loadFromFile("ParkingLotInfo.txt");
    } catch (const exception& e) {
        cout << "[THONG BAO]: " << e.what() << "\n";
        cout << "He thong se bat dau voi du lieu rong.\n";
    }

    system.runMenu();

    return 0;
}
