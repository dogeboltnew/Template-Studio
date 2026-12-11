#include <Geode/Geode.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class TemplateStudioPopup final : public Popup<> {
protected:
    bool setup() override {
        this->setTitle("Template Studio");

        auto winSize = CCDirector::sharedDirector()->getWinSize();
        auto panel = CCScale9Sprite::create("GJ_square01.png");
        panel->setContentSize({ 270.f, 190.f });
        panel->setPosition(winSize / 2);
        panel->setColor({ 25, 38, 58 });
        panel->setOpacity(245);
        this->addChild(panel);

        auto subtitle = CCLabelBMFont::create(
            "LOCAL TEMPLATE LIBRARY", "bigFont.fnt"
        );
        subtitle->setScale(0.38f);
        subtitle->setColor({ 105, 190, 255 });
        subtitle->setPosition({ winSize.width / 2, winSize.height / 2 + 57.f });
        this->addChild(subtitle);

        const char* categories[] = { "CUBE", "SHIP", "WAVE", "UFO", "DECORATION" };
        for (int i = 0; i < 5; ++i) {
            auto label = CCLabelBMFont::create(categories[i], "goldFont.fnt");
            label->setScale(0.48f);
            label->setColor({ 205, 225, 245 });
            label->setPosition({
                winSize.width / 2,
                winSize.height / 2 + 25.f - static_cast<float>(i) * 29.f
            });
            this->addChild(label);
        }

        auto note = CCLabelBMFont::create(
            "Library UI prototype - object tools are not wired yet",
            "chatFont.fnt"
        );
        note->setScale(0.34f);
        note->setColor({ 165, 180, 198 });
        note->setPosition({ winSize.width / 2, winSize.height / 2 - 78.f });
        this->addChild(note);

        return true;
    }

public:
    static TemplateStudioPopup* create() {
        auto ret = new TemplateStudioPopup();
        if (ret->initAnchored(310.f, 230.f)) {
            ret->autorelease();
            return ret;
        }
        delete ret;
        return nullptr;
    }
};

struct $modify(TemplateStudioEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;

        auto button = CCMenuItemSpriteExtra::create(
            CCSprite::createWithSpriteFrameName("GJ_hammerIcon_001.png"),
            this,
            menu_selector(TemplateStudioEditorUI::onTemplateStudio)
        );
        button->setID("template-studio-open-button");

        if (auto menu = this->getChildByID("edit等")) {
            menu->addChild(button);
            menu->updateLayout();
        } else {
            // Keep the editor usable if the expected menu ID differs
            // between Geometry Dash / Geode binding versions.
            button->setPosition({ 25.f, 25.f });
            this->addChild(button, 100);
        }
        return true;
    }

    void onTemplateStudio(CCObject*) {
        TemplateStudioPopup::create()->show();
    }
};
