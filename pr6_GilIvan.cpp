#include <iostream>
#include <string>
#include <vector>


using EventHandler = void(*)(const std::string&);

struct EventSystem {
    std::vector<EventHandler> handlers;
};

void registerHandler(EventSystem& system, EventHandler handler) {
    if (handler != nullptr) {
        system.handlers.push_back(handler);
        std::cout << "Обработчик зарегистрирован. Всего: "
            << system.handlers.size() << std::endl;
    }
}

void triggerEvent(const EventSystem& system, const std::string& message) {
    std::cout << "Событие: " << message << std::endl;

    for (auto handler : system.handlers) {
        if (handler != nullptr) {
            handler(message);
        }
    }
}

void onUserLogin(const std::string& message) {
    std::cout << "  Пользователь вошел в систему" << std::endl;
}

void onUserLogout(const std::string& message) {
    std::cout << "  Пользователь вышел из системы" << std::endl;
}

void onError(const std::string& message) {
    std::cout << "  Произошла ошибка!" << std::endl;
}


int main() {
    setlocale(LC_ALL, "Russian");
    EventSystem system;

    std::cout << "Создание обработчиков" << std::endl;
    registerHandler(system, onUserLogin);
    registerHandler(system, onUserLogout);
    registerHandler(system, onError);

    std::cout << "\nТестирование уведомлений" << std::endl;

    triggerEvent(system, "Пользователь Spex выполнил вход");
    std::cout << std::endl;

    triggerEvent(system, "Ошибка подключения к базе данных");
    std::cout << std::endl;

    triggerEvent(system, "Пользователь Spex завершил сеанс");
    std::cout << std::endl;

    triggerEvent(system, "Новое сообщение в чате");

}