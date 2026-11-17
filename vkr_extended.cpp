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

    // Энергия, полученная с пищей (по умолчанию запись её не даёт)
    virtual double energyIn() const { return 0; }

    // Энергия, потраченная на тренировках (по умолчанию запись её не тратит)
    virtual double energyOut() const { return 0; }

    virtual string describe() const = 0;
};

// ---- Питание ----

class Meal : public Record {
    string name;
    double calories;
    double weight;  // масса порции, г
    double protein; // белки, г
    double fat;     // жиры, г
    double carbs;   // углеводы, г

public:
    Meal(int day, const string &name, double calories, double weight,
         double protein, double fat, double carbs)
        : Record(day), name(name), calories(calories), weight(weight),
          protein(protein), fat(fat), carbs(carbs) {
    }

    double energyIn() const override { return calories; }

    string describe() const override {
        return "Приём пищи: " + name + ", " + to_string((int) calories) + " ккал";
    }
};

// ---- Тренировки ----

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

// Кардио: бег, плавание, велосипед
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

// Силовая: упражнения с отягощением
class StrengthWorkout : public Workout {
    int exercises;       // количество упражнений
    double totalWeight;  // суммарный поднятый вес, кг

public:
    StrengthWorkout(int day, double calories, int duration, int exercises, double totalWeight)
        : Workout(day, calories, duration), exercises(exercises), totalWeight(totalWeight) {
    }

    string describe() const override {
        return "Силовая: " + to_string(duration) + " мин, упражнений " +
               to_string(exercises) + ", тоннаж " + to_string((int) totalWeight) + " кг";
    }
};

// ---- Сон и вода ----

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

// ---- Медицинские показатели ----

class HealthMetric : public Record {
public:
    explicit HealthMetric(int day) : Record(day) {
    }

    // Входит ли показатель в нормальный диапазон
    virtual bool isNormal() const = 0;
};

class PulseMeasurement : public HealthMetric {
    int bpm; // пульс в покое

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

// Человек: общие антропометрические данные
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

    // BMR = 10·m + 6,25·h − 5·a + s
    double calculateBMR() const {
        return 10 * weight + 6.25 * height - 5 * age + (male ? 5 : -161);
    }

    // Индекс массы тела
    double calculateBMI() const {
        double m = height / 100.0;
        return weight / (m * m);
    }
};

// Пользователь трекера: владеет записями (композиция)
class User : public Person {
    double activity; // коэффициент K (1,2 – 1,9)
    Goal goal;
    vector<unique_ptr<Record>> records;

public:
    User(const string &name, bool male, int age, double height, double weight,
         double activity, Goal goal)
        : Person(name, male, age, height, weight), activity(activity), goal(goal) {
    }

    void addRecord(unique_ptr<Record> record) { records.push_back(move(record)); }

    const vector<unique_ptr<Record>> &getRecords() const { return records; }

    // Все записи заданного типа (Meal, SleepRecord, HealthMetric и т.д.)
    template<class T>
    vector<const T *> getRecordsOfType() const {
        vector<const T *> result;
        for (const auto &r: records) {
            if (const T *p = dynamic_cast<const T *>(r.get())) result.push_back(p);
        }
        return result;
    }

    // Суточная норма: BMR · K
    double calculateDailyNorm() const { return calculateBMR() * activity; }

    // Целевой суточный баланс, ккал
    double targetBalance() const {
        switch (goal) {
            case Goal::LoseWeight: return -500;
            case Goal::GainMass: return 300;
            default: return 0;
        }
    }

    // C(t)
    double getCaloriesIn(int d) const {
        double sum = 0;
        for (const auto &r: records) {
            if (r->getDay() == d) sum += r->energyIn();
        }
        return sum;
    }

    // W(t)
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
    double threshold; // допустимое отклонение от цели, ккал

public:
    Tracker(const User &user, double threshold) : user(user), threshold(threshold) {
    }

    // D(t) = C(t) − (BMR·K + W(t))
    vector<double> calculateDailyBalances(int days) const {
        vector<double> result;
        for (int d = 1; d <= days; ++d) {
            double expense = user.calculateDailyNorm() + user.getCaloriesWorkout(d);
            result.push_back(user.getCaloriesIn(d) - expense);
        }
        return result;
    }

    // S(t) = S(t−1) + D(t)
    vector<double> calculateAccumulated(int days) const {
        vector<double> result;
        double s = 0;
        for (double dt: calculateDailyBalances(days)) {
            s += dt;
            result.push_back(s);
        }
        return result;
    }

    // ΔM ≈ S / 7700
    double estimateWeightChange(int days) const {
        vector<double> acc = calculateAccumulated(days);
        return acc.empty() ? 0 : acc.back() / 7700.0;
    }

    // Дни, в которых баланс отклонился от цели больше порога
    vector<int> findWarningDays(int days) const {
        vector<int> result;
        vector<double> daily = calculateDailyBalances(days);
        for (int i = 0; i < (int) daily.size(); ++i) {
            double deviation = daily[i] - user.targetBalance();
            if (deviation > threshold || deviation < -threshold) result.push_back(i + 1);
        }
        return result;
    }

    // Средняя продолжительность сна за период, ч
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

    // Выполнена ли норма воды за день (30 мл на 1 кг массы)
    bool isWaterNormReached(int d) const {
        double sum = 0;
        for (const WaterRecord *w: user.getRecordsOfType<WaterRecord>()) {
            if (w->getDay() == d) sum += w->getVolume();
        }
        return sum >= 30 * user.getWeight();
    }

    // Показатели здоровья вне нормы
    vector<const HealthMetric *> findAbnormalMetrics() const {
        vector<const HealthMetric *> result;
        for (const HealthMetric *m: user.getRecordsOfType<HealthMetric>()) {
            if (!m->isNormal()) result.push_back(m);
        }
        return result;
    }
};

int main() {
    User user("Анна", false, 20, 168, 60, 1.55, Goal::LoseWeight);

    // День 1
    user.addRecord(make_unique<Meal>(1, "Овсянка с бананом", 450, 300, 12, 8, 80));
    user.addRecord(make_unique<Meal>(1, "Обед", 700, 400, 35, 20, 85));
    user.addRecord(make_unique<Meal>(1, "Ужин", 500, 350, 30, 15, 50));
    user.addRecord(make_unique<CardioWorkout>(1, 350, 40, 6, 145));
    user.addRecord(make_unique<SleepRecord>(1, 7.5, 4));
    user.addRecord(make_unique<WaterRecord>(1, 1900));
    user.addRecord(make_unique<PulseMeasurement>(1, 68));

    // День 2
    user.addRecord(make_unique<Meal>(2, "Фастфуд", 1200, 600, 40, 60, 110));
    user.addRecord(make_unique<Meal>(2, "Пицца", 900, 400, 35, 40, 90));
    user.addRecord(make_unique<StrengthWorkout>(2, 250, 50, 6, 3200));
    user.addRecord(make_unique<SleepRecord>(2, 5.5, 2));
    user.addRecord(make_unique<WaterRecord>(2, 900));
    user.addRecord(make_unique<BloodPressure>(2, 138, 88));

    // День 3
    user.addRecord(make_unique<Meal>(3, "Сбалансированный день", 1400, 1200, 80, 45, 170));
    user.addRecord(make_unique<CardioWorkout>(3, 300, 45, 1, 130));
    user.addRecord(make_unique<SleepRecord>(3, 8, 5));
    user.addRecord(make_unique<WaterRecord>(3, 2000));

    const int days = 3;
    Tracker tracker(user, 400);

    cout << "Пользователь: " << user.getName() << ", ИМТ = " << user.calculateBMI() << endl;
    cout << "Основной обмен: " << user.calculateBMR() << " ккал" << endl;
    cout << "Суточная норма: " << user.calculateDailyNorm() << " ккал" << endl;

    cout << "\nЖурнал записей:" << endl;
    for (const auto &r: user.getRecords()) {
        cout << "  День " << r->getDay() << ": " << r->describe() << endl;
    }

    vector<double> daily = tracker.calculateDailyBalances(days);
    vector<double> acc = tracker.calculateAccumulated(days);
    cout << "\nЭнергетический баланс:" << endl;
    for (int i = 0; i < days; ++i) {
        cout << "  День " << i + 1 << ": D = " << daily[i] << ", S = " << acc[i] << endl;
    }
    cout << "Ожидаемое изменение массы: " << tracker.estimateWeightChange(days) << " кг" << endl;

    cout << "Дни с отклонением от цели:";
    for (int d: tracker.findWarningDays(days)) cout << " " << d;
    cout << endl;

    cout << "\nСредний сон: " << tracker.averageSleep(days) << " ч" << endl;
    for (int d = 1; d <= days; ++d) {
        cout << "Норма воды, день " << d << ": "
             << (tracker.isWaterNormReached(d) ? "выполнена" : "не выполнена") << endl;
    }

    cout << "Показатели вне нормы:" << endl;
    for (const HealthMetric *m: tracker.findAbnormalMetrics()) {
        cout << "  День " << m->getDay() << ": " << m->describe() << endl;
    }

    return 0;
}
