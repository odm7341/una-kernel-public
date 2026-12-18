#include <gui/settingsvibration_screen/SettingsVibrationView.hpp>

SettingsVibrationView::SettingsVibrationView()
{

}

void SettingsVibrationView::setupScreen()
{
    SettingsVibrationViewBase::setupScreen();

    menu.setTitle(T_TEXT_VIBRATION_UC);

    menu.setNumberOfItems(Gui::Config::Menu::Top::Settings::Vibration::ID_COUNT);

    MenuItemSelected *pS = nullptr;

    // BUTTONS
    pS = menu.getSelectedItem(Gui::Config::Menu::Top::Settings::Vibration::ID_BUTTONS);
    pS->configToggle(T_TEXT_BUTTONS);
    pS->setMsgTypedTextId(T_TMP_SEMIBOLD_25);
    setButtons(mButtons);

    // MSG_AND_CALLS
    pS = menu.getSelectedItem(Gui::Config::Menu::Top::Settings::Vibration::ID_MSG_AND_CALLS);
    pS->configToggle(T_TEXT_MSG_DOT_AND_BR_CALLS);
    pS->setMsgTypedTextId(T_TMP_SEMIBOLD_25);
    setMsgCalls(mMsgCalls);

    // ALERTS
    pS = menu.getSelectedItem(Gui::Config::Menu::Top::Settings::Vibration::ID_ALERTS);
    pS->configToggle(T_TEXT_ALERTS);
    pS->setMsgTypedTextId(T_TMP_SEMIBOLD_25);
    setAlerts(mAlerts);

    mEditingStrength = false;
    mStrength = presenter->strength();
    showStrength();
}

void SettingsVibrationView::showStrength()
{
    constexpr auto id = Gui::Config::Menu::Top::Settings::Vibration::ID_STRENGTH;
    auto* selected = menu.getSelectedItem(id);
    auto* other = menu.getNotSelectedItem(id);
    touchgfx::Unicode::UnicodeChar label[32];
    const char* text = "Strength";
    if (mEditingStrength) {
        switch (mStrength) {
            case 25: text = "Extra soft"; break;
            case 50: text = "Soft"; break;
            case 75: text = "Medium"; break;
            case 100: text = "Strong"; break;
        }
    }
    touchgfx::Unicode::UnicodeChar name[16];
    touchgfx::Unicode::fromUTF8(reinterpret_cast<const uint8_t*>(text), name, 16);
    touchgfx::Unicode::snprintf(label, 32, "%s %d%%", name, static_cast<int>(mStrength));
    selected->config(label);
    selected->setMsgTypedTextId(T_TMP_SEMIBOLD_20);
    other->config(label);
    other->setMsgTypedTextId(T_TMP_SEMIBOLD_20);
    menu.invalidate();
}

void SettingsVibrationView::tearDownScreen()
{
    SettingsVibrationViewBase::tearDownScreen();
}

void SettingsVibrationView::setButtons(bool state)
{
    mButtons = state;

    MenuItemSelected *pS = nullptr;
    MenuItemNotSelected *pN = nullptr;
    pS = menu.getSelectedItem(Gui::Config::Menu::Top::Settings::Vibration::ID_BUTTONS);
    pN = menu.getNotSelectedItem(Gui::Config::Menu::Top::Settings::Vibration::ID_BUTTONS);

    pS->setToggle(mButtons);

    pN->configTip(T_TEXT_BUTTONS, state ? T_TEXT_ON_UC : T_TEXT_OFF_UC);
    pN->setTipColor(state ? Gui::Config::Color::MENU_NOT_SELECTED_TIP_ON : Gui::Config::Color::MENU_NOT_SELECTED_TIP_OFF);

    menu.invalidate();
}

void SettingsVibrationView::setMsgCalls(bool state)
{
    mMsgCalls = state;

    MenuItemSelected *pS = nullptr;
    MenuItemNotSelected *pN = nullptr;
    pS = menu.getSelectedItem(Gui::Config::Menu::Top::Settings::Vibration::ID_MSG_AND_CALLS);
    pN = menu.getNotSelectedItem(Gui::Config::Menu::Top::Settings::Vibration::ID_MSG_AND_CALLS);

    pS->setToggle(mMsgCalls);

    pN->configTip(T_TEXT_MSG_DOT_AND_CALLS, state ? T_TEXT_ON_UC : T_TEXT_OFF_UC);
    pN->setTipColor(state ? Gui::Config::Color::MENU_NOT_SELECTED_TIP_ON : Gui::Config::Color::MENU_NOT_SELECTED_TIP_OFF);

    menu.invalidate();
}

void SettingsVibrationView::setAlerts(bool state)
{
    mAlerts = state;

    MenuItemSelected *pS = nullptr;
    MenuItemNotSelected *pN = nullptr;
    pS = menu.getSelectedItem(Gui::Config::Menu::Top::Settings::Vibration::ID_ALERTS);
    pN = menu.getNotSelectedItem(Gui::Config::Menu::Top::Settings::Vibration::ID_ALERTS);

    pS->setToggle(mAlerts);

    pN->configTip(T_TEXT_ALERTS, state ? T_TEXT_ON_UC : T_TEXT_OFF_UC);
    pN->setTipColor(state ? Gui::Config::Color::MENU_NOT_SELECTED_TIP_ON : Gui::Config::Color::MENU_NOT_SELECTED_TIP_OFF);

    menu.invalidate();
}

void SettingsVibrationView::handleKeyEvent(uint8_t key)
{
    if (mEditingStrength) {
        if (key == Gui::Config::Button::L1 || key == Gui::Config::Button::L2) {
            if (key == Gui::Config::Button::L1) {
                mStrength = mStrength == 100 ? 25 : mStrength + 25;
            } else {
                mStrength = mStrength == 25 ? 100 : mStrength - 25;
            }
            presenter->previewStrength(mStrength);
        } else if (key == Gui::Config::Button::R1 || key == Gui::Config::Button::R2) {
            if (key == Gui::Config::Button::R1) presenter->saveStrength(mStrength);
            else mStrength = presenter->strength();
            mEditingStrength = false;
        }
        showStrength();
        return;
    }
    if (key == Gui::Config::Button::L1) {
        menu.selectPrev();
    }

    if (key == Gui::Config::Button::L2) {
        menu.selectNext();
    }

    if (key == Gui::Config::Button::R1) {
        uint32_t id = menu.getSelectedItem();

        switch (id) {
            case Gui::Config::Menu::Top::Settings::Vibration::ID_STRENGTH:
                mEditingStrength = true;
                showStrength();
                presenter->previewStrength(mStrength);
                break;
            case Gui::Config::Menu::Top::Settings::Vibration::ID_BUTTONS:
                mButtons = !mButtons;
                setButtons(mButtons);
                presenter->saveButtons(mButtons);
                break;
            case Gui::Config::Menu::Top::Settings::Vibration::ID_MSG_AND_CALLS:
                mMsgCalls = !mMsgCalls;
                setMsgCalls(mMsgCalls);
                presenter->saveMsgCalls(mMsgCalls);
                break;
            case Gui::Config::Menu::Top::Settings::Vibration::ID_ALERTS:
                mAlerts = !mAlerts;
                setAlerts(mAlerts);
                presenter->saveAlerts(mAlerts);
                break;
            default:
                break;
        };
    }

    if (key == Gui::Config::Button::R2) {
        application().gotoSettingsScreenNoTransition();
    }
}
