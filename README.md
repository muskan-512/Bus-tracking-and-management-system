# 🚌 APRTC Bus Tracking and Management System

A C++ console-based application designed to manage and track bus routes efficiently.  
This project simulates a real-world public transport management system using **file handling and OOP concepts** in C++.

## 📌 Project Overview

The "APRTC Bus Tracking and Management System" is a menu-driven application that allows authorized users to manage bus route data such as Route ID, Bus ID, Driver ID, Conductor ID, Date, and Time.  
The system supports user authentication, role-based access, and persistent data storage using CSV files.

## ✨ Features

### 🔐 User Management
- User registration and login system  
- Credential validation  
- Persistent storage of user data  

### 👥 Role-Based Access
- Depot Manager
  - View all routes
  - Search routes using different parameters
- Office Staff
  - Add new routes
  - Edit existing routes
  - Delete routes

### 🛣️ Route Management
- Create, read, update, and delete (CRUD) bus routes
- Store route details including:
  - Route ID
  - Bus ID
  - Driver ID
  - Conductor ID
  - Date
  - Time

### 🔍 Search Functionality
Routes can be searched using:
- Route ID
- Bus ID
- Driver ID
- Conductor ID
- Date

## 💾 Data Storage

This project uses **CSV files** for persistent storage:
- `user_data.csv` → Stores registered user credentials  
- `routes.csv` → Stores all route details  

Data is loaded when the program starts and saved automatically when changes are made.

## 🛠️ Technologies Used

- C++
- Object-Oriented Programming (OOP)
- STL (map, vector)
- File Handling (fstream)
- CSV-based data storage
- Console-based User Interface

## 🎯 Purpose and Learning Outcome

The APRTC Bus Tracking and Management System was developed as an academic and practical project to simulate a real-world transport management solution. It helps learners understand how large-scale systems can be broken down into manageable modules using C++.
This project is ideal for:
- College mini-projects
- File-handling practice
- OOP concept demonstration
- Interview and resume projects
