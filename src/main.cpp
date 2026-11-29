#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/binding/LevelTools.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <random>

using namespace geode::prelude;

class $modify(SammyiyPlayLayer, PlayLayer) {
    void onEnter() {
        PlayLayer::onEnter();

        Notification::create(
            "Sammyiy activo: cambio en 5 segundos",
            NotificationIcon::Info,
            2.0f
        )->show();

        // Ejecutar una sola vez. El siguiente PlayLayer volverá a iniciar
        // el temporizador después de cargar el siguiente nivel.
        this->scheduleOnce(
            schedule_selector(SammyiyPlayLayer::switchRandomLevel),
            5.0f
        );
    }

    void switchRandomLevel(float) {
        if (!m_level) {
            Notification::create(
                "Sammyiy: no se encontro el nivel actual",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        static std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> distribution(1, 22);

        const int currentLevelID = m_level->m_levelID;
        int nextLevelID = distribution(generator);

        // Evitar seleccionar el mismo nivel dos veces seguidas.
        if (currentLevelID >= 1 && currentLevelID <= 22) {
            while (nextLevelID == currentLevelID) {
                nextLevelID = distribution(generator);
            }
        }

        // Los niveles principales integrados se obtienen con LevelTools.
        auto level = LevelTools::getLevel(nextLevelID, false);

        if (!level) {
            Notification::create(
                "Sammyiy: LevelTools no encontro el nivel",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        auto nextScene = PlayLayer::scene(level, false, false);
        if (!nextScene) {
            Notification::create(
                "Sammyiy: no se pudo crear la escena",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        CCDirector::sharedDirector()->replaceScene(
            CCTransitionFade::create(0.35f, nextScene)
        );
    }
};
