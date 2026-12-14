#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/ui/TextInput.hpp>
#include <algorithm>
#include <cctype>
#include <optional>
#include <string>

using namespace geode::prelude;

namespace gdai {
    constexpr int BLOCK = 1;
    constexpr int SPIKE = 8;

    enum class Pattern {
        Platform, Stairs, SpikeRun, Pillars, GapJumps, WaveCorridor, Tunnel
    };

    static std::string lower(std::string value) {
        std::transform(value.begin(), value.end(), value.begin(),
            [](unsigned char c) { return static_cast<char>(std::tolower(c)); });
        return value;
    }

    // Offline, deterministic instruction-to-pattern routing.
    // This is intentionally transparent; it is not a neural language model.
    static std::optional<Pattern> interpret(std::string const& raw) {
        auto prompt = lower(raw);
        if (prompt.find("wave") != std::string::npos ||
            prompt.find("corridor") != std::string::npos) return Pattern::WaveCorridor;
        if (prompt.find("tunnel") != std::string::npos ||
            prompt.find("ceiling") != std::string::npos) return Pattern::Tunnel;
        if (prompt.find("gap") != std::string::npos ||
            prompt.find("jump") != std::string::npos ||
            prompt.find("landing") != std::string::npos) return Pattern::GapJumps;
        if (prompt.find("pillar") != std::string::npos ||
            prompt.find("column") != std::string::npos) return Pattern::Pillars;
        if (prompt.find("spike") != std::string::npos ||
            prompt.find("demon") != std::string::npos ||
            prompt.find("hazard") != std::string::npos ||
            prompt.find("hard") != std::string::npos) return Pattern::SpikeRun;
        if (prompt.find("stair") != std::string::npos ||
            prompt.find("step") != std::string::npos ||
            prompt.find("rise") != std::string::npos) return Pattern::Stairs;
        if (prompt.find("platform") != std::string::npos ||
            prompt.find("floor") != std::string::npos ||
            prompt.find("bridge") != std::string::npos ||
            prompt.find("easy") != std::string::npos) return Pattern::Platform;
        return std::nullopt;
    }
}

class $modify(GDAIEditorUI, EditorUI) {
    struct Fields {
        geode::TextInput* promptInput = nullptr;
    };

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto menu = CCMenu::create();
        menu->setID("gdai-main-menu"_spr);
        auto size = CCDirector::sharedDirector()->getWinSize();
        menu->setPosition({ 42.f, size.height - 38.f });
        menu->setZOrder(10000);

        auto title = CCLabelBMFont::create("AI", "bigFont.fnt");
        title->setScale(.65f);
        auto item = CCMenuItemSpriteExtra::create(
            title, this, menu_selector(GDAIEditorUI::openPanel)
        );
        item->setID("gdai-open"_spr);
        menu->addChild(item);
        this->addChild(menu, 10000);
        return true;
    }

    void openPanel(CCObject*) {
        closePanel(nullptr);

        auto panel = CCMenu::create();
        panel->setID("gdai-actions"_spr);
        panel->setPosition({ 105.f, 44.f });
        panel->setZOrder(10001);

        auto add = [this, panel](char const* text, SEL_MenuHandler callback, float x) {
            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            label->setScale(.38f);
            auto button = CCMenuItemSpriteExtra::create(label, this, callback);
            button->setPosition({ x, 0.f });
            panel->addChild(button);
        };

        add("ASK", menu_selector(GDAIEditorUI::openPrompt), -78.f);
        add("PLATFORM", menu_selector(GDAIEditorUI::makePlatform), 0.f);
        add("STAIRS", menu_selector(GDAIEditorUI::makeStairs), 88.f);
        add("SPIKES", menu_selector(GDAIEditorUI::makeSpikeRun), 164.f);
        add("MORE", menu_selector(GDAIEditorUI::openMore), 230.f);
        add("X", menu_selector(GDAIEditorUI::closePanel), 278.f);
        this->addChild(panel, 10001);
    }

    void openMore(CCObject*) {
        if (auto old = this->getChildByID("gdai-more"_spr)) old->removeFromParent();
        auto panel = CCMenu::create();
        panel->setID("gdai-more"_spr);
        panel->setPosition({ 120.f, 70.f });
        panel->setZOrder(10002);

        auto add = [this, panel](char const* text, SEL_MenuHandler callback, float x, float y) {
            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            label->setScale(.32f);
            auto button = CCMenuItemSpriteExtra::create(label, this, callback);
            button->setPosition({ x, y });
            panel->addChild(button);
        };
        add("PILLARS", menu_selector(GDAIEditorUI::makePillars), -75.f, 14.f);
        add("GAPS", menu_selector(GDAIEditorUI::makeGapJumps), 0.f, 14.f);
        add("WAVE", menu_selector(GDAIEditorUI::makeWave), 70.f, 14.f);
        add("TUNNEL", menu_selector(GDAIEditorUI::makeTunnel), 150.f, 14.f);
        add("STATS", menu_selector(GDAIEditorUI::showStats), -35.f, -18.f);
        add("HIDE", menu_selector(GDAIEditorUI::closeMore), 65.f, -18.f);
        this->addChild(panel, 10002);
    }

    void closePanel(CCObject*) {
        if (auto n = this->getChildByID("gdai-actions"_spr)) n->removeFromParent();
        if (auto n = this->getChildByID("gdai-more"_spr)) n->removeFromParent();
        closePrompt(nullptr);
    }
    void closeMore(CCObject*) {
        if (auto n = this->getChildByID("gdai-more"_spr)) n->removeFromParent();
    }

    void openPrompt(CCObject*) {
        closePrompt(nullptr);

        auto size = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCNode::create();
        panel->setID("gdai-prompt"_spr);
        panel->setPosition({ size.width * .5f, size.height * .5f });
        panel->setZOrder(10003);

        auto title = CCLabelBMFont::create("DESCRIBE A PATTERN", "bigFont.fnt");
        title->setScale(.48f);
        title->setPosition({ 0.f, 42.f });
        panel->addChild(title);

        auto hint = CCLabelBMFont::create(
            "Try: platform, stairs, spikes, pillars, gaps, wave, or tunnel",
            "bigFont.fnt"
        );
        hint->setScale(.28f);
        hint->setPosition({ 0.f, 19.f });
        panel->addChild(hint);

        m_fields->promptInput = geode::TextInput::create(230.f, "Describe the layout");
        m_fields->promptInput->setID("gdai-prompt-input"_spr);
        m_fields->promptInput->setCommonFilter(geode::CommonFilter::Any);
        m_fields->promptInput->setMaxCharCount(80);
        m_fields->promptInput->setPosition({ 0.f, -8.f });
        panel->addChild(m_fields->promptInput);

        auto buttons = CCMenu::create();
        buttons->setPosition({ 0.f, -48.f });
        panel->addChild(buttons);

        auto addButton = [this, buttons](char const* text, SEL_MenuHandler callback, float x) {
            auto label = CCLabelBMFont::create(text, "bigFont.fnt");
            label->setScale(.38f);
            auto button = CCMenuItemSpriteExtra::create(label, this, callback);
            button->setPosition({ x, 0.f });
            buttons->addChild(button);
        };
        addButton("GENERATE", menu_selector(GDAIEditorUI::generatePrompt), -58.f);
        addButton("CANCEL", menu_selector(GDAIEditorUI::closePrompt), 58.f);

        this->addChild(panel, 10003);
        m_fields->promptInput->focus();
    }

    void closePrompt(CCObject*) {
        if (m_fields->promptInput) {
            m_fields->promptInput->defocus();
            m_fields->promptInput = nullptr;
        }
        if (auto panel = this->getChildByID("gdai-prompt"_spr)) {
            panel->removeFromParent();
        }
    }

    void generatePrompt(CCObject*) {
        if (!m_fields->promptInput) return;
        auto prompt = std::string(m_fields->promptInput->getString().c_str());
        auto pattern = gdai::interpret(prompt);
        closePrompt(nullptr);

        if (!pattern) {
            FLAlertLayer::create(
                "GD EDITOR AI",
                "I could not match that request to a pattern. Try platform, stairs, spikes, pillars, gaps, wave, or tunnel.",
                "OK"
            )->show();
            return;
        }
        build(*pattern);
    }

    void makePlatform(CCObject*) { build(gdai::Pattern::Platform); }
    void makeStairs(CCObject*) { build(gdai::Pattern::Stairs); }
    void makeSpikeRun(CCObject*) { build(gdai::Pattern::SpikeRun); }
    void makePillars(CCObject*) { build(gdai::Pattern::Pillars); }
    void makeGapJumps(CCObject*) { build(gdai::Pattern::GapJumps); }
    void makeWave(CCObject*) { build(gdai::Pattern::WaveCorridor); }
    void makeTunnel(CCObject*) { build(gdai::Pattern::Tunnel); }

    void showStats(CCObject*) {
        auto countFor = [](gdai::Pattern pattern) {
            auto key = std::string("pattern-count-") + std::to_string(static_cast<int>(pattern));
            return Mod::get()->getSavedValue<int>(key, 0);
        };
        auto total = Mod::get()->getSavedValue<int>("total-objects-placed", 0);
        FLAlertLayer::create(
            "LOCAL USAGE",
            fmt::format(
                "Objects generated: {}\n\nPlatforms: {}  Stairs: {}  Spike runs: {}\nPillars: {}  Gap jumps: {}  Wave: {}  Tunnels: {}",
                total,
                countFor(gdai::Pattern::Platform),
                countFor(gdai::Pattern::Stairs),
                countFor(gdai::Pattern::SpikeRun),
                countFor(gdai::Pattern::Pillars),
                countFor(gdai::Pattern::GapJumps),
                countFor(gdai::Pattern::WaveCorridor),
                countFor(gdai::Pattern::Tunnel)
            ),
            "OK"
        )->show();
    }

    void build(gdai::Pattern pattern) {
        auto visible = CCDirector::sharedDirector()->getWinSize();
        auto anchor = m_editorLayer->convertToNodeSpace({
            visible.width * .5f, visible.height * .5f
        });
        anchor = this->getGridSnappedPos(anchor);
        float x0 = std::max(0.f, anchor.x - 105.f);
        float y0 = anchor.y - 35.f;
        int placed = 0;

        auto put = [this, &placed](int id, float x, float y, float rotation = 0.f) {
            auto object = this->createObject(id, { x, y });
            if (!object) return;
            if (rotation != 0.f) object->setRotation(rotation);
            ++placed;
        };

        switch (pattern) {
            case gdai::Pattern::Platform:
                for (int i = 0; i < 7; ++i) put(gdai::BLOCK, x0 + i * 30.f, y0);
                break;
            case gdai::Pattern::Stairs:
                for (int i = 0; i < 6; ++i) put(gdai::BLOCK, x0 + i * 30.f, y0 + i * 30.f);
                break;
            case gdai::Pattern::SpikeRun:
                for (int i = 0; i < 7; ++i) {
                    put(gdai::BLOCK, x0 + i * 30.f, y0 - 30.f);
                    if (i == 1 || i == 3 || i == 5) put(gdai::SPIKE, x0 + i * 30.f, y0);
                }
                break;
            case gdai::Pattern::Pillars:
                for (int i = 0; i < 6; ++i) {
                    put(gdai::BLOCK, x0 + i * 36.f, y0);
                    put(gdai::BLOCK, x0 + i * 36.f, y0 + ((i % 2) ? 30.f : 60.f));
                }
                break;
            case gdai::Pattern::GapJumps:
                for (int i = 0; i < 4; ++i) {
                    float x = x0 + i * 66.f;
                    put(gdai::BLOCK, x, y0);
                    put(gdai::BLOCK, x + 30.f, y0);
                }
                break;
            case gdai::Pattern::WaveCorridor:
                for (int i = 0; i < 7; ++i) {
                    put(gdai::BLOCK, x0 + i * 30.f, y0 - ((i % 2) ? 30.f : 0.f));
                    put(gdai::BLOCK, x0 + i * 30.f, y0 + 90.f + ((i % 2) ? 0.f : 30.f));
                }
                break;
            case gdai::Pattern::Tunnel:
                for (int i = 0; i < 7; ++i) {
                    put(gdai::BLOCK, x0 + i * 30.f, y0 - 30.f);
                    put(gdai::BLOCK, x0 + i * 30.f, y0 + 60.f);
                }
                break;
        }

        if (placed > 0) {
            auto key = std::string("pattern-count-") + std::to_string(static_cast<int>(pattern));
            auto count = Mod::get()->getSavedValue<int>(key, 0);
            Mod::get()->setSavedValue<int>(key, count + 1);
            Mod::get()->setSavedValue<int>("total-objects-placed",
                Mod::get()->getSavedValue<int>("total-objects-placed", 0) + placed);
            Mod::get()->setSavedValue<int>("last-pattern", static_cast<int>(pattern));

            FLAlertLayer::create(
                "GD EDITOR AI",
                fmt::format("<cg>Generated {} objects.</c>\nPattern saved in local usage memory.\n\nInspect the result before saving your level. Use Undo if needed.", placed),
                "OK"
            )->show();
        } else {
            FLAlertLayer::create(
                "GD EDITOR AI",
                "No objects were created. Confirm that you are in an editable level.",
                "OK"
            )->show();
        }
    }
};

$on_mod(Loaded) {
    log::info("GD Editor AI v0.5.0 loaded.");
}
