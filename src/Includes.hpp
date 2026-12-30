#pragma once

using namespace geode::prelude;

enum Gamemode {
    Any = 0,
    Cube = 1,
    Ship = 2,
    Ball = 3,
    Ufo = 4,
    Wave = 5,
    Robot = 6,
    Spider = 7,
    Swing = 8
};

enum PlayerColor {
    Main = 0,
    Secondary = 1,
    Glow = 2
};

struct ColorSet {
    ccColor3B main;
    ccColor3B secondary;
    ccColor3B glow;
};

inline auto g_colors = std::array<std::array<std::optional<ColorSet>, 9>, 2>{};
inline auto g_linked = true;

inline ccColor3B getColor(Gamemode gamemode, bool player1, PlayerColor playerColor) {
    if (!player1 && g_linked && playerColor != PlayerColor::Glow) {
        playerColor = playerColor == PlayerColor::Main ? PlayerColor::Secondary : PlayerColor::Main;
    }

    const auto& table = g_colors[player1 || g_linked];

    if (const auto& color = table[gamemode]) {
        return playerColor == PlayerColor::Main ? color->main : (playerColor == PlayerColor::Secondary ? color->secondary : color->glow);
    }

    if (const auto& any = table[Gamemode::Any]) {
        return playerColor == PlayerColor::Main ? any->main : (playerColor == PlayerColor::Secondary ? any->secondary : any->glow);
    }

    auto gm = GameManager::get();

    return gm->colorForIdx(
        playerColor == PlayerColor::Main
            ? gm->getPlayerColor()
            : (
                playerColor == PlayerColor::Secondary
                    ? gm->getPlayerColor2() : gm->getPlayerGlowColor()
            )
    );
}

inline void saveColors() {
    Mod::get()->setSavedValue("linked", g_linked);

    auto colors = matjson::Value{};
    auto player1 = matjson::Value{};
    auto player2 = matjson::Value{};

    auto index = -1;

    for (const auto& optional : g_colors[0]) {
        index++;

        if (!optional.has_value()) {
            continue;
        }

        auto set = optional.value();
        auto obj = matjson::Value{};

        obj["main"] = set.main;
        obj["secondary"] = set.secondary;
        obj["glow"] = set.glow;

        player1[numToString(index)] = obj;
    }

    index = -1;

    for (const auto& optional : g_colors[1]) {
        index++;

        if (!optional.has_value()) {
            continue;
        }

        auto set = optional.value();
        auto obj = matjson::Value{};

        obj["main"] = set.main;
        obj["secondary"] = set.secondary;
        obj["glow"] = set.glow;

        player2[numToString(index)] = obj;
    }

    colors["player1"] = player1;
    colors["player2"] = player2;

    Mod::get()->setSavedValue("colors", colors);
}

inline void loadColors() {
    g_linked = Mod::get()->getSavedValue<bool>("linked", true);

    auto gm = GameManager::get();
    auto colors = Mod::get()->getSavedValue<matjson::Value>("colors");

    for (const auto& [key, v] : colors["player1"]) {
        auto index = numFromString<int>(key).unwrapOr(-1);

        if (index < 0 || index > 8) {
            continue;
        }

        g_colors[0][index] = ColorSet{
            v["main"].as<ccColor3B>().unwrapOr(gm->colorForIdx(gm->getPlayerColor())),
            v["secondary"].as<ccColor3B>().unwrapOr(gm->colorForIdx(gm->getPlayerColor2())),
            v["glow"].as<ccColor3B>().unwrapOr(gm->colorForIdx(gm->getPlayerGlowColor()))
        };
    }

    for (const auto& [key, v] : colors["player2"]) {
        auto index = numFromString<int>(key).unwrapOr(-1);

        if (index < 0 || index > 8) {
            continue;
        }

        g_colors[1][index] = ColorSet{
            v["main"].as<ccColor3B>().unwrapOr(gm->colorForIdx(gm->getPlayerColor())),
            v["secondary"].as<ccColor3B>().unwrapOr(gm->colorForIdx(gm->getPlayerColor2())),
            v["glow"].as<ccColor3B>().unwrapOr(gm->colorForIdx(gm->getPlayerGlowColor()))
        };
    }
}