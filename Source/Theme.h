#pragma once

#include <juce_gui_basics/juce_gui_basics.h>

#ifndef ORACLEE_VERSION
 #define ORACLEE_VERSION "dev"
#endif

// oraclee visual identity - same family as ravenn: navy steel, brushed metal,
// electric-blue accents, letter-spaced capitals, bracket-cornered panels.
// Every colour can be changed live from the Ecosysteme hub (see external/eco_skin).
// X (name, default ARGB, label, group) - the editor declares them to the skin and copies
// the skin's values back into these variables when it changes.
#define ORACLEE_COLOURS(X) \
    X (bg,       0xff060a11, "Fond",                 "Fond") \
    X (bgTop,    0xff0b1220, "Dégradé haut",         "Fond") \
    X (bgBottom, 0xff04070c, "Dégradé bas",          "Fond") \
    X (mist,     0xff2a4a7a, "Brume",                "Fond") \
    X (bg2,      0xff080d16, "Fond 2",               "Fond") \
    X (panel,    0xff0b111c, "Panneaux",             "Panneaux") \
    X (panel2,   0xff101826, "Boutons",              "Panneaux") \
    X (panel3,   0xff172234, "Bouton enfoncé",       "Panneaux") \
    X (line,     0xff1c2a3e, "Lignes",               "Panneaux") \
    X (frame,    0xff2b3d57, "Cadres",               "Panneaux") \
    X (text,     0xffdbe6f5, "Texte",                "Texte") \
    X (dim,      0xff7d8ea8, "Texte secondaire",     "Texte") \
    X (faint,    0xff3a4b64, "Texte désactivé",      "Texte") \
    X (accent,   0xff3f8cff, "Accent",               "Accents") \
    X (accent2,  0xff7cc4ff, "Accent clair",         "Accents") \
    X (layer0,   0xff62c6ff, "Piste 1",              "Pistes") \
    X (layer1,   0xff9a8cff, "Piste 2",              "Pistes") \
    X (layer2,   0xffffb35c, "Piste 3",              "Pistes") \
    X (layer3,   0xffff5f8f, "Piste 4",              "Pistes")

namespace theme
{
#define ORACLEE_DECLARE_COLOUR(name, argb, label, group) inline juce::Colour name { (juce::uint32) argb };
ORACLEE_COLOURS (ORACLEE_DECLARE_COLOUR)
#undef ORACLEE_DECLARE_COLOUR

inline juce::String fontFamily; // empty = system font
inline float fontScale = 1.0f;

inline juce::Colour layer (int t)
{
    switch (t)
    {
        case 0: return layer0;
        case 1: return layer1;
        case 2: return layer2;
        case 3: return layer3;
        default: return text;
    }
}

inline juce::Font font (float h, bool bold = false)
{
    const int style = bold ? juce::Font::bold : juce::Font::plain;
    if (fontFamily.isEmpty()) return juce::Font (juce::FontOptions (h * fontScale, style));
    return juce::Font (juce::FontOptions (fontFamily, h * fontScale, style));
}

// toUpperCase that also handles French accents (é -> É ...)
inline juce::String upper (const juce::String& s)
{
    auto r = s.toUpperCase();
    const char* pairs[][2] = { { "é", "É" }, { "è", "È" }, { "ê", "Ê" }, { "à", "À" }, { "â", "Â" }, { "ô", "Ô" },
                               { "û", "Û" }, { "ù", "Ù" }, { "ç", "Ç" }, { "ë", "Ë" }, { "ï", "Ï" }, { "î", "Î" } };
    for (auto& p : pairs)
        r = r.replace (juce::String::fromUTF8 (p[0]), juce::String::fromUTF8 (p[1]));
    return r;
}

// letter-spaced capitals, like the ravenn headings
inline juce::Font spaced (float h, float kerning = 0.22f, bool bold = true)
{
    auto f = font (h, bold);
    f.setExtraKerningFactor (kerning);
    return f;
}

// "◆ TITLE ———" section header + bracket corners
inline void drawPanel (juce::Graphics& g, juce::Rectangle<float> r, const juce::String& title)
{
    g.setColour (panel.withAlpha (0.78f));
    g.fillRect (r);
    g.setColour (line.withAlpha (0.9f));
    g.drawRect (r, 1.0f);
    const float c = 12.0f;
    g.setColour (frame.brighter (0.25f));
    auto corner = [&] (float x, float y, float dx, float dy)
    {
        g.drawLine (x, y, x + dx * c, y, 1.6f);
        g.drawLine (x, y, x, y + dy * c, 1.6f);
    };
    corner (r.getX(), r.getY(), 1, 1);
    corner (r.getRight(), r.getY(), -1, 1);
    corner (r.getX(), r.getBottom(), 1, -1);
    corner (r.getRight(), r.getBottom(), -1, -1);
    if (title.isNotEmpty())
    {
        const float ty = r.getY() + 22.0f;
        juce::Path d;
        d.addQuadrilateral (r.getX() + 18.0f, ty - 4.0f, r.getX() + 22.0f, ty, r.getX() + 18.0f, ty + 4.0f, r.getX() + 14.0f, ty);
        g.setColour (accent);
        g.fillPath (d);
        g.setColour (text);
        const auto f = spaced (12.5f, 0.32f);
        g.setFont (f);
        g.drawText (title, (int) r.getX() + 30, (int) ty - 9, 400, 18, juce::Justification::centredLeft);
        const float tw = juce::GlyphArrangement::getStringWidth (f, title) + 44.0f;
        g.setColour (line.brighter (0.15f));
        g.drawHorizontalLine ((int) ty, r.getX() + tw, r.getRight() - 16.0f);
    }
}
} // namespace theme
