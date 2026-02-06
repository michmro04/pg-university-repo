# 🐾 Veterinary Clinic Management System (SQL)

A relational database project designed to manage a veterinary clinic's operations, including visits, prescriptions, payments, and medical history. The project focuses on data integrity, normalization, and complex querying using **T-SQL (Microsoft SQL Server)**.

## 🗄️ Database Architecture
* **Entity-Relationship Diagram (ERD)**: Designed to handle Many-to-Many relationships (e.g., Doctors <-> Specializations, Visits <-> Services).
* **Constraints**: Implemented `FOREIGN KEY` constraints with `ON UPDATE/DELETE CASCADE` logic to ensure data consistency.
* **Normalization**: Database schema adheres to 3NF (Third Normal Form).

## 📊 Key Features Implemented

### 1. Complex Queries & Reporting
* **Joins**: Multi-table joins to link Owners, Pets, Visits, and Doctors.
* **Aggregation**: Scenarios like *"Find doctors with the fewest complaints"* or *"Calculate monthly revenue by payment method"*.
* **Views**: Created views (e.g., `Widok_Wizyty_Lekarze`) to simplify access to frequently used data structures.

### 2. Data Integrity & Logic
* **Transactions**: Used `BEGIN TRANSACTION`, `COMMIT`, and `ROLLBACK` blocks with `TRY...CATCH` for safe data modification (ACID principles).
* **Cascade Actions**: Automated cleanup of related records (e.g., deleting an Owner removes their Pets and Visits).

## 🛠️ Tech Stack
* **Engine**: MS SQL Server (T-SQL)
* **Concepts**: DDL (Data Definition), DML (Data Manipulation), Transactions, Views.

## 📸 ERD Diagram
![ERD Schema](./erd_diagram.png)

## 🚀 How to Run
Execute the scripts in the following order to set up the environment:
1.  `01_create_schema.sql` - Creates tables and relationships.
2.  `02_seed_data.sql` - Populates the database with dummy test data.
3.  `03_queries_scenarios.sql` - Contains business logic queries and reporting scenarios.