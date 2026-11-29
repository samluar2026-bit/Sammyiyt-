#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/binding/GameLevelManager.hpp>
#include <Geode/binding/GJGameLevel.hpp>
#include <random>

using namespace geode::prelude;

// Esta notificacion se muestra al cargar el mod, incluso antes de entrar
// a un nivel. Sirve para distinguir un problema de carga de uno del hook.
$on_mod(Loaded) {
    log::info("Random Main Levels: mod cargado");
    Notification::create(
        "Random Main Levels: mod cargado",
        NotificationIcon::Info,
        3.0f
    )->show();
}

class $modify(SammyiyPlayLayer, PlayLayer) {
    void onEnter() {
        PlayLayer::onEnter();

        log::info("Random Main Levels: PlayLayer::onEnter detectado");
        Notification::create(
            "Random Main Levels: nivel detectado",
            NotificationIcon::Info,
            3.0f
        )->show();

        this->scheduleOnce(
            schedule_selector(SammyiyPlayLayer::switchRandomLevel),
            5.0f
        );
    }

    void switchRandomLevel(float) {
        if (!m_level) {
            log::error("Random Main Levels: no hay nivel activo");
            Notification::create(
                "Error: no se encontro el nivel actual",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        auto manager = GameLevelManager::get();
        if (!manager) {
            log::error("Random Main Levels: GameLevelManager no disponible");
            Notification::create(
                "Error: gestor de niveles no disponible",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        // Los niveles principales de Geometry Dash usan los IDs 1 a 22.
        static std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> distribution(1, 22);

        const int currentLevelID = m_level->m_levelID;
        int nextLevelID = distribution(generator);

        if (currentLevelID >= 1 && currentLevelID <= 22) {
            while (nextLevelID == currentLevelID) {
                nextLevelID = distribution(generator);
            }
        }

        auto nextLevel = manager->getMainLevel(nextLevelID, false);
        if (!nextLevel) {
            log::error("Random Main Levels: getMainLevel({}) devolvio nullptr", nextLevelID);
            Notification::create(
                "Error: no se encontro el nivel elegido",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        log::info(
            "Random Main Levels: cambiando del nivel {} al {}",
            currentLevelID,
            nextLevelID
        );

        auto nextScene = PlayLayer::scene(nextLevel, false, false);
        if (!nextScene) {
            log::error("Random Main Levels: no se pudo crear la escena {}", nextLevelID);
            Notification::create(
                "Error: no se pudo crear el nivel",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        auto transition = CCTransitionFade::create(0.35f, nextScene);
        if (!transition) {
            log::error("Random Main Levels: no se pudo crear la transicion");
            Notification::create(
                "Error: no se pudo iniciar la transicion",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        CCDirector::sharedDirector()->replaceScene(transition);
    }
};
