#include "figruta.h"

enum figura {ARBOL, CARTEL, ROCA, BELL, FORUM, DELFIN};

struct figura_en_ruta {
    enum figura figura;
    size_t paleta;
    int y;
    bool reflejar;
};