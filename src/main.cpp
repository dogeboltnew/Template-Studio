
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/modify/EditorUI.hpp>

using namespace geode::prelude;

class TemplateStudioPopup final : public Popup {
protected:
    bool init() {
        if (!Popup::init(310.f, 230.f))
            return false;

        this->setTitle("Template Studio");

        auto size = m_mainLayer->getContentSize();

        auto subtitle = CCLabelBMFont::create(
            "LOCAL TEMPLATE LIBRARY",
            "bigFont.fnt"
        );
        subtitle->setScale(0.38f);
        subtitle->setColor({105, 190, 255});
        subtitle->setPosition({
            size.width / 2,
            size.height - 45.f
        });
        m_mainLayer->addChild(subtitle);

        const char* categories[] = {
            "CUBE",
            "SHIP",
            "WAVE",
            "UFO",
            "DECORATION"
        };

        for (int i = 0; i < 5; i++) {
            auto label = CCLabelBMFont::create(
                categories[i],
                "goldFont.fnt"
            );

            label->setScale(0.48f);
            label->setColor({205, 225, 245});

            label->setPosition({
                size.width / 2,
                size.height / 2 + 48.f - i * 29.f
            });

            m_mainLayer->addChild(label);
        }

        auto note = CCLabelBMFont::create(
            "Template Studio - prototype",
            "chatFont.fnt"
        );

        note->setScale(0.34f);
        note->setColor({165, 180, 198});
        note->setPosition({
            size.width / 2,
            22.f
        });

        m_mainLayer->addChild(note);

        return true;
    }

public:
    static TemplateStudioPopup* create() {
        auto ret = new TemplateStudioPopup();

        if (ret->init()) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }
};

struct $modify(TemplateStudioEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer))
            return false;

        auto sprite = CCSprite::createWithSpriteFrameName(
            "GJ_hammerIcon_001.png"
        );

        auto button = CCMenuItemSpriteExtra::create(
            sprite,
            this,
            menu_selector(TemplateStudioEditorUI::onTemplateStudio)
        );

        button->setID("template-studio-open-button");
        button->setPosition({28.f, 28.f});

        this->addChild(button, 100);

        return true;
    }

    void onTemplateStudio(CCObject*) {
        auto popup = TemplateStudioPopup::create();

        if (popup)
            popup->show();
    }
};
