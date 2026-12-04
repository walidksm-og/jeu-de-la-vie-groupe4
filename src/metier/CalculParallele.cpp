#include "metier/CalculParallele.h"

#include <algorithm>
#include <stdexcept>
#include <thread>
#include <vector>

namespace jdv::metier {

// 0 = automatique : on prend autant de threads que le processeur a de cœurs.
// hardware_concurrency() peut renvoyer 0 s'il ne sait pas : on garde alors 1 thread.
CalculParallele::CalculParallele(int threads) : threads(threads) {
    if (threads < 0) {
        throw std::invalid_argument("Le nombre de threads ne peut pas être négatif");
    }
    if (threads == 0) {
        this->threads = std::max(1, static_cast<int>(std::thread::hardware_concurrency()));
    }
}

int CalculParallele::getThreads() const {
    return threads;
}

// Exemple : 10 lignes et 3 threads donnent les bandes [0, 3), [3, 6) et [6, 10).
// La bande b va de la ligne lignes * b / bandes (comprise) à lignes * (b + 1) / bandes (exclue).
void CalculParallele::repartir(int lignes, const std::function<void(int, int)>& travail) const {
    const int bandes = std::min(threads, lignes);  // jamais plus de bandes que de lignes
    if (bandes <= 1) {
        travail(0, lignes);  // un seul thread : on fait le travail directement, sans en créer
        return;
    }
    std::vector<std::thread> fils;  // un std::thread par bande, lancé dès sa création
    for (int b = 0; b < bandes; ++b) {
        fils.emplace_back(travail, lignes * b / bandes, lignes * (b + 1) / bandes);
    }
    for (std::thread& fil : fils) {
        fil.join();  // join() attend que ce thread ait fini sa bande
    }
}

}  // namespace jdv::metier
