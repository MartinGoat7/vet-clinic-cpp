#ifndef CLINICMANAGER_H_INCLUDED
#define CLINICMANAGER_H_INCLUDED

#include <string>
#include <vector>
#include "Owner.h"

class ClinicManager {
private:
    std::vector<Owner> owners;

    bool isMicrochipUnique(const std::string& microchip) const;
    bool isPhoneUnique(const std::string& phone) const;
    bool isValidDate(const std::string& date) const;
public:
    ClinicManager();

    //Owner edits
    bool addOwner(const Owner& owner);
    bool editOwner(const std::string& phone, const std::string& newName, const std::string& newAddress);
    bool removeOwner(const std::string& phone);
    Owner* findOwnerByPhone(const std::string& phone);
    std::vector<Owner*> findOwnersByName(const std::string& namePart);

    //Pet edits
    bool addPetToOwner(const std::string& ownerPhone, const Pet& pet);
    bool editPet(const std::string& microchip, const std::string& newName,
                 const std::string& newSpecies, const std::string& newBreed,
                 int newAge, const std::string& newHistory);
    bool removePet(const std::string& microchip);
    Pet* findPetByMicrochip(const std::string& microchip);
    std::vector<Pet*> findPetsByName(const std::string& namePart);

    //Visit edits
    bool addVisitToPet(const std::string& microchip, const Visit& visit);
    bool editVisit(const std::string& microchip, size_t visitIndex,
                   const std::string& newDate, const std::string& newDiagnosis,
                   const std::string& newServices, double newPrice,
                   const std::string& newTreatment);
    bool removeVisit(const std::string& microchip, size_t visitIndex);

    //all records
    void displayAllRecords() const;

    //sorting
    std::vector<Pet> getAllPetsSortedByName() const;
    std::vector<Pet> getAllPetsSortedByAge() const;
    std::vector<Pet> getAllPetsSortedByVisitsCount() const;

    //reports
    void reportVisitsByDate(const std::string& date) const;
    void reportVisitsByPeriod(const std::string& startDate, const std::string& endDate) const;
    void reportPetHistory(const std::string& microchip) const;
    void reportVisitsByDiagnosis(const std::string& diagnosisPart) const;
    void reportPetsWithoutVisits() const;
    double calculateRevenueForDate(const std::string& date) const;
    double calculateRevenueForPeriod(const std::string& startDate, const std::string& endDate) const;
    void reportMostCommonDiagnoses() const;

    //files
    bool saveToFile(const std::string& filename) const;
    bool loadFromFile(const std::string& filename);
    void seedSampleData();
};

#endif // CLINICMANAGER_H_INCLUDED

