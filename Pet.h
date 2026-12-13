#ifndef PET_H_INCLUDED
#define PET_H_INCLUDED

#include <string>
#include <vector>
#include <iostream>
#include "Visit.h"

class Pet{
private:
    std::string name;
    std::string species;
    std::string breed;
    int age;
    std::string microchip;
    std::string medicalHistory;
    std::string ownerPhone;
    std::vector<Visit> visits;

public:
    //constructors
    Pet();
    Pet(const std::string& name,
        const std::string& species,
        int age,
        const std::string& microchip);
    Pet(const std::string& name,
        const std::string& species,
        const std::string& breed,
        int age,
        const std::string& microchip,
        const std::string& medicalHistory,
        const std::string& ownerPhone);

    //getters
    std::string getName() const;
    std::string getSpecies() const;
    std::string getBreed() const;
    int getAge() const;
    std::string getMicrochip() const;
    std::string getMedicalHistory() const;
    std::string getOwnerPhone() const;
    const std::vector<Visit>& getVisits() const;
    std::vector<Visit>& getVisits();

    //setters
    void setName(const std::string& name);
    void setSpecies(const std::string& species);
    void setBreed(const std::string& breed);
    void setAge(int age);
    void setMicrochip(const std::string& microchip);
    void setMedicalHistory(const std::string& medicalHistory);
    void setOwnerPhone(const std::string& ownerPhone);

    void addVisit(const Visit& visit);
    bool operator<(const Pet& other) const;

    friend std::ostream& operator<<(std::ostream& os, const Pet& pet);
};

#endif // PET_H_INCLUDED
