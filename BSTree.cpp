#include "BSTree.hpp"
#include <fstream>
#include <stdexcept>

namespace bst {

BSTerevo::BSTerevo() : koren(nullptr) {}

BSTerevo::BSTerevo(const BSTerevo& drugoe) : koren(nullptr) {
    kopirovatDerevo(koren, drugoe.koren);
}

BSTerevo::BSTerevo(BSTerevo&& drugoe) noexcept : koren(drugoe.koren) {
    drugoe.koren = nullptr;
}

BSTerevo::~BSTerevo() {
    ochistit();
}

void BSTerevo::kopirovatDerevo(Uzel*& etotKoren, Uzel* drugoyKoren) {
    if (drugoyKoren == nullptr) {
        etotKoren = nullptr;
        return;
    }
    etotKoren = new Uzel(drugoyKoren->dannye);
    kopirovatDerevo(etotKoren->levyy, drugoyKoren->levyy);
    kopirovatDerevo(etotKoren->pravyy, drugoyKoren->pravyy);
}

void BSTerevo::udalitDerevo(Uzel*& uzel) {
    if (uzel != nullptr) {
        udalitDerevo(uzel->levyy);
        udalitDerevo(uzel->pravyy);
        delete uzel;
        uzel = nullptr;
    }
}

void BSTerevo::ochistit() {
    udalitDerevo(koren);
    koren = nullptr;
}

bool BSTerevo::vstavitUzel(Uzel*& uzel, int znachenie) {
    if (uzel == nullptr) {
        uzel = new Uzel(znachenie);
        return true;
    }
    if (znachenie < uzel->dannye)
        return vstavitUzel(uzel->levyy, znachenie);
    else if (znachenie > uzel->dannye)
        return vstavitUzel(uzel->pravyy, znachenie);
    else
        return false;
}

void BSTerevo::vstavka(int znachenie) {
    vstavitUzel(koren, znachenie);
}

bool BSTerevo::soderzhitUzel(Uzel* uzel, int znachenie) const {
    if (uzel == nullptr) return false;
    if (znachenie < uzel->dannye) return soderzhitUzel(uzel->levyy, znachenie);
    else if (znachenie > uzel->dannye) return soderzhitUzel(uzel->pravyy, znachenie);
    else return true;
}

bool BSTerevo::soderzhit(int znachenie) const {
    return soderzhitUzel(koren, znachenie);
}

bool BSTerevo::udalitUzel(Uzel*& uzel, int znachenie) {
    if (uzel == nullptr) return false;

    if (znachenie < uzel->dannye) {
        return udalitUzel(uzel->levyy, znachenie);
    } else if (znachenie > uzel->dannye) {
        return udalitUzel(uzel->pravyy, znachenie);
    } else {
        if (uzel->levyy == nullptr && uzel->pravyy == nullptr) {
            delete uzel;
            uzel = nullptr;
        } else if (uzel->levyy == nullptr) {
            Uzel* temp = uzel;
            uzel = uzel->pravyy;
            delete temp;
        } else if (uzel->pravyy == nullptr) {
            Uzel* temp = uzel;
            uzel = uzel->levyy;
            delete temp;
        } else {
            Uzel* minRoditel = uzel;
            Uzel* minUzel = uzel->pravyy;
            while (minUzel->levyy != nullptr) {
                minRoditel = minUzel;
                minUzel = minUzel->levyy;
            }
            uzel->dannye = minUzel->dannye;
            if (minRoditel->levyy == minUzel)
                minRoditel->levyy = minUzel->pravyy;
            else
                minRoditel->pravyy = minUzel->pravyy;
            delete minUzel;
        }
        return true;
    }
}

bool BSTerevo::udalit(int znachenie) {
    return udalitUzel(koren, znachenie);
}

void BSTerevo::pryamoyObhod(Uzel* uzel, std::vector<int>& rezultat) const {
    if (uzel != nullptr) {
        rezultat.push_back(uzel->dannye);
        pryamoyObhod(uzel->levyy, rezultat);
        pryamoyObhod(uzel->pravyy, rezultat);
    }
}

std::vector<int> BSTerevo::pryamoy() const {
    std::vector<int> res;
    pryamoyObhod(koren, res);
    return res;
}

void BSTerevo::simmetrichnyyObhod(Uzel* uzel, std::vector<int>& rezultat) const {
    if (uzel != nullptr) {
        simmetrichnyyObhod(uzel->levyy, rezultat);
        rezultat.push_back(uzel->dannye);
        simmetrichnyyObhod(uzel->pravyy, rezultat);
    }
}

std::vector<int> BSTerevo::simmetrichnyy() const {
    std::vector<int> res;
    simmetrichnyyObhod(koren, res);
    return res;
}

void BSTerevo::obratnyyObhod(Uzel* uzel, std::vector<int>& rezultat) const {
    if (uzel != nullptr) {
        obratnyyObhod(uzel->levyy, rezultat);
        obratnyyObhod(uzel->pravyy, rezultat);
        rezultat.push_back(uzel->dannye);
    }
}

std::vector<int> BSTerevo::obratnyy() const {
    std::vector<int> res;
    obratnyyObhod(koren, res);
    return res;
}

std::ostream& operator<<(std::ostream& os, const BSTerevo& derevo) {
    std::vector<int> znacheniya = derevo.simmetrichnyy();
    for (size_t i = 0; i < znacheniya.size(); ++i) {
        if (i > 0) os << " ";
        os << znacheniya[i];
    }
    return os;
}

void BSTerevo::sohranitVPotok(Uzel* uzel, std::ostream& os) const {
    if (uzel == nullptr) {
        os << "# ";
    } else {
        os << uzel->dannye << " ";
        sohranitVPotok(uzel->levyy, os);
        sohranitVPotok(uzel->pravyy, os);
    }
}

void BSTerevo::sohranitVFile(const std::string& imyaFile) const {
    std::ofstream ofs(imyaFile);
    if (!ofs)
        throw std::runtime_error("Ne udalos otkryt fail: " + imyaFile);
    sohranitVPotok(koren, ofs);
}

BSTerevo::Uzel* BSTerevo::zagruzitIzPotoka(std::istream& is) {
    std::string token;
    if (!(is >> token))
        return nullptr;
    if (token == "#")
        return nullptr;

    int znachenie;
    try {
        znachenie = std::stoi(token);
    } catch (const std::invalid_argument&) {
        throw std::runtime_error("Nevernyy format faila");
    }

    const auto uzel = new Uzel(znachenie);
    uzel->levyy = zagruzitIzPotoka(is);
    uzel->pravyy = zagruzitIzPotoka(is);
    return uzel;
}

void BSTerevo::zagruzitIzFile(const std::string& imyaFile) {
    std::ifstream ifs(imyaFile);
    if (!ifs)
        throw std::runtime_error("Ne udalos otkryt fail dlya chteniya: " + imyaFile);
    ochistit();
    koren = zagruzitIzPotoka(ifs);
}

}