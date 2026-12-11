
#include <Geode/Geode.hpp>
#include <Geode/ui/Popup.hpp>
#include <Geode/modify/EditorUI.hpp>
#include <Geode/cocos/touch_dispatcher/CCTouchDispatcher.h>
#include <Geode/cocos/touch_dispatcher/CCTouchDelegateProtocol.h>

#include <algorithm>

using namespace geode::prelude;

// Окно Template Studio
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
        subtitle->setPosition({size.width / 2, size.height - 45.f});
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
            "Template Studio prototype",
            "chatFont.fnt"
        );

        note->setScale(0.34f);
        note->setColor({165, 180, 198});
        note->setPosition({size.width / 2, 22.f});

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

// Плавающая перемещаемая кнопка
class FloatingTemplateButton final
    : public CCNode,
      public CCTouchDelegate {

    bool m_tracking = false;
    bool m_dragged = false;

    CCPoint m_startWorld;
    CCPoint m_lastWorld;

public:
    static FloatingTemplateButton* create() {
        auto ret = new FloatingTemplateButton();

        if (ret->init()) {
            ret->autorelease();
            return ret;
        }

        delete ret;
        return nullptr;
    }

    bool init() {
        if (!CCNode::init())
            return false;

        setContentSize({46.f, 46.f});
        setAnchorPoint({0.5f, 0.5f});

        // Внешняя рамка
        auto border = CCLayerColor::create(
            ccColor4B{8, 24, 42, 245},
            46.f,
            46.f
        );

        addChild(border);

        // Голубая внутренняя часть
        auto background = CCLayerColor::create(
            ccColor4B{20, 175, 205, 255},
            40.f,
            40.f
        );

        background->setPosition({3.f, 3.f});
        border->addChild(background);

        // Буква на кнопке
        auto text = CCLabelBMFont::create(
            "T",
            "bigFont.fnt"
        );

        text->setScale(0.8f);
        text->setPosition({23.f, 23.f});
        addChild(text);

        return true;
    }

    void onEnter() override {
        CCNode::onEnter();

        CCTouchDispatcher::get()->addTargetedDelegate(
            this,
            -500,
            true
        );
    }

    void onExit() override {
        CCTouchDispatcher::get()->removeDelegate(this);

        CCNode::onExit();
    }

    bool ccTouchBegan(
        CCTouch* touch,
        CCEvent* event
    ) override {

        if (!getParent())
            return false;

        auto point = getParent()->convertToNodeSpace(
            touch->getLocation()
        );

        if (!boundingBox().containsPoint(point))
            return false;

        m_tracking = true;
        m_dragged = false;

        m_startWorld = touch->getLocation();
        m_lastWorld = m_startWorld;

        return true;
    }

    void ccTouchMoved(
        CCTouch* touch,
        CCEvent* event
    ) override {

        if (!m_tracking || !getParent())
            return;

        auto world = touch->getLocation();

        float dx = world.x - m_startWorld.x;
        float dy = world.y - m_startWorld.y;

        if (dx * dx + dy * dy > 64.f)
            m_dragged = true;

        auto parent = getParent();

        auto current = parent->convertToNodeSpace(world);
        auto previous = parent->convertToNodeSpace(m_lastWorld);

        float x = getPositionX() + current.x - previous.x;
        float y = getPositionY() + current.y - previous.y;

        auto parentSize = parent->getContentSize();

        float halfW = getContentSize().width / 2.f;
        float halfH = getContentSize().height / 2.f;

        x = std::clamp(x, halfW, parentSize.width - halfW);
        y = std::clamp(y, halfH, parentSize.height - halfH);

        setPosition({x, y});

        m_lastWorld = world;
    }

    void ccTouchEnded(
        CCTouch* touch,
        CCEvent* event
    ) override {

        if (!m_tracking)
            return;

        m_tracking = false;

        // Клик открывает библиотеку.
        // Перетаскивание ничего не открывает.
        if (!m_dragged) {
            auto popup = TemplateStudioPopup::create();

            if (popup)
                popup->show();
        }
    }

    void ccTouchCancelled(
        CCTouch* touch,
        CCEvent* event
    ) override {
        m_tracking = false;
    }
};

// Добавляем кнопку в редактор
struct $modify(TemplateStudioEditorUI, EditorUI) {

    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer))
            return false;

        auto button = FloatingTemplateButton::create();

        if (button) {
            auto size = this->getContentSize();

            button->setPosition({
                size.width - 34.f,
                size.height * 0.55f
            });

            this->addChild(button, 1000);
        }

        return true;
    }
};
