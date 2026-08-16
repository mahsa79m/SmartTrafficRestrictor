/**
 * ============================================================================
 * @file        SmartTrafficRestrictor.cpp
 * @author      Mahsa Maleki (GitHub: mahsa79m)
 * @brief       Smart Traffic Restrictor Engine based on IoT Air Quality Sensors
 *
 * @details     This module implements a dynamic linked-list structure to manage
 *              various city zones. It evaluates the Air Quality Index (AQI)
 *              from simulated IoT sensors and applies smart traffic restrictions.
 *              Uses Fluent API, custom colored logging, and traditional C++
 *              namespace nesting.
 * ============================================================================
 */

#include <iostream>
#include <string>
#include <iomanip>
#include <limits>

namespace MahsaEngine {
    namespace IoT {

        /**
         * @brief Utility class for colorful console logging
         */
        class Logger {
        public:
            static void Info(const std::string& msg) {
                std::cout << "\033[1;36m[INFO]\033[0m " << msg << "\n";
            }
            static void Warn(const std::string& msg) {
                std::cout << "\033[1;33m[WARN]\033[0m " << msg << "\n";
            }
            static void Alert(const std::string& msg) {
                std::cout << "\033[1;31m[EMERGENCY]\033[0m " << msg << "\n";
            }
            static void Success(const std::string& msg) {
                std::cout << "\033[1;32m[SUCCESS]\033[0m " << msg << "\n";
            }
            static void Divider() {
                std::cout << "-----------------------------------------------------\n";
            }
        };

        /**
         * @brief Enumeration for Air Quality levels
         */
        enum class AirQualityLevel {
            CLEAN,
            WARNING,
            EMERGENCY
        };

        /**
         * @brief Node class representing a City Zone in the dynamic linked list
         */
        class CityZone {
        private:
            std::string zoneName;
            int aqi; // Air Quality Index
            CityZone* nextZone;

        public:
            CityZone(const std::string& name, int initialAqi)
                : zoneName(name), aqi(initialAqi), nextZone(nullptr) {}

            // Getters
            std::string getName() const { return zoneName; }
            int getAqi() const { return aqi; }
            CityZone* getNext() const { return nextZone; }

            // Setters (Fluent API style for the node itself)
            CityZone* setAqi(int newAqi) {
                aqi = newAqi;
                return this;
            }
            CityZone* setNext(CityZone* nextNode) {
                nextZone = nextNode;
                return this;
            }

            /**
             * @brief Determines the air quality level based on AQI value
             */
            AirQualityLevel getConditionLevel() const {
                if (aqi <= 50) return AirQualityLevel::CLEAN;
                if (aqi <= 150) return AirQualityLevel::WARNING;
                return AirQualityLevel::EMERGENCY;
            }
        };

        /**
         * @brief Manager class for Traffic Restriction Engine
         */
        class TrafficRestrictorEngine {
        private:
            CityZone* head;

        public:
            TrafficRestrictorEngine() : head(nullptr) {}

            ~TrafficRestrictorEngine() {
                CityZone* current = head;
                while (current != nullptr) {
                    CityZone* next = current->getNext();
                    delete current;
                    current = next;
                }
            }

            /**
             * @brief Adds a new zone dynamically (Fluent API)
             */
            TrafficRestrictorEngine& addZone(const std::string& name, int aqi) {
                CityZone* newZone = new CityZone(name, aqi);
                if (!head) {
                    head = newZone;
                }
                else {
                    CityZone* current = head;
                    while (current->getNext() != nullptr) {
                        current = current->getNext();
                    }
                    current->setNext(newZone);
                }
                Logger::Success("Zone added successfully: " + name);
                return *this; // Fluent return
            }

            /**
             * @brief Updates the AQI of a specific zone
             */
            bool updateZoneAqi(const std::string& name, int newAqi) {
                CityZone* current = head;
                while (current != nullptr) {
                    if (current->getName() == name) {
                        current->setAqi(newAqi);
                        Logger::Success("AQI updated for zone: " + name);
                        return true;
                    }
                    current = current->getNext();
                }
                Logger::Warn("Zone not found: " + name);
                return false;
            }

            /**
             * @brief Analyzes all zones and triggers appropriate traffic restrictions
             */
            void evaluateTrafficPolicies() const {
                Logger::Divider();
                Logger::Info("Analyzing City Zones for Traffic Restrictions...");
                Logger::Divider();

                CityZone* current = head;
                if (!current) {
                    Logger::Warn("No zones registered in the system.");
                    return;
                }

                while (current != nullptr) {
                    std::string name = current->getName();
                    int aqi = current->getAqi();
                    AirQualityLevel level = current->getConditionLevel();

                    std::cout << "Zone [" << std::left << std::setw(15) << name << "] | AQI: "
                        << std::setw(4) << aqi << " | Status: ";

                    switch (level) {
                    case AirQualityLevel::CLEAN:
                        std::cout << "\033[1;32mCLEAN\033[0m\n";
                        std::cout << "   -> Action: Traffic normal. No restrictions.\n";
                        break;
                    case AirQualityLevel::WARNING:
                        std::cout << "\033[1;33mWARNING\033[0m\n";
                        std::cout << "   -> Action: Alert signs activated. Heavy vehicles restricted.\n";
                        break;
                    case AirQualityLevel::EMERGENCY:
                        std::cout << "\033[1;31mEMERGENCY\033[0m\n";
                        std::cout << "   -> Action: Odd-Even scheme enforced. General traffic strictly limited!\n";
                        break;
                    }
                    current = current->getNext();
                }
                Logger::Divider();
            }

            /**
             * @brief Generates an overall statistical report
             */
            void generateReport() const {
                int totalZones = 0;
                int sumAqi = 0;
                int maxAqi = -1;
                std::string worstZone = "N/A";

                CityZone* current = head;
                while (current != nullptr) {
                    totalZones++;
                    sumAqi += current->getAqi();
                    if (current->getAqi() > maxAqi) {
                        maxAqi = current->getAqi();
                        worstZone = current->getName();
                    }
                    current = current->getNext();
                }

                Logger::Info("--- City Overall Statistics ---");
                if (totalZones == 0) {
                    std::cout << "No data available.\n";
                    return;
                }

                std::cout << "Total Monitored Zones : " << totalZones << "\n";
                std::cout << "Average City AQI      : " << (sumAqi / totalZones) << "\n";
                std::cout << "Most Polluted Zone    : " << worstZone << " (AQI: " << maxAqi << ")\n";
            }
        };
    }
}

// ============================================================================
// MAIN FUNCTION - INTERACTIVE CLI
// ============================================================================
int main() {
    using namespace MahsaEngine::IoT;

    TrafficRestrictorEngine engine;

    // Pre-loading some data using Fluent API
    Logger::Info("Booting MahsaEngine IoT System...");
    engine.addZone("Downtown", 160)
        .addZone("Suburb", 45)
        .addZone("Industrial", 110);

    int choice = 0;
    while (true) {
        std::cout << "\n=========================================\n";
        std::cout << "  Smart Traffic Restrictor Engine CLI\n";
        std::cout << "=========================================\n";
        std::cout << "1. Add a new City Zone\n";
        std::cout << "2. Update Zone AQI (Sensor Data)\n";
        std::cout << "3. Analyze & Enforce Traffic Policies\n";
        std::cout << "4. Generate Statistical Report\n";
        std::cout << "5. Exit\n";
        std::cout << "Select an option: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            Logger::Warn("Invalid input. Please enter a number.");
            continue;
        }

        if (choice == 5) {
            Logger::Info("Shutting down engine. Goodbye!");
            break;
        }

        std::string zoneName;
        int aqiVal;

        switch (choice) {
        case 1:
            std::cout << "Enter Zone Name: ";
            std::cin >> zoneName;
            std::cout << "Enter current AQI: ";
            std::cin >> aqiVal;
            engine.addZone(zoneName, aqiVal);
            break;
        case 2:
            std::cout << "Enter Zone Name to update: ";
            std::cin >> zoneName;
            std::cout << "Enter new AQI: ";
            std::cin >> aqiVal;
            engine.updateZoneAqi(zoneName, aqiVal);
            break;
        case 3:
            engine.evaluateTrafficPolicies();
            break;
        case 4:
            engine.generateReport();
            break;
        default:
            Logger::Warn("Unknown option selected!");
            break;
        }

        std::cout << "\n\033[1;30mPress Enter to return to menu...\033[0m";
        std::cin.ignore();
        std::cin.get();
        system("cls");
    }

    return 0;
}