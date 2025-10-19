RNS Healthcare - Hospital Management System
========================================

A modern and user-friendly hospital management system built with Flask, featuring a beautiful glass-morphism UI design.

Table of Contents
----------------
1. Features
2. Prerequisites
3. Installation
4. Configuration
5. Running the Application
6. User Roles
7. Directory Structure
8. Technologies Used
9. Contact Information

1. Features
----------
- User Authentication (Login/Register)
- Role-based Access Control (Admin/Doctor/Patient)
- Patient Appointment Booking System
- Doctor Management
- Patient Records Management
- Beautiful Glass-morphism UI Design
- Responsive Layout
- Real-time Booking Updates
- Department-wise Doctor Listing
- Search Functionality
- Background Image Switcher
- Form Validation
- Flash Messages for User Feedback

2. Prerequisites
--------------
- Python 3.8 or higher
- Flask
- SQLAlchemy
- MySQL/SQLite
- Web Browser (Chrome/Firefox/Safari)
- Internet Connection (for CDN resources)

3. Installation
-------------
1. Clone the repository or extract the project files
2. Create a virtual environment:
   python -m venv venv

3. Activate the virtual environment:
   - Windows: venv\Scripts\activate
   - Linux/Mac: source venv/bin/activate

4. Install required packages:
   pip install -r requirements.txt

5. Initialize the database:
   python migrate.py

4. Configuration
--------------
1. Database Configuration:
   - Open main.py
   - Modify the SQLALCHEMY_DATABASE_URI according to your database setup

2. Email Configuration (Optional):
   - Uncomment the email configuration section in main.py
   - Add your email credentials

5. Running the Application
------------------------
1. Activate the virtual environment (if not already activated)
2. Run the application:
   python main.py
3. Access the application:
   http://localhost:5000

6. User Roles
------------
1. Admin:
   - Manage doctors
   - View all bookings
   - Access system settings

2. Doctor:
   - View assigned appointments
   - Update patient records
   - View patient history

3. Patient:
   - Book appointments
   - View booking history
   - Update profile

7. Directory Structure
--------------------
PROJECT/
├── static/
│   ├── css/
│   ├── js/
│   └── images/
├── templates/
│   ├── base.html
│   ├── index.html
│   ├── login.html
│   ├── patient.html
│   └── ...
├── main.py
├── migrate.py
├── requirements.txt
└── README.txt

8. Technologies Used
------------------
- Backend:
  * Flask (Python Web Framework)
  * SQLAlchemy (ORM)
  * Flask-Login (Authentication)

- Frontend:
  * HTML5
  * CSS3
  * JavaScript
  * Bootstrap 4
  * Font Awesome Icons

- Database:
  * MySQL/SQLite

9. Contact Information
--------------------
RNS Healthcare Team
RNS Institute of Technology, Bengaluru
Email: rns.hms.team@gmail.com
Phone: +91 80 2861 3711
Location: Bengaluru – 560098

Social Media:
- LinkedIn
- Instagram
- Facebook
- WhatsApp

Note: This project was developed by the RNS A Team from RNS Institute of Technology, Bengaluru.

© 2025 RNS Healthcare. All rights reserved. 