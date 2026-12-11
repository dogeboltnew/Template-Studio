        float dy = world.y - m_startWorld.y;
        if (dx * dx + dy * dy > 64.f) m_dragged = true;
        auto parent = getParent();
        auto current = parent->convertToNodeSpace(world);
        auto previous = parent->convertToNodeSpace(m_lastWorld);
        float x = getPositionX() + current.x - previous.x;
        float y = getPositionY() + current.y - previous.y;
        auto parentSize = parent->getContentSize();
        float halfW = getContentSize().width / 2.f;
        float halfH = getContentSize().height / 2.f;
        x = std::clamp(x,halfW,parentSize.width-halfW);
        y = std::clamp(y,halfH,parentSize.height-halfH);
        setPosition({x,y});
        m_lastWorld = world;
    }
    void ccTouchEnded(CCTouch*, CCEvent*) override {
        if (!m_tracking) return;
        m_tracking = false;
        if (!m_dragged) {
            auto popup = TemplateStudioPopup::create(m_editorUI);
            if (popup) popup->show();
        }
    }
    void ccTouchCancelled(CCTouch*, CCEvent*) override {
        m_tracking = false;
    }
};

struct $modify(TemplateStudioEditorUI, EditorUI) {
    bool init(LevelEditorLayer* layer) {
        if (!EditorUI::init(layer)) return false;
        auto button = FloatingTemplateButton::create(this);
        if (button) {
            auto size = this->getContentSize();
            button->setPosition({size.width-34.f,size.height*0.55f});
            this->addChild(button,1000);
        }
        return true;
    }
};
