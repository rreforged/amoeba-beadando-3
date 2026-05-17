#include "Application.hpp"
#include "JatekMester.hpp"
#include "AmoebaWidget.hpp"
#include <string>

class JatekApp : public Application {
public:
    // esemenyek
    void action(std::string id) override {
    }
};

int main() {
    JatekApp alkalmazas;
    JatekMester logika;

    AmoebaWidget* tabla = new AmoebaWidget(&alkalmazas, 120, 60, 560, 480, &logika);

    alkalmazas.event_loop();

    return 0;
}