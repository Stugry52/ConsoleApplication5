// Конструктор - это специальная функция, которая вызывается автоматически при создании объекта

struct Player{
    int hp;
    
    Player(){
        hp = 100;
    }
};

Player player;
// c++ автоматическии вызовет Player() - конструктор

#include <iostream>
using namespace std;

struct Character{
    string name;
    int hp;
    
    Character(const string& name, int hp){  // Конструктор
        this->name = name;
        this->hp = hp;
    }
    
    // Деструктор - спец. функция, которая вызывается автоматически, когда объект уничтожается
    ~Character(){
        // Не принимает параметры, не имеет типа возвращаемого значения и совпадает с именем класса
        cout << "Destroyed: " << name << endl;
    }
};

// Деструктор важен для динамической памяти
// Если объект владеет памятью
// lines = new string[maxLines];
// то он обязательно должен ее освободить
// delete[] lines;
// Деструктор позволит сделать это автоматически

class EventLog{
private: // Закрытая часть класса
    string* lines;
    int capacity;   // макс. кол-во в коде
    int count;      // текущее кол-во
    
public: // Открытая часть кода
    EventLog(int maxLines){   // Конструктор принимает макс. число строк
        lines = new string[maxLines];  // Выделяем память под строки
        capacity = maxLines;
        count = 0;
    }
    
    ~EventLog(){   // Автовызов деконструктора
        delete[] lines;
        lines = nullptr;
        capacity = 0;
        count = 0;
    }
    
    void Add(const string& line){
        if (count < capacity){
            lines[count] = line;   // Кладем строку в свободное место, если оно есть
            count++;
            return;
        }

        for (int i = 0; i < count; i++){
            lines[i] = lines[i + 1];
        }
        lines[capacity - 1] = line;   // Кладем новую строку в конец списка
    }
    
    void Print() const{    // Печатаем лог и не изменяем объект
        cout << "Event Log: " << endl;
        for (int i = 0; i < count; i++){
            cout << "- " << lines[i] << endl;
        }
    }
};

enum class ItemType{
    Weapon,
    Potion,
    QuestionItem
};

struct Item{
    string id;
    string name;
    ItemType type;
    int maxStack;
};

struct InventorySlot{
    bool isEmpty;
    Item item;
    int count;
};

class InventoryBuffer{
private:
    InventorySlot* slots;   // Указатель на массив слотов
    int size;
public:
    InventoryBuffer(int slotCount){
        slots = new InventorySlot[slotCount];    // Выделяем память под слоты
        size = slotCount;                        // Сохраняем размер

        for (int i = 0; i < size; i++){
            slots[i].isEmpty = true;             // Слот по умолчанию пустой
            slots[i].count = 0;
        }
    }
    
    ~InventoryBuffer(){
        delete[] slots;
        slots = nullptr;
        size = 0;
    }
    
    InventorySlot* GetSlot(int index){    // Получаем указатель на слот
        if (index < 0 || index >= size){  // Проверка границы
            return nullptr;
        }
        
        return &slots[index];             // Возвращаем адрес нужного слота
    }
    
    void PutItem(int index, const Item& item, int count){
        InventorySlot* slot = GetSlot(index);    // Получаем указатель на слот
        if (slot == nullptr){
            cout << "Invalid slot index: " << index << endl;
        }
        
        slot->isEmpty = false;     // Занимаем слот
        slot->item = item;         // Копируем предмет
        slot->count = count;
    }
    
    void Print() const{
        for (int i = 0; i < size; i++){
            cout << "Slot " << i << ": " << endl;
            
            if (slots[i].isEmpty){
                cout << "Empty" << endl;
            } else{
                cout << slots[i].item.name << " x" << slots[i].count << endl;
            }
        }
    }
};




struct DamageRecord{
    string attackerName;
    string targetName;
    int damage;
};


class DamageHistory{
private:
    DamageRecord* records;
    int capacity;
    int count;
    
public:
    DamageHistory(int capacity){
        records = new DamageRecord[capacity];
        this->capacity = capacity;
        count = 0;
    }
    
    ~DamageHistory(){
        delete[] records;
        records = nullptr;
        count = 0;
        capacity = 0;
    }
    
    void Add(const string& attacker, const string& target, int damage){
        if (damage <= 0) damage = 0;
        
        if (count < capacity){
            records[count] = 
        }
    }
};








int main(){
    Item potion {"potion_heal", "Healing potion", ItemType::Potion, 6};
    
    InventoryBuffer inventory(9);
    
    inventory.PutItem(0, potion, 3);
    
    inventory.Print();
    
    return 0;
}








































