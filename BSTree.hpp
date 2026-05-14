#ifndef BSTREE_HPP
#define BSTREE_HPP

#include <iostream>
#include <vector>
#include <string>

namespace bst {

    class BSTerevo {
        struct Uzel {
            int dannye;
            Uzel* levyy;
            Uzel* pravyy;
            Uzel(int val) : dannye(val), levyy(nullptr), pravyy(nullptr) {}
        };

        Uzel* koren;
        void kopirovatDerevo(Uzel*& etotKoren, Uzel* drugoyKoren);
        void udalitDerevo(Uzel*& uzel);
        bool vstavitUzel(Uzel*& uzel, int znachenie);
        bool udalitUzel(Uzel*& uzel, int znachenie);
        bool soderzhitUzel(Uzel* uzel, int znachenie) const;
        void pryamoyObhod(Uzel* uzel, std::vector<int>& rezultat) const;
        void simmetrichnyyObhod(Uzel* uzel, std::vector<int>& rezultat) const;
        void obratnyyObhod(Uzel* uzel, std::vector<int>& rezultat) const;
        void sohranitVPotok(Uzel* uzel, std::ostream& os) const;
        Uzel* zagruzitIzPotoka(std::istream& is);

    public:
        BSTerevo();

        BSTerevo(const BSTerevo& drugoe);

        BSTerevo(BSTerevo&& drugoe) noexcept;

        ~BSTerevo();

        void vstavka(int znachenie);

        bool udalit(int znachenie);

        void ochistit();

        bool soderzhit(int znachenie) const;

        std::vector<int> pryamoy() const;

        std::vector<int> simmetrichnyy() const;

        std::vector<int> obratnyy() const;

        friend std::ostream& operator<<(std::ostream& os, const BSTerevo& derevo);

        void sohranitVFile(const std::string& imyaFile) const;

        void zagruzitIzFile(const std::string& imyaFile);
    };

}

#endif