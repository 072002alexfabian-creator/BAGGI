#pragma once
#include "Processor.h"

// header/bottom/on solo se usan en los temas tricolor (0 = no hay franjas).
struct Theme { const char* name; juce::uint32 bg, panel, screen, accent, ghost, text, knob, header = 0, bottom = 0, on = 0; };

inline const std::array<Theme, 9> themes {{
    { "Tricolor", 0xfffbf99a, 0xffa9d3fd, 0xfffcfbc8, 0xff17692a, 0xffa9cf8f, 0xff14212e, 0xff3c4656, 0xff77e077, 0xff7fbfff, 0xff86e086 },
    { "Lavanda",  0xffa690ba, 0xffcfc2dc, 0xffded5e8, 0xff8c1f58, 0xffb39fc6, 0xff241d2c, 0xff8a7a9c },
    { "Amarillo", 0xfff6e7a6, 0xfffdf6d6, 0xfffffbe8, 0xff9a6a12, 0xffe6d38a, 0xff342d17, 0xffe9d57e },
    { "Plomo",    0xffb9bdc3, 0xffdcdfe3, 0xffeceef1, 0xff3f5f87, 0xffb0b7c1, 0xff23272d, 0xff9aa0a9 },
    { "Salvia",   0xff97b3ae, 0xffd2e0d3, 0xfff0eeea, 0xff8f4535, 0xff9fbab4, 0xff1f302d, 0xff97b3ae },
    { "Coral",    0xfff2c3b9, 0xfff0ddd6, 0xfffaf2ee, 0xff8e3a2c, 0xffe5a89b, 0xff3d241f, 0xffe3a294 },
    { "Perla",    0xffd6cbbf, 0xfff0eeea, 0xfffaf9f7, 0xff55706b, 0xffd6cbbf, 0xff2f3030, 0xffc4b8aa },
    { "Atardecer", 0xffffe3b0, 0xfffbd0c4, 0xfffff6e6, 0xff8a2f55, 0xffe9b4a4, 0xff2d1a2b, 0xff4a3550, 0xffff9d8a, 0xffc3a6f0, 0xffffc45c },
    { "Menta Sol", 0xfffff0f3, 0xffc9efe6, 0xfffffdf5, 0xff0f6b62, 0xffa6d9cd, 0xff14302e, 0xff2f4f52, 0xff5fd6c2, 0xffff9fbb, 0xffffd95a },
}};

class Look : public juce::LookAndFeel_V4
{
public:
    Look() { apply (themes[0]); }
    void apply (const Theme&);
    const Theme& theme() const { return *current; }
    void drawRotarySlider (juce::Graphics&, int, int, int, int, float, float, float, juce::Slider&) override;
    void drawButtonBackground (juce::Graphics&, juce::Button&, const juce::Colour&, bool, bool) override;
    juce::Font getTextButtonFont (juce::TextButton&, int) override { return juce::FontOptions (12.5f, juce::Font::bold); }

private:
    const Theme* current = &themes[0];
};

// Contenido a tamaño fijo; la ventana lo escala.
class ClipperPanel : public juce::Component, private juce::Timer
{
public:
    explicit ClipperPanel (ClipperProcessor&);
    ~ClipperPanel() override;
    void paint (juce::Graphics&) override;
    void resized() override;

private:
    using SA = juce::AudioProcessorValueTreeState::SliderAttachment;
    using BA = juce::AudioProcessorValueTreeState::ButtonAttachment;

    struct Knob
    {
        juce::Slider slider { juce::Slider::RotaryHorizontalVerticalDrag, juce::Slider::TextBoxBelow };
        juce::Label label;
        std::unique_ptr<SA> attachment;
    };
    struct Toggle { juce::TextButton button; std::unique_ptr<BA> attachment; };

    enum { drive, softness, ceiling, output, link, transient, sustain, attack, release, clip, sens, drummix, numKnobs };

    void timerCallback() override;
    void setTheme (int);
    void refresh();
    float value (const char* id) const { return proc.apvts.getRawParameterValue (id)->load(); }

    ClipperProcessor& proc;
    Look look;
    std::array<Knob, numKnobs> knobs;
    std::array<Toggle, 6> toggles; // drums, match, delta, bypass, cliplink, strict
    std::array<juce::TextButton, 3> modes;
    std::array<juce::TextButton, 9> swatches;
    juce::TextButton zoom;
    juce::TooltipWindow tooltips { this };
    juce::ComboBox os;
    std::unique_ptr<juce::AudioProcessorValueTreeState::ComboBoxAttachment> osAtt;
    juce::TextButton resetButton { "RESET MAX" };
    juce::Slider speed { juce::Slider::LinearHorizontal, juce::Slider::NoTextBox };

    std::array<ScopePoint, 480> history {};
    float shownIn = 0, shownOut = 0, shownTp = 0, shownClip = 0, liveIn = 0, liveOut = 0, liveGr = 0;
    int themeIndex = -1;
};

class ClipperEditor : public juce::AudioProcessorEditor
{
public:
    explicit ClipperEditor (ClipperProcessor&);
    void resized() override;
    void setScale (int percent);

private:
    ClipperProcessor& proc;
    ClipperPanel panel;
};
