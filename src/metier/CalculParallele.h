// CalculParallele.h
// Bonus « parallélisation » : la grille est découpée en bandes de lignes, et chaque bande
// est calculée par son propre thread. Un thread est un fil d'exécution : plusieurs threads
// tournent en même temps, chacun sur un cœur du processeur.
#ifndef JDV_METIER_CALCUL_PARALLELE_H
#define JDV_METIER_CALCUL_PARALLELE_H

#include <functional>

namespace jdv::metier {

/// Répartit un travail sur des bandes de lignes, calculées en même temps par plusieurs threads.
class CalculParallele {
public:
    /// threads = nombre de threads voulus : 1 = pas de parallélisme, 0 = un par cœur du processeur.
    /// Lève std::invalid_argument si le nombre est négatif.
    explicit CalculParallele(int threads = 1);

    /// Nombre de threads utilisés (0 a déjà été remplacé par le nombre de cœurs).
    int getThreads() const;
    /// Découpe les lignes 0 à lignes - 1 en bandes, une par thread, et lance travail(debut, fin)
    /// sur toutes les bandes en même temps. Rend la main quand toutes les bandes sont finies.
    void repartir(int lignes, const std::function<void(int, int)>& travail) const;

private:
    int threads;
};

}  // namespace jdv::metier

#endif
