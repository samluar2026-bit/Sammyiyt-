
#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <random>
#include <vector>
#include <string>

using namespace geode::prelude;

class $modify(SammyiyPlayLayer, PlayLayer) {
    void onEnter() {
        PlayLayer::onEnter();

        std::vector<std::string> niveles = {
            "Stereo Madness",
            "Back on Track",
            "Polargeist",
            "Dry Out",
            "Base After Base",
            "Can't Let Go",
            "Jumper",
            "Time Machine",
            "Cycles",
            "xStep",
            "Clutterfunk",
            "Theory of Everything",
            "Electroman Adventures",
            "Clubstep",
            "Electrodynamix",
            "Hexagon Force",
            "Blast Processing",
            "Theory of Everything 2",
            "Geometrical Dominator",
            "Deadlocked",
            "Fingerdash"
        };

        std::random_device rd;
        std::mt19937 gen(rd());

        std::uniform_int_distribution<> dist(
            0, static_cast<int>(niveles.size()) - 1
        );

        auto elegido = niveles[dist(gen)];

        Notification::create(
            "Nivel aleatorio: " + elegido,
            NotificationIcon::Info,
            4.0f
        )->show();
    }
};

