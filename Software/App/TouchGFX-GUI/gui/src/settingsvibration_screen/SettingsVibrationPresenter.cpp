#include <gui/settingsvibration_screen/SettingsVibrationView.hpp>
#include <gui/settingsvibration_screen/SettingsVibrationPresenter.hpp>

SettingsVibrationPresenter::SettingsVibrationPresenter(SettingsVibrationView& v)
    : view(v)
{

}

void SettingsVibrationPresenter::activate()
{
    // Reset idle timer
    model->resetIdleTimer();

    view.setButtons(model->getLocalSettings().vibro.buttons);
    view.setMsgCalls(model->getLocalSettings().vibro.msgCalls);
    view.setAlerts(model->getLocalSettings().vibro.alerts);
}

void SettingsVibrationPresenter::deactivate()
{

}

uint8_t SettingsVibrationPresenter::strength() const
{
    return model->getLocalSettings().vibrationStrength;
}

void SettingsVibrationPresenter::previewStrength(uint8_t value)
{
    model->resetIdleTimer();
    model->previewVibration(value);
}

void SettingsVibrationPresenter::saveStrength(uint8_t value)
{
    auto settings = model->getLocalSettings();
    settings.vibrationStrength = value;
    model->saveLocalSettings(settings);
}

void SettingsVibrationPresenter::saveButtons(bool state)
{
    WatchSettingsLocal sett = model->getLocalSettings();
    sett.vibro.buttons = state;
    model->saveLocalSettings(sett);
}

void SettingsVibrationPresenter::saveMsgCalls(bool state)
{
    WatchSettingsLocal sett = model->getLocalSettings();
    sett.vibro.msgCalls = state;
    model->saveLocalSettings(sett);
}

void SettingsVibrationPresenter::saveAlerts(bool state)
{
    WatchSettingsLocal sett = model->getLocalSettings();
    sett.vibro.alerts = state;
    model->saveLocalSettings(sett);
}
