#include "Utils/Utils.hpp"
#include <undefined0.extra_icon_data_api/include/events.hpp>

using namespace icon_api;

$on_mod(Loaded) {
    new EventListener<EventFilter<SupplyExtraIconDataEvent>>(+[](SupplyExtraIconDataEvent* event) {
        if (Utils::isSettingEnabled(MOD_DISABLED)) return ListenerResult::Propagate;

        (void)event->submitData(Mod::get(), {
            .m_cube = Utils::getFullSaveObject(Utils::getGradient(IconType::Cube, false)),
            .m_ship = Utils::getFullSaveObject(Utils::getGradient(IconType::Ship, false)),
            .m_ball = Utils::getFullSaveObject(Utils::getGradient(IconType::Ball, false)),
            .m_ufo = Utils::getFullSaveObject(Utils::getGradient(IconType::Ufo, false)),
            .m_wave = Utils::getFullSaveObject(Utils::getGradient(IconType::Wave, false)),
            .m_robot = Utils::getFullSaveObject(Utils::getGradient(IconType::Robot, false)),
            .m_spider = Utils::getFullSaveObject(Utils::getGradient(IconType::Spider, false)),
            .m_swing = Utils::getFullSaveObject(Utils::getGradient(IconType::Swing, false)),
            .m_jetpack = Utils::getFullSaveObject(Utils::getGradient(IconType::Jetpack, false)),
            .m_shared = Utils::getFullSaveObject(Utils::getGradient(IconType::Special, false)),
        });

        return ListenerResult::Propagate;
    });

    new EventListener<EventFilter<PopulateSimplePlayerEvent>>(+[](PopulateSimplePlayerEvent* event) {
        auto allData = event->getDataForMod(Mod::get()).unwrapOrDefault();

        Gradient data;
        switch (event->getIconType().unwrapOr(IconType::Cube)) {
            case IconType::Cube: data = Utils::configFromFullObject(allData.m_cube); break;
            case IconType::Ship: data = Utils::configFromFullObject(allData.m_ship); break;
            case IconType::Ball: data = Utils::configFromFullObject(allData.m_ball); break;
            case IconType::Ufo: data = Utils::configFromFullObject(allData.m_ufo); break;
            case IconType::Wave: data = Utils::configFromFullObject(allData.m_wave); break;
            case IconType::Robot: data = Utils::configFromFullObject(allData.m_robot); break;
            case IconType::Spider: data = Utils::configFromFullObject(allData.m_spider); break;
            case IconType::Swing: data = Utils::configFromFullObject(allData.m_swing); break;
            case IconType::Jetpack: data = Utils::configFromFullObject(allData.m_jetpack); break;
            case IconType::DeathEffect:
            case IconType::Special:
            case IconType::Item:
            case IconType::ShipFire:
                data = Utils::configFromFullObject(allData.m_shared); break;
        }

        auto player = event->getPlayer().unwrapOr(nullptr);
        if (!player) return ListenerResult::Propagate;

        Utils::applyGradient(player, data.main, false);
        Utils::applyGradient(player, data.secondary, true);

        return ListenerResult::Propagate;
    });
}
