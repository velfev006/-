#include <iostream>
#include <memory>
#include <string>
#include <vector>

using namespace std;

// Цель пользователя
enum class Goal {
    LoseWeight, // похудение
    Maintain,   // поддержание формы
    GainMass    // набор массы
};

class Trainer; // опережающее объявление (User и Trainer ссылаются друг на друга)

// ===================== Продукты и состав блюда =====================

// Продукт из справочника: значения на 100 г
class Product {
    string name;
    double calories100;
    double protein100;
    double fat100;
    double carbs100;

public:
    Product(const string &name, double calories100, double protein100,
            double fat100, double carbs100)
        : name(name), calories100(calories100), protein100(protein100),
          fat100(fat100), carbs100(carbs100) {
    }

    const string &getName() const { return name; }
    double getCalories100() const { return calories100; }
    double getProtein100() const { return protein100; }
    double getFat100() const { return fat100; }
    double getCarbs100() const { return carbs100; }
};

// Класс-ассоциация между Meal и Product: связь «многие ко многим»
// с собственным атрибутом (масса порции продукта в блюде)
class MealItem {
    const Product *product; // ассоциация: продукт существует независимо от блюда
    double grams;

public:
    MealItem(const Product &product, double grams) : product(&product), grams(grams) {
    }

    const Product &getProduct() const { return *product; }
    double getGrams() const { return grams; }

    double getCalories() const { return product->getCalories100() * grams / 100.0; }
    double getProtein() const { return product->getProtein100() * grams / 100.0; }
    double getFat() const { return product->getFat100() * grams / 100.0; }
    double getCarbs() const { return product->getCarbs100() * grams / 100.0; }
};

// ===================== Иерархия записей =====================

// Базовая запись трекера (абстрактный класс)
class Record {
protected:
    int day;

public:
    explicit Record(int day) : day(day) {
    }

    virtual ~Record() {
    }

    int getDay() const { return day; }

    virtual double energyIn() const { return 0; }
    virtual double energyOut() const { return 0; }

    virtual string describe() const = 0;
};

// Приём пищи: состоит из позиций MealItem (композиция), каждая из которых
// ссылается на продукт (ассоциация)
class Meal : public Record {
    string name;
    vector<MealItem> items;

public:
    Meal(int day, const string &name) : Record(day), name(name) {
    }

    void addItem(const Product &product, double grams) {
        items.push_back(MealItem(product, grams));
    }

    double energyIn() const override {
        double sum = 0;
        for (const MealItem &i: items) sum += i.getCalories();
        return sum;
    }

    double getProtein() const {
        double sum = 0;
        for (const MealItem &i: items) sum += i.getProtein();
        return sum;
    }

    double getFat() const {
        double sum = 0;
        for (const MealItem &i: items) sum += i.getFat();
        return sum;
    }

    double getCarbs() const {
        double sum = 0;
        for (const MealItem &i: items) sum += i.getCarbs();
        return sum;
    }

    string describe() const override {
        string s = "Приём пищи: " + name + " (";
        for (size_t k = 0; k < items.size(); ++k) {
            if (k) s += ", ";
            s += items[k].getProduct().getName() + " " + to_string((int) items[k].getGrams()) + " г";
        }
        return s + "), " + to_string((int) energyIn()) + " ккал";
    }
};

class Workout : public Record {
protected:
    double calories;
    int duration; // мин

public:
    Workout(int day, double calories, int duration)
        : Record(day), calories(calories), duration(duration) {
    }

    double energyOut() const override { return calories; }
    int getDuration() const { return duration; }
};

class CardioWorkout : public Workout {
    double distance; // км
    int avgPulse;    // уд/мин

public:
    CardioWorkout(int day, double calories, int duration, double distance, int avgPulse)
        : Workout(day, calories, duration), distance(distance), avgPulse(avgPulse) {
    }

    string describe() const override {
        return "Кардио: " + to_string(duration) + " мин, " + to_string((int) distance) +
               " км, пульс " + to_string(avgPulse);
    }
};

class StrengthWorkout : public Workout {
    int exercises;
    double totalWeight; // кг

public:
    StrengthWorkout(int day, double calories, int duration, int exercises, double totalWeight)
        : Workout(day, calories, duration), exercises(exercises), totalWeight(totalWeight) {
    }

    string describe() const override {
        return "Силовая: " + to_string(duration) + " мин, упражнений " +
               to_string(exercises) + ", тоннаж " + to_string((int) totalWeight) + " кг";
    }
};

class SleepRecord : public Record {
    double hours;
    int quality; // 1..5

public:
    SleepRecord(int day, double hours, int quality)
        : Record(day), hours(hours), quality(quality) {
    }

    double getHours() const { return hours; }

    string describe() const override {
        return "Сон: " + to_string((int) hours) + " ч, качество " + to_string(quality) + "/5";
    }
};

class WaterRecord : public Record {
    double volume; // мл

public:
    WaterRecord(int day, double volume) : Record(day), volume(volume) {
    }

    double getVolume() const { return volume; }

    string describe() const override {
        return "Вода: " + to_string((int) volume) + " мл";
    }
};

class HealthMetric : public Record {
public:
    explicit HealthMetric(int day) : Record(day) {
    }

    virtual bool isNormal() const = 0;
};

class PulseMeasurement : public HealthMetric {
    int bpm;

public:
    PulseMeasurement(int day, int bpm) : HealthMetric(day), bpm(bpm) {
    }

    bool isNormal() const override { return bpm >= 60 && bpm <= 100; }

    string describe() const override {
        return "Пульс в покое: " + to_string(bpm) + " уд/мин";
    }
};

class BloodPressure : public HealthMetric {
    int systolic;
    int diastolic;

public:
    BloodPressure(int day, int systolic, int diastolic)
        : HealthMetric(day), systolic(systolic), diastolic(diastolic) {
    }

    bool isNormal() const override {
        return systolic >= 90 && systolic < 130 && diastolic >= 60 && diastolic < 85;
    }

    string describe() const override {
        return "Давление: " + to_string(systolic) + "/" + to_string(diastolic);
    }
};

// ===================== Иерархия людей =====================

class Person {
protected:
    string name;
    bool male;
    int age;
    double height; // см
    double weight; // кг

public:
    Person(const string &name, bool male, int age, double height, double weight)
        : name(name), male(male), age(age), height(height), weight(weight) {
    }

    virtual ~Person() {
    }

    const string &getName() const { return name; }
    double getWeight() const { return weight; }

    double calculateBMR() const {
        return 10 * weight + 6.25 * height - 5 * age + (male ? 5 : -161);
    }

    double calculateBMI() const {
        double m = height / 100.0;
        return weight / (m * m);
    }
};

// Пользователь трекера: владеет записями (композиция),
// может быть связан с тренером (ассоциация 0..1)
class User : public Person {
    double activity;
    Goal goal;
    vector<unique_ptr<Record>> records;
    Trainer *trainer = nullptr;

public:
    User(const string &name, bool male, int age, double height, double weight,
         double activity, Goal goal)
        : Person(name, male, age, height, weight), activity(activity), goal(goal) {
    }

    void addRecord(unique_ptr<Record> record) { records.push_back(move(record)); }

    const vector<unique_ptr<Record>> &getRecords() const { return records; }

    template<class T>
    vector<const T *> getRecordsOfType() const {
        vector<const T *> result;
        for (const auto &r: records) {
            if (const T *p = dynamic_cast<const T *>(r.get())) result.push_back(p);
        }
        return result;
    }

    void setTrainer(Trainer *t) { trainer = t; }
    Trainer *getTrainer() const { return trainer; }

    double calculateDailyNorm() const { return calculateBMR() * activity; }

    double targetBalance() const {
        switch (goal) {
            case Goal::LoseWeight: return -500;
            case Goal::GainMass: return 300;
            default: return 0;
        }
    }

    double getCaloriesIn(int d) const {
        double sum = 0;
        for (const auto &r: records) {
            if (r->getDay() == d) sum += r->energyIn();
        }
        return sum;
    }

    double getCaloriesWorkout(int d) const {
        double sum = 0;
        for (const auto &r: records) {
            if (r->getDay() == d) sum += r->energyOut();
        }
        return sum;
    }
};

// ===================== Трекер =====================

class Tracker {
    const User &user; // ассоциация с пользователем
    double threshold;

public:
    Tracker(const User &user, double threshold) : user(user), threshold(threshold) {
    }

    vector<double> calculateDailyBalances(int days) const {
        vector<double> result;
        for (int d = 1; d <= days; ++d) {
            double expense = user.calculateDailyNorm() + user.getCaloriesWorkout(d);
            result.push_back(user.getCaloriesIn(d) - expense);
        }
        return result;
    }

    vector<double> calculateAccumulated(int days) const {
        vector<double> result;
        double s = 0;
        for (double dt: calculateDailyBalances(days)) {
            s += dt;
            result.push_back(s);
        }
        return result;
    }

    double estimateWeightChange(int days) const {
        vector<double> acc = calculateAccumulated(days);
        return acc.empty() ? 0 : acc.back() / 7700.0;
    }

    vector<int> findWarningDays(int days) const {
        vector<int> result;
        vector<double> daily = calculateDailyBalances(days);
        for (int i = 0; i < (int) daily.size(); ++i) {
            double deviation = daily[i] - user.targetBalance();
            if (deviation > threshold || deviation < -threshold) result.push_back(i + 1);
        }
        return result;
    }

    double averageSleep(int days) const {
        double sum = 0;
        int count = 0;
        for (const SleepRecord *s: user.getRecordsOfType<SleepRecord>()) {
            if (s->getDay() >= 1 && s->getDay() <= days) {
                sum += s->getHours();
                ++count;
            }
        }
        return count ? sum / count : 0;
    }

    bool isWaterNormReached(int d) const {
        double sum = 0;
        for (const WaterRecord *w: user.getRecordsOfType<WaterRecord>()) {
            if (w->getDay() == d) sum += w->getVolume();
        }
        return sum >= 30 * user.getWeight();
    }

    vector<const HealthMetric *> findAbnormalMetrics() const {
        vector<const HealthMetric *> result;
        for (const HealthMetric *m: user.getRecordsOfType<HealthMetric>()) {
            if (!m->isNormal()) result.push_back(m);
        }
        return result;
    }
};

// ===================== Тренер =====================

// Тренер (наследник Person) ведёт нескольких пользователей.
// Двусторонняя ассоциация 1 — 0..*: тренер знает клиентов, клиент знает тренера.
// Тренер не владеет пользователями, они существуют независимо.
class Trainer : public Person {
    string specialization;
    vector<User *> clients;

public:
    Trainer(const string &name, bool male, int age, double height, double weight,
            const string &specialization)
        : Person(name, male, age, height, weight), specialization(specialization) {
    }

    const string &getSpecialization() const { return specialization; }
    const vector<User *> &getClients() const { return clients; }

    // Устанавливает связь с обеих сторон
    void assignClient(User &user) {
        clients.push_back(&user);
        user.setTrainer(this);
    }

    // Клиенты, у которых за период есть отклонения от цели
    vector<const User *> findClientsWithWarnings(int days, double threshold) const {
        vector<const User *> result;
        for (const User *u: clients) {
            if (!Tracker(*u, threshold).findWarningDays(days).empty()) result.push_back(u);
        }
        return result;
    }

    void printReport(int days, double threshold) const {
        cout << "Отчёт тренера " << name << " (" << specialization << "):" << endl;
        for (const User *u: clients) {
            Tracker t(*u, threshold);
            cout << "  " << u->getName() << ": ΔM = " << t.estimateWeightChange(days)
                 << " кг, дней с отклонением: " << t.findWarningDays(days).size()
                 << ", средний сон " << t.averageSleep(days) << " ч" << endl;
        }
    }
};

int main() {
    // Справочник продуктов (существует независимо от блюд)
    Product oats("Овсянка", 350, 12, 6, 60);
    Product banana("Банан", 90, 1.5, 0.3, 21);
    Product chicken("Курица", 165, 31, 3.6, 0);
    Product rice("Рис", 130, 2.7, 0.3, 28);
    Product pizza("Пицца", 270, 11, 12, 33);
    Product burger("Бургер", 295, 17, 14, 24);

    User anna("Анна", false, 20, 168, 60, 1.55, Goal::LoseWeight);
    User ivan("Иван", true, 22, 182, 80, 1.375, Goal::GainMass);

    // День 1 (Анна)
    auto breakfast = make_unique<Meal>(1, "Завтрак");
    breakfast->addItem(oats, 80);
    breakfast->addItem(banana, 120);
    anna.addRecord(move(breakfast));

    auto lunch = make_unique<Meal>(1, "Обед");
    lunch->addItem(chicken, 200);
    lunch->addItem(rice, 250);
    anna.addRecord(move(lunch));

    anna.addRecord(make_unique<CardioWorkout>(1, 350, 40, 6, 145));
    anna.addRecord(make_unique<SleepRecord>(1, 7.5, 4));
    anna.addRecord(make_unique<WaterRecord>(1, 1900));
    anna.addRecord(make_unique<PulseMeasurement>(1, 68));

    // День 2 (Анна)
    auto fastfood = make_unique<Meal>(2, "Фастфуд");
    fastfood->addItem(burger, 350);
    fastfood->addItem(pizza, 400);
    anna.addRecord(move(fastfood));
    anna.addRecord(make_unique<StrengthWorkout>(2, 250, 50, 6, 3200));
    anna.addRecord(make_unique<SleepRecord>(2, 5.5, 2));
    anna.addRecord(make_unique<WaterRecord>(2, 900));
    anna.addRecord(make_unique<BloodPressure>(2, 138, 88));

    // Дни 1–2 (Иван)
    for (int d = 1; d <= 2; ++d) {
        auto m = make_unique<Meal>(d, "Плотный обед");
        m->addItem(chicken, 300);
        m->addItem(rice, 400);
        m->addItem(oats, 150);
        ivan.addRecord(move(m));
        ivan.addRecord(make_unique<StrengthWorkout>(d, 400, 60, 8, 5000));
        ivan.addRecord(make_unique<SleepRecord>(d, 8, 4));
    }

    // Связь «тренер — пользователи»
    Trainer coach("Олег Петров", true, 35, 185, 85, "силовые тренировки");
    coach.assignClient(anna);
    coach.assignClient(ivan);

    const int days = 2;

    cout << "Журнал Анны:" << endl;
    for (const auto &r: anna.getRecords()) {
        cout << "  День " << r->getDay() << ": " << r->describe() << endl;
    }

    Tracker tracker(anna, 400);
    vector<double> daily = tracker.calculateDailyBalances(days);
    cout << "\nБаланс Анны:" << endl;
    for (int i = 0; i < days; ++i) cout << "  День " << i + 1 << ": D = " << daily[i] << endl;

    cout << "\nТренер Анны: " << anna.getTrainer()->getName() << endl;
    cout << "Клиентов у тренера: " << coach.getClients().size() << endl << endl;

    coach.printReport(days, 400);

    cout << "\nКлиенты с отклонениями от цели:";
    for (const User *u: coach.findClientsWithWarnings(days, 400)) cout << " " << u->getName();
    cout << endl;

    return 0;
}
