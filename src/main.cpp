#include <Geode/Geode.hpp>
#include <Geode/modify/PlayLayer.hpp>
#include <Geode/binding/GameLevelManager.hpp>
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

        // Cada PlayLayer programa su propio cambio. Al entrar al siguiente
        // nivel, onEnter vuelve a iniciar el temporizador.
        this->scheduleOnce(
            schedule_selector(SammyiyPlayLayer::switchRandomLevel),
            5.0f
        );
    }

    void switchRandomLevel(float) {
        if (!m_level) {
            log::error("Sammyiy: PlayLayer no tiene un nivel activo");
            Notification::create(
                "Sammyiy: no se encontro el nivel actual",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        auto manager = GameLevelManager::get();
        if (!manager) {
            log::error("Sammyiy: GameLevelManager no esta disponible");
            Notification::create(
                "Sammyiy: no se pudo acceder al gestor de niveles",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        // Geometry Dash 2.2081 contiene 22 niveles principales.
        static std::mt19937 generator(std::random_device{}());
        std::uniform_int_distribution<int> distribution(1, 22);

        const int currentLevelID = m_level->m_levelID;
        int nextLevelID = distribution(generator);

        // Evitar repetir el nivel principal actual.
        if (currentLevelID >= 1 && currentLevelID <= 22) {
            while (nextLevelID == currentLevelID) {
                nextLevelID = distribution(generator);
            }
        }

        // getMainLevel es la API correcta para niveles principales.
        // LevelTools::getLevel no es el método destinado a esta búsqueda.
        auto nextLevel = manager->getMainLevel(nextLevelID, false);

        if (!nextLevel) {
            log::error("Sammyiy: getMainLevel({}) devolvio nullptr", nextLevelID);
            Notification::create(
                "Sammyiy: no se encontro el nivel elegido",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        log::info(
            "Sammyiy: cambiando del nivel {} al nivel {}",
            currentLevelID,
            nextLevelID
        );

        auto nextScene = PlayLayer::scene(nextLevel, false, false);
        if (!nextScene) {
            log::error("Sammyiy: PlayLayer::scene fallo para el nivel {}", nextLevelID);
            Notification::create(
                "Sammyiy: no se pudo crear la escena del nivel",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        auto transition = CCTransitionFade::create(0.35f, nextScene);
        if (!transition) {
            log::error("Sammyiy: no se pudo crear la transicion");
            Notification::create(
                "Sammyiy: no se pudo iniciar la transicion",
                NotificationIcon::Error,
                3.0f
            )->show();
            return;
        }

        CCDirector::sharedDirector()->replaceScene(transition);
    }
};
