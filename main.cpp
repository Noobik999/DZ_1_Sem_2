#include "BSTree.hpp"
#include <iostream>
#include <exception>

int main() {

    bst::BSTerevo derevo;
    derevo.vstavka(5);
    derevo.vstavka(3);
    derevo.vstavka(7);
    derevo.vstavka(2);
    derevo.vstavka(4);
    derevo.vstavka(6);
    derevo.vstavka(8);

    std::cout << "Симметричный обход (через operator<<): " << derevo << std::endl;

    std::cout << "Содержит 4: " << (derevo.soderzhit(4) ? "да" : "нет") << std::endl;
    std::cout << "Содержит 10: " << (derevo.soderzhit(10) ? "да" : "нет") << std::endl;

    std::cout << "Прямой обход: ";
    for (int x : derevo.pryamoy()) std::cout << x << " ";
    std::cout << std::endl;

    std::cout << "Обратный обход: ";
    for (int x : derevo.obratnyy()) std::cout << x << " ";
    std::cout << std::endl;

    try {
        derevo.sohranitVFile("tree.txt");
        std::cout << std::endl << "Сохранено в 'tree.txt'" << std::endl;

        bst::BSTerevo zagruzhennoeDerevo;
        zagruzhennoeDerevo.zagruzitIzFile("tree.txt");
        std::cout << "Загруженное дерево: " << zagruzhennoeDerevo << std::endl;
    } catch (const std::exception& e) {
        std::cerr << "Ошибка: " << e.what() << std::endl;
    }

    bst::BSTerevo kopiyaDereva(derevo);
    std::cout << std::endl << "Скопированное дерево: " << kopiyaDereva << std::endl;

    bst::BSTerevo peremeshennoeDerevo(std::move(derevo));
    std::cout << "Перемещенное дерево: " << peremeshennoeDerevo << std::endl;
    std::cout << "Оригинал после перемещения: '" << derevo << "'" << std::endl;

    peremeshennoeDerevo.udalit(5);
    std::cout << "После удаления 5: " << peremeshennoeDerevo << std::endl;
    peremeshennoeDerevo.ochistit();
    std::cout << "После очистки: '" << peremeshennoeDerevo << "'" << std::endl;

    return 0;
}