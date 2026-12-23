#include "Product.h"
#include <algorithm>
#include <stdexcept>
#include <limits>

int Product::nextId = 1;
std::vector<int> Product::activeIds;

Product::Product(int id, const std::string& name, const std::string& manufacturer, double price, int quantity, int packSize)
    : id(id), name(name), manufacturer(manufacturer), price(price), quantity(quantity), packSize(packSize)
{
    if (id <= 0 || name.empty() || manufacturer.empty() || price < 0 || quantity < 0 || packSize <= 0)
        throw std::invalid_argument("Неверные данные товара");
    if (std::find(activeIds.begin(), activeIds.end(), id) != activeIds.end())
        throw std::invalid_argument("Товар с таким ID уже существует");
    activeIds.push_back(id);
    if (id >= nextId) nextId = id + 1;
}
Product::Product(const std::string& name, const std::string& manufacturer, double price, int quantity, int packSize)
    : Product(nextId, name, manufacturer, price, quantity, packSize) {}
Product::Product(const Product& other)
    : id(other.id), name(other.name), manufacturer(other.manufacturer), price(other.price), quantity(other.quantity), packSize(other.packSize)
{ activeIds.push_back(id); }
Product& Product::operator=(const Product& other)
{
    if (this != &other) {
        name = other.name; manufacturer = other.manufacturer; price = other.price;
        quantity = other.quantity; packSize = other.packSize;
        if (id != other.id) {
            activeIds.push_back(other.id);
            auto it = std::find(activeIds.begin(), activeIds.end(), id);
            if (it != activeIds.end()) activeIds.erase(it);
            id = other.id;
        }
    }
    return *this;
}
Product::~Product() {
    auto it = std::find(activeIds.begin(), activeIds.end(), id);
    if (it != activeIds.end()) activeIds.erase(it);
}
int Product::getId() const { return id; }
const std::string& Product::getName() const { return name; }
const std::string& Product::getManufacturer() const { return manufacturer; }
double Product::getPrice() const { return price; }
int Product::getQuantity() const { return quantity; }
int Product::getPackSize() const { return packSize; }
std::string Product::getInfo() const {
    return name + ", производитель: " + manufacturer + ", цена: " + std::to_string(price) + ", остаток: " + std::to_string(quantity);
}
void Product::addQuantity(int amount) {
    if (amount <= 0 || amount > std::numeric_limits<int>::max() - quantity) throw std::invalid_argument("Неверное количество товара");
    quantity += amount;
}
void Product::removeQuantity(int amount) {
    if (amount <= 0) throw std::invalid_argument("Неверное количество товара");
    if (amount > quantity) throw std::runtime_error("Недостаточно товара на складе");
    quantity -= amount;
}
