#include "Warehouse.h"

#include <functional>
#include <iostream>
#include <memory>
#include <utility>
#include <vector>
#ifdef _WIN32
#include <windows.h>
#endif

/**
 * @brief Работа системы складского учёта
 * @return 0 при успешном завершении программы
 */
int main()
{
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    Warehouse warehouse("Центральный склад");
    warehouse.addProduct(Product(1, "Сахар", "Сахарный завод", 80, 100, 10));
    warehouse.addProduct(Product(2, "Мука", "Мельница", 60, 80, 5));
    warehouse.addProduct(Product(3, "Масло", "Молочный завод", 150, 30, 6));

    warehouse.addStore(std::make_unique<Store>(1, "Магазин Продукты", 5, "ул. Ленина, 10"));
    warehouse.addStore(std::make_unique<Store>(2, "Магазин Рядом", 0, "ул. Мира, 5"));
    warehouse.addWholesaleClient(std::make_unique<WholesaleClient>(3, "ОптТорг", 10, "Иван Петров"));

    const std::vector<std::reference_wrapper<const Client>> clients =
    {
        std::cref(warehouse.getStore(1)), std::cref(warehouse.getStore(2)),
        std::cref(warehouse.getWholesaleClient(3))
    };

    std::cout << "Клиенты склада:\n";
    for (const Client& client : clients)
    {
        std::cout << client.getInfo() << '\n';
    }

    warehouse.makeStoreOrder(1, 1, 2, "2026-10-20");
    warehouse.makeStoreOrder(1, 2, 3, "2026-10-21");
    warehouse.makeWholesaleSale(3, 1, 12, "2026-10-22");
    warehouse.receiveProduct(2, 20);

    std::cout << "\n1. Ассортимент на складе:\n";
    for (const Product& product : warehouse.getAvailableProducts())
    {
        std::cout << product.getInfo() << '\n';
    }

    std::cout << "\n2. Ассортимент, заказанный магазином Продукты:\n";
    for (const Product& product : warehouse.getOrderedProductsForStore(1))
    {
        std::cout << product.getName() << '\n';
    }

    std::cout << "\n3. Продажи за 20.10.2026 - 21.10.2026:\n";
    for (const Sale& sale : warehouse.getSalesBetween("2026-10-20", "2026-10-21"))
    {
        std::cout << sale.getInfo() << '\n';
    }

    std::cout << "\n4. Клиенты со скидкой:\n";
    for (const std::string& info : warehouse.getClientsWithDiscount())
    {
        std::cout << info << '\n';
    }
    std::cout << "\n5. Автоматическое присвоение ID:\n";
    
    auto newStore = std::make_unique<Store>("Магазин Новый", 5, "ул. Складская, 7");
    auto newBuyer = std::make_unique<WholesaleClient>("Новый оптовик", 10, "Пётр Смирнов");
    const Product newProduct("Гречка", "Крупяной завод", 90, 40, 5);
    
    const int newStoreId = warehouse.addStore(std::move(newStore));
    const int newBuyerId = warehouse.addWholesaleClient(std::move(newBuyer));
    warehouse.addProduct(newProduct);
    
    std::cout << "ID нового магазина: " << newStoreId << '\n';
    std::cout << "ID нового оптовика: " << newBuyerId << '\n';
    std::cout << "ID нового товара: " << newProduct.getId() << '\n';
    
    auto sameStore = std::make_unique<Store>("Магазин Новый", 5, "ул. Складская, 7");
    const int existingStoreId = warehouse.addStore(std::move(sameStore));
    
    std::cout << "Повторная регистрация магазина, ID в системе: "
              << existingStoreId << '\n';
    return 0;
}
