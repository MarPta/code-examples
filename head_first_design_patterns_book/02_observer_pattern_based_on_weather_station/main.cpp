#include <iostream>
#include <string>
#include <vector>
#include <format>
#include <memory>

// Universal display function
void DisplayText(const std::string& text) {
    std::cout << text << std::endl;
}

// Interfaces
class Observer {
public:
    virtual void Update(float temperature) = 0;
};

class DisplayElement {
public:
    virtual void Display() = 0;
};

// Implementations
class WeatherData {
    std::vector<std::shared_ptr<Observer>> observers;
    float temperature;

    void NotifyObservers() {
        for (auto observer : observers) {
            observer->Update(temperature);
        }
    }

public:
    explicit WeatherData(std::vector<std::shared_ptr<Observer>> observers) : observers(observers) {};

    void SetMeasurements(float newTemperature) {
        temperature = newTemperature;
        NotifyObservers();
    }
};

class CurrentConditionsDisplay : public Observer, public DisplayElement {
    float temperature;
public:
    void Update(float newTemperature) override {
        temperature = newTemperature;
    }
    void Display() override {
        DisplayText(std::format("Displaying current conditions: {} deg.Celsius.", temperature));
    }
};

class StatisticsDisplay : public Observer, public DisplayElement {
    std::vector<float> temperatures;
public:
    void Update(float newTemperature) override {
        temperatures.push_back(newTemperature);
    }
    void Display() override {
        std::string temperaturesText {};
        for (auto& temperature : temperatures) {
            temperaturesText.append(std::format("{}, ", temperature));
        }
        DisplayText(std::format("Displaying statistics: {} deg.Celsius.", temperaturesText));
    }
};

class ForecastDisplay : public Observer, public DisplayElement {
    float temperature;
public:
    void Update(float newTemperature) override {
        temperature = newTemperature;
    }
    void Display() override {
        DisplayText(std::format("Displaying forecast: {} deg.Celsius.", temperature + 1));
    }
};

int main() {
    auto currentConditionsDisplay = std::make_shared<CurrentConditionsDisplay>();
    auto statisticsDisplay = std::make_shared<StatisticsDisplay>();
    auto forecastDisplay = std::make_shared<ForecastDisplay>();

    WeatherData weatherData {{currentConditionsDisplay, statisticsDisplay, forecastDisplay}};

    weatherData.SetMeasurements(0);
    weatherData.SetMeasurements(1);

    currentConditionsDisplay->Display();
    statisticsDisplay->Display();
    forecastDisplay->Display();

    return 0;
}
