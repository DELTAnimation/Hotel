#include <iostream>
#include <memory>
#include <string>
#include <locale.h>
#include <windows.h>
#include <stdlib.h>
#include <vector>

using namespace std;

// ==================== СЛОЙ МОДЕЛИ ДАННЫХ ====================

// Комната
class Room {
public:
    int roomNumber;              // номер комнаты
    string type;                 // "single" - одиночная, "double" - на двоих, "suite" - на компанию
    double basePrice;            // базовая цена
    bool hasAirConditioner;      // наличие кондиционера
    bool hasMiniBar;             // наличие минибара

    Room(int num, const string& t, double price, bool ac, bool minibar)
        : roomNumber(num), type(t), basePrice(price), hasAirConditioner(ac), hasMiniBar(minibar) {
    }
};

// Гость
class Guest {
public:
    int guestId;                 // идентификатор гостя
    string name;                 // имя
    string contactInfo;          // контактная информация
    string passportNumber;       // номер паспорта

    Guest(int id, const string& n, const string& contact, const string& passport)
        : guestId(id), name(n), contactInfo(contact), passportNumber(passport) {
    }
};

// Бронирование
class Booking {
public:
    int bookingId;               // идентификатор бронирования
    int roomNumber;              // номер комнаты
    int guestId;                 // идентификатор гостя
    int checkInDate;             // день заезда от начала года (1-365)
    int checkOutDate;            // день отъезда от начала года (1-365)
    double totalCost;            // стоимость
    bool isPaid;                 // флаг оплаты

    Booking(int id, int roomNum, int guest, int checkIn, int checkOut, double cost, bool paid)
        : bookingId(id), roomNumber(roomNum), guestId(guest), checkInDate(checkIn),
        checkOutDate(checkOut), totalCost(cost), isPaid(paid) {
    }
};

// ==================== СЛОЙ ХРАНЕНИЯ ДАННЫХ ====================

// Простое хранилище комнат
class RoomRepository {
public:
    vector<Room> rooms; // Хранилище комнат

    // Добавление комнаты
    void addRoom(Room r) {
        rooms.push_back(r);
    }

    // поиск комнаты по номеру
    Room* getRoomByNumber(int num) {
        for (int i = 0; i < (int)rooms.size(); i++) {
            if (rooms[i].roomNumber == num) return &rooms[i];
        }
        return NULL;
    }

    // получить список всех комнат
    vector<Room> getAllRooms() {
        return rooms;
    }
};

// Простое хранилище гостей
class GuestRepository {
public:
    vector<Guest> guests; // Хранилище гостей

    // добавление гостя
    void addGuest(Guest g) {
        guests.push_back(g);
    }

    // поиск гостя по айди
    Guest* getGuestById(int id) {
        for (int i = 0; i < (int)guests.size(); i++) {
            if (guests[i].guestId == id) return &guests[i];
        }
        return NULL;
    }

    // поиск всех гостей
    vector<Guest> getAllGuests() {
        return guests;
    }

    // создание нового айди для следующего добавления гостя
    int getNextId() {
        return (int)guests.size() + 1;
    }
};

// Простое хранилище бронирований
class BookingRepository {
public:
    vector<Booking> bookings; // хранилище бронирований

    // добавление нового бронирования
    void addBooking(Booking b) {
        bookings.push_back(b);
    }

    // поиск бронирования по айдм
    Booking* getBookingById(int id) {
        for (int i = 0; i < (int)bookings.size(); i++) {
            if (bookings[i].bookingId == id) return &bookings[i];
        }
        return NULL;
    }

    // поиск всех бронироваания для конмнаты
    vector<Booking> getBookingsByRoom(int roomNum) {
        vector<Booking> result;
        for (int i = 0; i < (int)bookings.size(); i++) {
            if (bookings[i].roomNumber == roomNum) result.push_back(bookings[i]);
        }
        return result;
    }

    // поиск всех бронирований для гостя
    vector<Booking> getBookingsByGuest(int guestId) {
        vector<Booking> result;
        for (int i = 0; i < (int)bookings.size(); i++) {
            if (bookings[i].guestId == guestId) result.push_back(bookings[i]);
        }
        return result;
    }

    // проверка наличия комнаты на определённую дату
    bool isRoomAvailable(int roomNum, int checkIn, int checkOut) {
        for (int i = 0; i < (int)bookings.size(); i++) {
            Booking& b = bookings[i];
            if (b.roomNumber == roomNum) {
                if (checkIn < b.checkOutDate && checkOut > b.checkInDate) {
                    return false; // пересечение дат
                }
            }
        }
        return true;
    }

    // поиск всех комнат на указанную дату
    vector<Room> getAvailableRooms(RoomRepository* roomRepo, int checkIn, int checkOut) {
        vector<Room> allRooms = roomRepo->getAllRooms(); // получение всех комнат
        vector<Room> availableRooms;                     // свободные комнаты

        // Перебираем все комнаты
        for (int i = 0; i < (int)allRooms.size(); i++) {
            if (isRoomAvailable(allRooms[i].roomNumber, checkIn, checkOut)) {
                availableRooms.push_back(allRooms[i]);
            }
        }

        return availableRooms;
    }

    // получить все бронирования
    vector<Booking> getAllBookings() {
        return bookings;
    }

    // создание нового айди для следующего бронирования
    int getNextId() {
        return (int)bookings.size() + 1;
    }
};

// ==================== СЛОЙ БИЗНЕС-ЛОГИКИ ====================
class BookingService {
private:
    RoomRepository* roomRepo;
    GuestRepository* guestRepo;
    BookingRepository* bookingRepo;

    // Подсчёт количества дней между датами
    int countDays(int checkIn, int checkOut) {
        return checkOut - checkIn;
    }

    // Расчёт общей стоимости с учётом дополнительных услуг
    double calculateTotalCost(Room room, int checkIn, int checkOut) {
        int days = countDays(checkIn, checkOut);
        double total = room.basePrice * days;

        // Дополнительные услуги
        if (room.hasAirConditioner) {
            total += room.basePrice * days * 0.10; // +10% за кондиционер
        }
        if (room.hasMiniBar) {
            total += room.basePrice * days * 0.15; // +15% за мини-бар
        }

        return total;
    }

public:
    BookingService(RoomRepository* rr, GuestRepository* gr, BookingRepository* br) {
        roomRepo = rr;
        guestRepo = gr;
        bookingRepo = br;
    }

    // Проверка доступности комнаты на заданные даты
    bool isRoomAvailable(int roomNumber, int checkIn, int checkOut) {
        return bookingRepo->isRoomAvailable(roomNumber, checkIn, checkOut);
    }

    // Создание нового бронирования
    int createBooking(int roomNumber, int guestId, int checkIn, int checkOut) {
        // 1. Проверяем существование комнаты
        Room* room = roomRepo->getRoomByNumber(roomNumber);
        if (room == NULL) {
            cout << "ОШИБКА: Комната с номером " << roomNumber << " не существует!" << endl;
            return -1;
        }

        // 2. Проверяем существование гостя
        Guest* guest = guestRepo->getGuestById(guestId);
        if (guest == NULL) {
            cout << "ОШИБКА: Гость с ID " << guestId << " не существует!" << endl;
            return -2;
        }

        // 3. Проверяем корректность дат
        if (checkIn >= checkOut) {
            cout << "ОШИБКА: Дата заезда должна быть раньше даты выезда!" << endl;
            return -3;
        }

        if (checkIn < 1 || checkIn > 365 || checkOut < 1 || checkOut > 365) {
            cout << "ОШИБКА: Даты должны быть в диапазоне от 1 до 365!" << endl;
            return -4;
        }

        // 4. Проверяем доступность комнаты на эти даты
        if (!bookingRepo->isRoomAvailable(roomNumber, checkIn, checkOut)) {
            cout << "ОШИБКА: Комната " << roomNumber << " уже забронирована на указанные даты!" << endl;
            return -5;
        }

        // 5. Рассчитываем стоимость
        double totalCost = calculateTotalCost(*room, checkIn, checkOut);

        // 6. Создаём бронирование
        int newBookingId = bookingRepo->getNextId();
        Booking newBooking(newBookingId, roomNumber, guestId, checkIn, checkOut, totalCost, false);
        bookingRepo->addBooking(newBooking);

        cout << "УСПЕХ: Бронирование создано! ID: " << newBookingId << endl;
        cout << "Стоимость: " << totalCost << "$" << endl;

        return newBookingId;
    }

    // Отмена бронирования
    bool cancelBooking(int bookingId) {
        // проверка наличия бронирования
        Booking* booking = bookingRepo->getBookingById(bookingId);
        if (booking == NULL) {
            cout << "ОШИБКА: Бронирование с ID " << bookingId << " не найдено!" << endl;
            return false;
        }

        // Удаляем бронирование
        vector<Booking> allBookings = bookingRepo->getAllBookings();
        bookingRepo->bookings.clear();

        for (int i = 0; i < (int)allBookings.size(); i++) {
            if (allBookings[i].bookingId != bookingId) {
                bookingRepo->addBooking(allBookings[i]);
            }
        }

        cout << "УСПЕХ: Бронирование " << bookingId << " отменено!" << endl;
        return true;
    }

    // Поиск всех доступных комнат на указанный период
    vector<Room> getAvailableRooms(int checkIn, int checkOut) {
        return bookingRepo->getAvailableRooms(roomRepo, checkIn, checkOut);
    }
};


// ==================== UI ====================

class ConsoleUI {
private:
    BookingService* service;
    GuestRepository* guestRepo;
    RoomRepository* roomRepo;
    BookingRepository* bookingRepo;

    void clearScreen() {
        system("cls");
    }

    void waitForEnter() {
        cout << "\nНажмите Enter для продолжения...";
        cin.ignore();
        cin.get();
    }

    void showMainMenu() {
        cout << "\n========================================" << endl;
        cout << "        СИСТЕМА УПРАВЛЕНИЯ ОТЕЛЕМ" << endl;
        cout << "========================================" << endl;
        cout << "1. Регистрация нового гостя" << endl;
        cout << "2. Просмотр доступных комнат" << endl;
        cout << "3. Создание нового бронирования" << endl;
        cout << "4. Отмена бронирования" << endl;
        cout << "5. Просмотр всех бронирований" << endl;
        cout << "6. Выход" << endl;
        cout << "========================================" << endl;
        cout << "Выберите пункт: ";
    }

    void registerNewGuest() {
        clearScreen();
        cout << "=== РЕГИСТРАЦИЯ НОВОГО ГОСТЯ ===" << endl;

        string name, contact, passport;
        cout << "Введите имя гостя: ";
        cin.ignore();
        getline(cin, name);
        cout << "Введите контактную информацию (телефон/email): ";
        getline(cin, contact);
        cout << "Введите номер паспорта: ";
        getline(cin, passport);

        int newId = guestRepo->getNextId();
        Guest newGuest(newId, name, contact, passport);
        guestRepo->addGuest(newGuest);

        cout << "\nГОСТЬ УСПЕШНО ЗАРЕГИСТРИРОВАН!" << endl;
        cout << "ID гостя: " << newId << endl;
        cout << "Имя: " << name << endl;
        cout << "Контакт: " << contact << endl;
        cout << "Паспорт: " << passport << endl;

        waitForEnter();
    }

    void showAvailableRooms() {
        clearScreen();
        cout << "=== ПРОСМОТР ДОСТУПНЫХ КОМНАТ ===" << endl;

        int checkIn, checkOut;
        cout << "Введите дату заезда (1-365): ";
        cin >> checkIn;
        cout << "Введите дату выезда (1-365): ";
        cin >> checkOut;

        if (checkIn >= checkOut) {
            cout << "ОШИБКА: Дата заезда должна быть раньше даты выезда!" << endl;
            waitForEnter();
            return;
        }

        vector<Room> available = service->getAvailableRooms(checkIn, checkOut);

        if (available.size() == 0) {
            cout << "\nНет доступных комнат на указанные даты!" << endl;
        }
        else {
            cout << "\n=== ДОСТУПНЫЕ КОМНАТЫ ===" << endl;
            for (int i = 0; i < (int)available.size(); i++) {
                cout << "Комната " << available[i].roomNumber
                    << " | Тип: " << available[i].type
                    << " | Цена: " << available[i].basePrice << "$/день";
                if (available[i].hasAirConditioner) cout << " | кондиционер";
                if (available[i].hasMiniBar) cout << " | мини-бар";
                cout << endl;
            }
        }

        waitForEnter();
    }

    void createNewBooking() {
        clearScreen();
        cout << "=== СОЗДАНИЕ НОВОГО БРОНИРОВАНИЯ ===" << endl;

        int roomNumber, guestId, checkIn, checkOut;

        cout << "Введите номер комнаты: ";
        cin >> roomNumber;
        cout << "Введите ID гостя: ";
        cin >> guestId;
        cout << "Введите дату заезда (1-365): ";
        cin >> checkIn;
        cout << "Введите дату выезда (1-365): ";
        cin >> checkOut;

        int result = service->createBooking(roomNumber, guestId, checkIn, checkOut);

        if (result > 0) {
            cout << "\nБронирование успешно создано!" << endl;
            cout << "ID бронирования: " << result << endl;
        }
        else {
            cout << "\nНе удалось создать бронирование!" << endl;
        }

        waitForEnter();
    }

    void cancelBooking() {
        clearScreen();
        cout << "=== ОТМЕНА БРОНИРОВАНИЯ ===" << endl;

        int bookingId;
        cout << "Введите ID бронирования: ";
        cin >> bookingId;

        if (service->cancelBooking(bookingId)) {
            cout << "\nБронирование успешно отменено!" << endl;
        }
        else {
            cout << "\nНе удалось отменить бронирование!" << endl;
        }

        waitForEnter();
    }

    void showAllBookings() {
        clearScreen();
        cout << "=== ВСЕ БРОНИРОВАНИЯ ===" << endl;

        vector<Booking> allBookings = bookingRepo->getAllBookings();

        if (allBookings.size() == 0) {
            cout << "Нет ни одного бронирования!" << endl;
        }
        else {
            for (int i = 0; i < (int)allBookings.size(); i++) {
                cout << "\n--- Бронирование #" << allBookings[i].bookingId << " ---" << endl;
                cout << "Комната: " << allBookings[i].roomNumber << endl;
                cout << "ID гостя: " << allBookings[i].guestId << endl;
                cout << "Даты: " << allBookings[i].checkInDate << " - " << allBookings[i].checkOutDate << endl;
                cout << "Стоимость: " << allBookings[i].totalCost << "$" << endl;
                cout << "Статус оплаты: " << (allBookings[i].isPaid ? "Оплачено" : "Не оплачено") << endl;
            }
        }

        waitForEnter();
    }

public:
    ConsoleUI(BookingService* s, GuestRepository* gr, RoomRepository* rr, BookingRepository* br) {
        service = s;
        guestRepo = gr;
        roomRepo = rr;
        bookingRepo = br;
    }

    void run() {
        int choice;

        while (true) {
            clearScreen();
            showMainMenu();
            cin >> choice;

            switch (choice) {
            case 1:
                registerNewGuest();
                break;
            case 2:
                showAvailableRooms();
                break;
            case 3:
                createNewBooking();
                break;
            case 4:
                cancelBooking();
                break;
            case 5:
                showAllBookings();
                break;
            case 6:
                clearScreen();
                cout << "До свидания" << endl;
                return;
            default:
                cout << "Неверный выбор! Попробуйте снова." << endl;
                waitForEnter();
            }
        }
    }
};

// ==================== MAIN ====================

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    // Создание репозиториев
    RoomRepository rooms;
    GuestRepository guests;
    BookingRepository bookings;

    // Тестовые комнаты
    rooms.addRoom(Room(101, "single", 100.0, true, false));
    rooms.addRoom(Room(102, "double", 150.0, true, true));
    rooms.addRoom(Room(103, "suite", 250.0, true, true));
    rooms.addRoom(Room(104, "single", 90.0, false, false));
    rooms.addRoom(Room(105, "double", 140.0, true, false));

    // Тестовые гости
    guests.addGuest(Guest(1, "Иван Петров", "+7-999-123-4567", "AB123456"));
    guests.addGuest(Guest(2, "Мария Сидорова", "maria@mail.com", "CD789012"));
    guests.addGuest(Guest(3, "Петр Иванов", "+7-888-765-4321", "EF345678"));

    // Тестовые бронирования
    bookings.addBooking(Booking(1, 101, 1, 10, 15, 500.0, false));
    bookings.addBooking(Booking(2, 102, 2, 20, 25, 750.0, true));


    // Создание сервиса и запуск интерфейса
    BookingService service(&rooms, &guests, &bookings);
    ConsoleUI ui(&service, &guests, &rooms, &bookings);

    ui.run();

    return 0;
}