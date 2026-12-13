# Veterinary Clinic Management System (C++)

A console-based C++ application for managing veterinary clinic records, including owners, pets, medical visits, search, sorting, reports, and file persistence.

## Project Structure

- `Owner.h`, `Owner.cpp` — Owner entity and its collection of pets (`std::vector<Pet>`)
- `Pet.h`, `Pet.cpp` — Pet entity, visits (`std::vector<Visit>`), and comparison/output operators
- `Visit.h`, `Visit.cpp` — Visit/procedure record and formatting
- `ClinicManager.h`, `ClinicManager.cpp` — Core management logic, validation, search, sorting, reports, and file I/O (`saveToFile` / `loadFromFile`)
- `main.cpp` — Console menu (`0–17`), submenus, and input validation
- `Vet.cbp` — Code::Blocks project file

## Build & Run

Open `Vet.cbp` in Code::Blocks (or compile all `.cpp` files with a C++17-compatible compiler) and run the executable. On startup, the application attempts to load `clinic_data.txt` or seeds sample data if the file is not present.
