#include "Angajat.h"

class Supervizor : public Angajat
{
    public:
        Supervizor();
        Supervizor(string, string, string,
                int[], string );
        const double get_salariu() const override;
};