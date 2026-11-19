#pragma once
// Compatibilité JUCE 7 (compilation Windows MinGW) / JUCE 8 (compilation officielle)
#include <juce_graphics/juce_graphics.h>
#if JUCE_MAJOR_VERSION < 8
namespace juce
{
    inline Font FontOptions (float size, int style = Font::plain) { return Font (size, style); }
    inline Font FontOptions (const String& name, float size, int style) { return Font (name, size, style); }
}
namespace durumcompat { inline float stringWidth (const juce::Font& f, const juce::String& s) { return f.getStringWidthFloat (s); } }
#else
namespace durumcompat { inline float stringWidth (const juce::Font& f, const juce::String& s) { return juce::GlyphArrangement::getStringWidth (f, s); } }
#endif
