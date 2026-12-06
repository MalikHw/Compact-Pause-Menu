#include <Geode/Geode.hpp>
#include <Geode/modify/PauseLayer.hpp>

using namespace geode::prelude;

struct MyCustomPause : Modify<MyCustomPause, PauseLayer> {
    void customSetup() {
        PauseLayer::customSetup();

        auto layerSize = this->getContentSize();
        auto oldMenu = m_mainLayer->getChildByID("center-button-menu");

        auto newMenu = CCMenu::create();
        newMenu->setID("my-compact-menu"_spr);
        newMenu->setPosition({ layerSize.width * 0.08f, layerSize.height / 2 - 10.f });
        newMenu->setContentSize({ 60.f, 500.f });
        newMenu->ignoreAnchorPointForPosition(false);
        newMenu->setScale(0.5f);

        std::vector<std::string> buttonsToMove = {
            "exit-button",
            "options-button",
            "edit-button",
            "practice-button",
            "full-restart-button",
            "retry-button",
            "play-button"
        };

        for (auto const& id : buttonsToMove) {
            if (auto btn = m_mainLayer->getChildByIDRecursive(id)) {
                btn->retain();
                btn->removeFromParent();
                newMenu->addChild(btn);
                btn->release();

                btn->setZOrder(0);
            }
        }
        if (oldMenu) oldMenu->setVisible(false);
        if (auto rightMenu = m_mainLayer->getChildByID("right-button-menu")) rightMenu->updateLayout();

        auto layout = AxisLayout::create(Axis::Column);
        layout->setGap(10.f);
        layout->setAxisAlignment(AxisAlignment::Center);
        layout->setCrossAxisAlignment(AxisAlignment::Center);
        layout->setAutoScale(false);
        newMenu->setLayout(layout);
        newMenu->updateLayout();
        this->addChild(newMenu);
    }
};
