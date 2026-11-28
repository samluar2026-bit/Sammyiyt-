#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/binding/GameLevelManager.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <random>

using namespace geode::prelude;

class $modify(SammyiyPlayLayer, PlayLayer) {
    void onEnter() {
        PlayLayer::onEnter();

        // Cambia a otro nivel oficial cada 5 segundos.
        this->schedule(
            schedule_selector(SammyiyPlayLayer::switchRandomLevel),
            5.0f
        );
    }

    void switchRandomLevel(float) {
        if (!m_level) {
            return;
        }

        // Los niveles principales oficiales van del 1 al 22.
        static std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> distribution(1, 22);

        int currentLevelID = m_level->m_levelID;
        int nextLevelID = distribution(generator);

        // Evita volver a elegir el mismo nivel.
        while (nextLevelID == currentLevelID) {
            nextLevelID = distribution(generator);
        }

        auto level = GameLevelManager::sharedState()->getMainLevel(
            nextLevelID,
            false
        );

        if (!level) {
            Notification::create(
                "Sammyiy: no se pudo cargar el nivel",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        auto nextScene = PlayLayer::scene(level, false, false);
        if (!nextScene) {
            Notification::create(
                "Sammyiy: no se pudo abrir el nivel",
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
