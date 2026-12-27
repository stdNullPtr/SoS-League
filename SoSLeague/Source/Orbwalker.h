#pragma once
#include "Engine.h"
#include "GameObject.h"
#include "InputHandler.h"
#include "ObjectManager.h"

class Orbwalker {
public:
    void Orbwalk(const int extraAttackWindup, const int extraMoveWindup, const bool disableMissileCheck);

    bool AAReset{ false };
private:
    std::unique_ptr<GameObject> m_pTarget{ nullptr };
    int m_lastAATick{ 0 };
    int m_lastMoveTick{ 0 };

    void SetAATick();
    void SetMoveTick();
    bool CanAttack(const int extraWindup) const;
    bool CanMove(const int extraWindup, const bool disableMissileCheck) const;
};

namespace orb
{
    inline std::unordered_map<std::string, std::pair<float, float>> AA_WINDUPS({
    { "Aatrox", { 0.19737f, 1.0f } },
    { "Ahri", { 0.20054f, 1.0f } },
    { "Akali", { 0.139f, 1.0f } },
    { "Alistar", { 0.30f, 1.0f } },
    { "Amumu", { 0.23384f, 1.0f } },
    { "Anivia", { 0.29167f, 1.0f } },
    { "Annie", { 0.19579f, 1.0f } },
    { "Aphelios", { 0.15333f, 1.0f } },
    { "Ashe", { 0.2193f, 1.0f } },
    { "AurelionSol", { 0.2f, 1.0f } }, // VALIDATE NAME
    { "Azir", { 0.15625f, 1.0f } },
    { "Bard", { 0.1875f, 1.0f } },
    { "Blitzcrank", { 0.27f, 1.0f } },
    { "Brand", { 0.1875f, 1.0f } },
    { "Braum", { 0.23f, 1.0f } },
    { "Caitlyn", { 0.17708f, 1.0f } },
    { "Camille", { 0.1933f, 1.0f } },
    { "Cassiopeia", { 0.192f, 1.0f } },
    { "Chogath", { 0.219f, 1.0f } },
    { "Corki", { 0.1f, 1.0f } },
    { "Darius", { 0.2f, 0.5f } }, // VALIDATE MODIFIER
    { "Diana", { 0.20833f, 1.0f }},
    { "DrMundo", { 0.16031f, 1.0f } },
    { "Draven", { 0.15614f, 1.0f } },
    { "Ekko", { 0.1625f, 1.0f } },
    { "Elise", { 0.1875f, 1.0f } },
    { "Evelynn", { 0.15333f, 1.0f } },
    { "Ezreal", { 0.18839f, 1.0f } },
    { "Fiddlesticks", { 0.3f, 1.0f } },
    { "Fiora", { 0.13793f, 1.0f } },
    { "Fizz", { 0.203f, 1.0f } },
    { "Galio", { 0.20625f, 1.0f } },
    { "Gangplank", { 0.16447f, 1.0f } },
    { "Garen", { 0.18f, 0.5f } },
    { "Gnar", { 0.146f, 1.0f } },
    { "Gragas", { 0.25f, 1.0f } },
    { "Graves", { 0.05f, 0.1f } }, // VALIDATE MODIFIER
    { "Hecarim", { 0.25f, 1.0f } },
    { "Heimerdinger", { 0.20078f, 1.0f } },
    { "Illaoi", { 0.21429f, 1.0f } },
    { "Irelia", { 0.19672f, 1.0f } },
    { "Ivern", { 0.23f, 1.0f } },
    { "Janna", { 0.22f, 1.0f } },
    { "JarvanIV", { 0.17544f, 1.0f } },
    { "Jax", { 0.20811f, 1.0f } },
    { "Jayce", { 0.095f, 0.005f } }, // VALIDATE MODIFIER
    { "Jhin", { 0.15625f, 1.0f } },
    { "Jinx", { 0.16875f, 1.0f } },
    { "Kaisa", { 0.16108f, 1.0f } },
    { "Kalista", { 0.36f, 0.75f } }, // VALIDATE MODIFIER
    { "Karma", { 0.16146f, 1.0f } },
    { "Karthus", { 0.34375f, 1.0f } },
    { "Kassadin", { 0.15f, 1.0f } },
    { "Katarina", { 0.15f, 1.0f } },
    { "Kayle", { 0.19355f, 1.0f } },
    { "Kayn", { 0.18729f, 1.0f } },
    { "Kennen", { 0.2f, 1.0f } },
    { "Khazix", { 0.20053f, 1.0f } },
    { "Kindred", { 0.17544f, 1.0f } },
    { "Kled", { 0.175f, 1.0f } },
    { "KogMaw", { 0.16622f, 1.0f } },
    { "Leblanc", { 0.16667f, 1.0f } },
    { "LeeSin", { 0.19531f, 1.0f } },
    { "Leona", { 0.22917f, 1.0f } },
    { "Lillia", { 0.14706f, 1.0f } },
    { "Lissandra", { 0.1875f, 1.0f } },
    { "Lucian", { 0.15f, 1.0f } },
    { "Lulu", { 0.1875f, 1.0f } },
    { "Lux", { 0.15625f, 1.0f } },
    { "Malphite", { 0.24968f, 1.0f } },
    { "Malzahar", { 0.19f, 1.0f } },
    { "Maokai", { 0.3f, 1.0f } },
    { "MasterYi", { 0.24375f, 1.0f } },
    { "MissFortune", { 0.14801f, 1.0f } },
    { "Mordekaiser", { 0.21133f, 0.5f } }, // VALIDATE MODIFIER
    { "Morgana", { 0.14f, 1.0f } },
    { "Nami", { 0.18f, 1.0f } },
    { "Nasus", { 0.2014f, 1.0f } },
    { "Nautilus", { 0.30637f, 1.0f } },
    { "Neeko", { 0.21484f, 1.0f } },
    { "Nidalee", { 0.15f, 1.0f } },
    { "Nocturne", { 0.20053f, 1.0f } },
    { "Nunu", { 0.19359f, 1.0f } },
    { "Olaf", { 0.23438f, 1.0f } },
    { "Orianna", { 0.17544f, 1.0f } },
    { "Ornn", { 0.21875f, 1.0f } },
    { "Pantheon", { 0.19031f, 1.0f } },
    { "Poppy", { 0.23437f, 1.0f } },
    { "Pyke", { 0.2f, 1.0f } },
    { "Qiyana", { 0.15333f, 1.0f } },
    { "Quinn", { 0.17544f, 1.0f } },
    { "Rakan", { 0.17143f, 1.0f } },
    { "Rammus", { 0.22917f, 1.0f } },
    { "RekSai", { 0.26667f, 1.0f } },
    //{ "Rell", { 0.00f, 1.0f } },
    { "Renekton", { 0.1773f, 1.0f } },
    { "Rengar", { 0.2f, 1.0f } },
    { "Riven", { 0.16667f, 1.0f } },
    { "Rumble", { 0.22917f, 1.0f } },
    { "Ryze", { 0.2f, 1.0f } },
    { "Samira", { 0.15f, 1.0f } },
    { "Sejuani", { 0.1875f, 1.0f } },
    { "Senna", { 0.3125f, 0.6f } }, // VALIDATE MODIFIER
    { "Seraphine", { 0.187f, 1.0f } },
    { "Sett", { 0.21429f, 1.0f } },
    { "Shaco", { 0.2215f, 1.0f } },
    { "Shen", { 0.17361f, 1.0f } },
    { "Shyvana", { 0.19737f, 1.0f } },
    { "Singed", { 0.23615f, 1.0f } },
    { "Sion", { 0.24909f, 1.0f } },
    { "Sivir", { 0.12f, 1.0f } },
    { "Skarner", { 0.18f, 0.5f } }, // VALIDATE MODIFIER
    { "Sona", { 0.17182f, 1.0f } },
    { "Soraka", { 0.187f, 1.0f } },
    { "Swain", { 0.14f, 1.0f } },
    { "Sylas", { 0.16774f, 1.0f } },
    { "Syndra", { 0.1875f, 1.0f } },
    { "TahmKench", { 0.25016f, 1.0f } },
    { "Taliyah", { 0.16146f, 1.0f } },
    { "Talon", { 0.12375, 1.0f } },
    { "Taric", { 0.18f, 0.25f } }, // VALIDATE MODIFIER
    { "Teemo", { 0.21574f, 1.0f } },
    { "Thresh", { 0.23958f, 0.25f } }, // VALIDATE MODIFIER
    { "Tristana", { 0.14801f, 1.0f } },
    { "Trundle", { 0.20833f, 1.0f } },
    { "Tryndamere", { 0.19f, 1.0f } },
    { "TwistedFate", { 0.404f, 1.0f } },
    { "Twitch", { 0.20192f, 1.0f } },
    { "Udyr", { 0.19842f, 1.0f } },
    { "Urgot", { 0.15f, 1.0f } },
    { "Varus", { 0.17544f, 1.0f } },
    { "Vayne", { 0.17544f, 1.0f } },
    { "Veigar", { 0.19094f, 1.0f } },
    { "Velkoz", { 0.2f, 1.0f } },
    { "Vi", { 0.225f, 1.0f } },
    { "Viktor", { 0.18f, 1.0f } },
    { "Vladimir", { 0.19737f, 1.0f } },
    { "Volibear", { 0.3f, 1.0f } },
    { "Warwick", { 0.175f, 1.0f } },
    { "MonkeyKing", { 0.20833f, 1.0f } },
    { "Xayah", { 0.17687f, 1.0f } },
    { "Xerath", { 0.25074f, 1.0f } },
    { "XinZhao", { 0.1871f, 1.0f } },
    { "Yasuo", { 0.22f, 1.0f } },
    { "Yone", { 0.22f, 1.0f } },
    { "Yorick", { 0.20625f, 1.0f } },
    { "Yuumi", { 0.15625f, 1.0f } },
    { "Zac", { 0.23151f, 1.0f } },
    { "Zed", { 0.19759f, 1.0f } },
    { "Ziggs", { 0.20833f, 1.0f } },
    { "Zilean", { 0.18f, 1.0f } },
    { "Zoe", { 0.16146f, 1.0f } },
    { "Zyra", { 0.14583f, 1.0f } } });
};