// ConsoleApplication3.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <string>
#include "password_manager.h"

int main()
{
    std::cout << "Enter your password: ";

    std::string password;

    std::getline(std::cin, password);

    std::cout << "\nEnter 1 to generate code.\n";

    int option;

    std::string key;

    while (std::cin >> option) {
        if (option == 1) {
            key = GenerateKey();
            break;
        }
    }

    HashPassword(password, key);

    std::cout << "\nYour password has been hashed successfully";

    std::cout << "\nHere is your hashed password: " << password << "\n";

    std::cout << "\nEnter 2 to unhash password.\n";

    while (std::cin >> option) {
        if (option == 2) {
            std::cout << "\nPassword has been unhashed.\n";
            break;
        }
    }

    std::cout << "\nEnter 3 to reveal unhashed password.\n";

    while (std::cin >> option) {
        if (option == 3) {
            UnHashPassword(password, key);
            std::cout << "\nHere is your password: " << password << "\n";
            break;
        }
    }
}

// Запуск программы: CTRL+F5 или меню "Отладка" > "Запуск без отладки"
// Отладка программы: F5 или меню "Отладка" > "Запустить отладку"

// Советы по началу работы 
//   1. В окне обозревателя решений можно добавлять файлы и управлять ими.
//   2. В окне Team Explorer можно подключиться к системе управления версиями.
//   3. В окне "Выходные данные" можно просматривать выходные данные сборки и другие сообщения.
//   4. В окне "Список ошибок" можно просматривать ошибки.
//   5. Последовательно выберите пункты меню "Проект" > "Добавить новый элемент", чтобы создать файлы кода, или "Проект" > "Добавить существующий элемент", чтобы добавить в проект существующие файлы кода.
//   6. Чтобы снова открыть этот проект позже, выберите пункты меню "Файл" > "Открыть" > "Проект" и выберите SLN-файл.
