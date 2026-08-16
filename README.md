# Smart Traffic Restrictor Engine

![C++ Standard](https://img.shields.io/badge/C%2B%2B-14%2F17%2F20-blue.svg)
![Architecture](https://img.shields.io/badge/Architecture-OOP%20%7C%20Dynamic%20List-green.svg)
![Author](https://img.shields.io/badge/Author-Mahsa%20Maleki-orange.svg)

An intelligent **Urban Traffic Control Engine** developed in Modern C++ to monitor, analyze, and enforce environmental traffic policies in real-time. Built with robust memory structures and automated regulatory logic.

---

## Key Features

* **Dynamic Traffic Management:** Implements a custom Linked List structure to efficiently track city zones and their real-time Air Quality Index (AQI).
* **Automated Policy Enforcement:** Automatically triggers regulatory actions (e.g., Odd-Even schemes, heavy-vehicle restrictions) based on pre-defined pollution thresholds.
* **Fluent API & Namespace:** Encapsulated within a modular architecture for scalable traffic policy configuration.
* **ANSI Terminal Interface:** High-fidelity CLI featuring color-coded diagnostic feedback (`EMERGENCY` red, `WARNING` yellow, `CLEAN` green).
* **Statistical Insights:** Built-in engine to calculate city-wide pollution trends and identify high-risk zones instantly.
* **Memory Management:** Designed with strict RAII principles to ensure stable execution and zero memory leaks.

---

## System Architecture

```text
             +-----------------------+
             |   SmartTrafficEngine  |
             +-----------------------+
                         |
        +----------------+----------------+
        |                                 |
+-------------------+           +-------------------+
|  TrafficPolicy    | <-------  |  ZoneData (Node)  |
+-------------------+           +-------------------+
        |                                 |
        |      +-------------------+      |
        +----> |  Linked List Chain| <----+
               +-------------------+
                         |
                         v
             +-----------------------+
             |  CLI Analysis Report  |
             +-----------------------+