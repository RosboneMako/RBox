/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>
#include "PluginProcessor.h"

struct t_PedVal 
{
    int Suffix; //0-none, 1-Hz, 2-%
    float Min;
    float Range;
    bool IsInt;
};

struct t_PedLook
{
    int Style; //0-
    juce::Colour ColText1;
    juce::Colour ColText2;
    juce::Colour ColBack1;
    juce::Colour ColBack2;
    float x;
    float y;
    float width;
    float height;
    float radius;

    int Gfx_Extra;
};

struct t_KnobCoors {
    float x;
    float y;
    float sizex;
    float sizey;
};

//R1.00 Create a new LnF class based on Juces LnF class.
class MakoLookAndFeel : public juce::LookAndFeel_V4
{
private:
    juce::Image imgSwitchOn;
    juce::Image imgSwitchOff;
    juce::Image imgGlassKnob1;
    juce::Image imgGlassKnob2;
    juce::Image imgGlassKnob3;  
    juce::Image imgKnob70_ampspec;
    juce::Image imgKnob70_white;
    juce::Image imgKnob70_plas_blk;
    juce::Image imgKnob70_plas_blu;
    juce::Image imgKnob70_plas_ora;
    juce::Image imgKnob70_plas_gry;
    juce::Image imgKnob70_plas_wht;
    juce::Image imgKnob70_glass_grey;
    juce::Image imgKnob70_glass_orange;        
    juce::Image imgKnob70_prec;
    juce::Image imgKnob70_prec_blk;
    juce::Image imgKnob70_clearhat;
    juce::Image imgKnob70_ampspecc;
    juce::Image imgKnob70_chrome;
    juce::Image imgKnob70_black;
    juce::Image imgKnob70_track5;
    juce::Image imgKnob70_TopHatAmp;

    //R4.00 Ten tick mark angles around a slider.
    float TICK_Angle[11] = { 8.79645920, 8.29380417, 7.79114914, 7.28849411, 6.78583908, 6.28318405, 5.78052902, 5.27787399, 4.77521896, 4.27256393, 3.76 };
    float TICK_Cos[11] = {};
    float TICK_Sin[11] = {};

    float Kpts[32];
    float Kpts2[8];
    float ARCpts[2][21];
    juce::Path pathKnob;
    juce::Path pathKnob2;


public:
       

    MakoLookAndFeel()
    {
        imgSwitchOn = juce::ImageCache::getFromMemory(BinaryData::tog_lr_on_png, BinaryData::tog_lr_on_pngSize);
        imgSwitchOff = juce::ImageCache::getFromMemory(BinaryData::tog_lr_off_png, BinaryData::tog_lr_off_pngSize);        
        imgGlassKnob1 = juce::ImageCache::getFromMemory(BinaryData::knob_glass_01sm_png, BinaryData::knob_glass_01sm_pngSize);
        imgGlassKnob2 = juce::ImageCache::getFromMemory(BinaryData::knob_glass_02sm_png, BinaryData::knob_glass_02sm_pngSize);
        imgGlassKnob3 = juce::ImageCache::getFromMemory(BinaryData::knob_glass_03sm_png, BinaryData::knob_glass_03sm_pngSize);
        imgKnob70_ampspec = juce::ImageCache::getFromMemory(BinaryData::knob_70_ampspec_png, BinaryData::knob_70_ampspec_pngSize);
        imgKnob70_white = juce::ImageCache::getFromMemory(BinaryData::knob_70_white_png, BinaryData::knob_70_white_pngSize);
        imgKnob70_plas_blk = juce::ImageCache::getFromMemory(BinaryData::knob_70_plastic_black_png, BinaryData::knob_70_plastic_black_pngSize);
        imgKnob70_plas_blu = juce::ImageCache::getFromMemory(BinaryData::knob_70_plastic_blue_png, BinaryData::knob_70_plastic_blue_pngSize);
        imgKnob70_plas_wht = juce::ImageCache::getFromMemory(BinaryData::knob_70_plastic_white_png, BinaryData::knob_70_plastic_white_pngSize);
        imgKnob70_plas_ora = juce::ImageCache::getFromMemory(BinaryData::knob_70_plastic_orange_png, BinaryData::knob_70_plastic_orange_pngSize);
        imgKnob70_plas_gry = juce::ImageCache::getFromMemory(BinaryData::knob_70_grey4_png, BinaryData::knob_70_grey4_pngSize);        
        imgKnob70_glass_grey = juce::ImageCache::getFromMemory(BinaryData::knob_70_glass_grey_png, BinaryData::knob_70_glass_grey_pngSize);
        imgKnob70_prec = juce::ImageCache::getFromMemory(BinaryData::knob_70_prec_01_png, BinaryData::knob_70_prec_01_pngSize);        
        imgKnob70_prec_blk = juce::ImageCache::getFromMemory(BinaryData::knob_70_prec_blk_png, BinaryData::knob_70_prec_blk_pngSize);
        imgKnob70_clearhat = juce::ImageCache::getFromMemory(BinaryData::knob_70_alp_03_png, BinaryData::knob_70_alp_03_pngSize);        
        imgKnob70_ampspecc = juce::ImageCache::getFromMemory(BinaryData::knob_70_ampspecc_png, BinaryData::knob_70_ampspecc_pngSize);
        imgKnob70_chrome = juce::ImageCache::getFromMemory(BinaryData::knob_70_chrome_png, BinaryData::knob_70_chrome_pngSize);
        imgKnob70_black = juce::ImageCache::getFromMemory(BinaryData::knob_70_black_png, BinaryData::knob_70_black_pngSize);
        imgKnob70_TopHatAmp = juce::ImageCache::getFromMemory(BinaryData::knob_hat_01_png, BinaryData::knob_hat_01_pngSize);
        imgKnob70_track5 = juce::ImageCache::getFromMemory(BinaryData::knob_track_05sm_png, BinaryData::knob_track_05sm_pngSize);


        //R1.00 Do some PRECALC on Sin/Cos since they are expensive on CPU.
        for (int t = 0; t < 11; t++)
        {
            TICK_Cos[t] = std::cosf(TICK_Angle[t]);
            TICK_Sin[t] = std::sinf(TICK_Angle[t]);
        }

        //R5.00 PreCalc some light points for arc light knobs.
        for (int t = 0; t < 21; t++)
        {
            ARCpts[0][t] = std::sinf(3.76991153f + (t * 0.2513273835f));
            ARCpts[1][t] = std::cosf(3.76991153f + (t * 0.2513273835f));
        }

        //R1.00 Define the Path points to make a knob (Style 3).
        Kpts[0] = -2.65325243300477f;
        Kpts[1] = 8.60001462363607f;
        Kpts[2] = 0.0f;
        Kpts[3] = 10.0f;
        Kpts[4] = 2.65277678639377f;
        Kpts[5] = 8.60016135439157f;
        Kpts[6] = 7.81826556234706f;
        Kpts[7] = 6.23495979109873f;
        Kpts[8] = 8.3778301945593f;
        Kpts[9] = 3.28815468479365f;
        Kpts[10] = 9.74931428347318f;
        Kpts[11] = -2.22505528067641f;
        Kpts[12] = 7.79431009355225f;
        Kpts[13] = -4.4998589050713f;
        Kpts[14] = 4.3390509473009f;
        Kpts[15] = -9.00958583269659f;
        Kpts[16] = 1.34161181197136f;
        Kpts[17] = -8.89944255254108f;
        Kpts[18] = -4.33855264588318f;
        Kpts[19] = -9.00982579958681f;
        Kpts[20] = -6.12133095297134f;
        Kpts[21] = -6.59767439058605f;
        Kpts[22] = -9.74919120703023f;
        Kpts[23] = -2.22559448434896f;
        Kpts[24] = -8.97486228392824f;
        Kpts[25] = .672195644527914f;
        Kpts[26] = -7.81861038843018f;
        Kpts[27] = 6.23452737534543f;
        Kpts[28] = -5.07025014121689f;
        Kpts[29] = 7.4358969536627f;
        Kpts[30] = -2.65325243300477f;
        Kpts[31] = 8.60001462363607f;

        //R1.00 Create the actual PATH for our KNOB style 3.
        pathKnob.startNewSubPath(Kpts[0], Kpts[1]);
        for (int t = 0; t < 32; t += 2)
        {
            pathKnob.lineTo(Kpts[t], Kpts[t + 1]);
        }
        pathKnob.closeSubPath();

        //R1.00 Recreate our points with smoothed corners.
        pathKnob = pathKnob.createPathWithRoundedCorners(4.0f);

        //R1.00 Create the actual PATH for our KNOB style 3.
        Kpts2[0] = .4f;   //.511043868049377f;
        Kpts2[1] = .9f;   //.911615565103518f;
        Kpts2[2] = -.4f;  //-.367576023998125f;
        Kpts2[3] = .9f;   // .929993476633965f;
        Kpts2[4] = -.2f;  // -.123284109548126f;
        Kpts2[5] = -.99f; // -.992371416523534f;
        Kpts2[6] = .2f;   // 7.63269396953827E-02f;
        Kpts2[7] = -.99f; // -.997082844239503f;
        pathKnob2.startNewSubPath(Kpts2[0], Kpts2[1]);
        for (int t = 0; t < 8; t += 2) pathKnob2.lineTo(Kpts2[t], Kpts2[t + 1]);        
        pathKnob2.closeSubPath();
    }

    void drawLinearSlider(juce::Graphics& g, int x, int y, int width, int height, float sliderPos, float minSliderPos, float maxSliderPos, juce::Slider::SliderStyle, juce::Slider& sld) override
    {
        int tY = y + 4;
        int tY2;
        int tHeight = height - 8;
        int xPos = sliderPos;// -2;

        juce::ColourGradient ColGrad;
        juce::Colour C1 = sld.findColour(juce::Slider::trackColourId);

        if (C1 == juce::Colour(0x1))
        {
            //R1.00 Are using this func to draw Switches (On (1)/Off(0) only).
            if (sld.getValue() < .5f)
                g.drawImageAt(imgSwitchOff, x, y);
            else
                g.drawImageAt(imgSwitchOn, x, y);
        }
        else
        {
            int xOff = (xPos - x);

            //R4.00 Bar Area /Setting.
            if (sld.hasKeyboardFocus(true))
            {
                g.setColour(juce::Colour(0xFF00FF00));
                g.fillRect(x + width + 3, tY, 4, 12);
            }
            else
            {
                ColGrad = juce::ColourGradient(juce::Colour(0xFFFF8000), 0.0f, tY, juce::Colour(0xFF803F00), 0.0f, tY + tHeight, false);
                g.setGradientFill(ColGrad);
            }
            g.fillRect(x, tY + 1, xOff, tHeight - 2);
            
            //R5.00 Setting fill.
            ColGrad = juce::ColourGradient(juce::Colour(0xFF505050), 0.0f, tY, juce::Colour(0xFF202020), 0.0f, tY + tHeight, false);
            g.setGradientFill(ColGrad);
            g.fillRect(x + xOff, tY + 1, width - xOff, tHeight - 2);

            //R4.00 Outline.
            //g.setColour(juce::Colour(0xFF606060));
            //g.drawRect(x - 1, tY, width + 2, tHeight);
            
            //R4.00 Tick Marks.
            g.setColour(juce::Colour(0xFFFFFFFF));
            int tY2 = tY + tHeight + 1;
            g.drawLine(x, tY2, x, tY2 + 3);
            g.drawLine(x + (width * .25f), tY2, x + (width * .25f), tY2 + 1);
            g.drawLine(x + (width * .50f), tY2, x + (width * .50f), tY2 + 3);
            g.drawLine(x + (width * .75f), tY2, x + (width * .75f), tY2 + 1);            
            g.drawLine(x + width, tY2, x + width, tY2 + 3);

        }
    }

    //R1.00 Override the Juce SLIDER drawing function so our code gets called instead of Juces code.
    void drawRotarySlider(juce::Graphics& g, int x, int y, int width, int height, float sliderPos, const float rotaryStartAngle, const float rotaryEndAngle, juce::Slider& sld) override
    {
        //R1.00 Most of these are from JUCE demo code. Could be reduced if not used.
        auto radius = (float)juce::jmin(width / 2, height / 2) - 4.0f;
        auto centreX = (float)x + (float)width * 0.5f;
        auto centreY = (float)y + (float)height * 0.5f;
        auto rx = centreX - radius;
        auto ry = centreY - radius;
        auto rw = radius * 2.0f;
        auto angle = rotaryStartAngle + sliderPos * (rotaryEndAngle - rotaryStartAngle);
        int tX;
        int tY;

        //R1.00 Mako Var defs.
        float sinA;
        float cosA;
        juce::ColourGradient ColGrad;
        int col;
        juce::Colour TickFinal = juce::Colour(0xFFE0E0E0);

        //R1.00 Defs here for future use and to make the code easier to read.
        //bool DrawKnob = true;
        //bool DrawKnobEdge = true;
        bool DrawKnobNotches = false;
        bool DrawGuitarStyle = false;
        //bool DrawTicks = true;        
        int TickStyle = 0;

        juce::Colour C1 = sld.findColour(juce::Slider::rotarySliderOutlineColourId);
        int Cx = C1.getBlue();
        switch (Cx)
        {
        case 0: //DRAWN - Grey Guitar Knob.
            TickFinal = juce::Colour(0xFFFFFFFF);
            TickStyle = 8;
            DrawGuitarStyle = true;
            ColGrad = juce::ColourGradient(juce::Colour(0xFF404040), 0.0f, y, juce::Colour(0xFF101010), 0.0f, y + height, false);
            g.setGradientFill(ColGrad);
            g.fillEllipse(rx, ry, rw, rw);
            break;
        case 1: //PLASTIC - White Game Button Knobs w/ Black ring.
            TickStyle = 1;
            TickFinal = juce::Colour(0xFF404040);
            g.drawImageAt(imgKnob70_white, x + 10, y + 2);
            break;
        case 2: //BLACK with Orange Ring (Speaker).
            TickFinal = juce::Colour(0xFFFFFFFF);
            g.drawImageAt(imgKnob70_prec, x + 9, y + 2);
            break;
        case 3: //WHITE - Small Shiny Plastic.
            TickStyle = 8;
            TickFinal = juce::Colour(0xFF000000);
            g.drawImageAt(imgKnob70_TopHatAmp, x + 9, y + 2);
            break;
        case 4: //TECHNO Dot Circle Ticks.
            TickStyle = 7;
            TickFinal = juce::Colour(0xFF40B0FF);   
            g.drawImageAt(imgKnob70_prec_blk, x + 10, y + 3);
            break;
        case 5: //GUITAR PEDAL KNOB - Dark Glass Grey with Guitar edges.
            DrawGuitarStyle = true;           
            TickStyle = 8;
            TickFinal = juce::Colour(0xFFFFFFFF);
            g.drawImageAt(imgKnob70_glass_grey, x + 9, y + 1);
            break;        
        case 6: //ROS AMP - Orange            
            TickFinal = juce::Colour(0xFFFF8000);
            g.drawImageAt(imgGlassKnob1, x + 10, y);
            break;
        case 7: //ROS AMP - Blue            
            TickFinal = juce::Colour(0xFF0080FF);
            g.drawImageAt(imgGlassKnob2, x + 10, y);
            break;
        case 8: //ROS AMP - Grey            
            TickFinal = juce::Colour(0xFFE0E0E0);
            g.drawImageAt(imgGlassKnob3, x + 10, y);
            break;
        case 9: //70 PLASTIC - Grey with BLUE cap.
            TickStyle = 8;
            TickFinal = juce::Colour(0xFFFFFFFF);
            g.drawImageAt(imgKnob70_plas_blu, x + 10, y + 3);
            break;
        case 10: //70 PLASTIC - Grey with ORANGE cap.
            TickStyle = 8;
            TickFinal = juce::Colour(0xFFFFFFFF);
            g.drawImageAt(imgKnob70_plas_ora, x + 10, y + 3);
            break;        
        case 11://B - CHROME            
            //TickFinal = juce::Colour(0xFF202020);
            TickStyle = 8;
            TickFinal = juce::Colour(0xFF000000);
            g.drawImageAt(imgKnob70_chrome, x + 9, y + 2);
            break;
        case 12://C - SILVER ORANGE ARC             
            DrawKnobNotches = false; //True
            TickStyle = 6;
            TickFinal = juce::Colour(0xFFFFFFFF);
            g.drawImageAt(imgKnob70_track5, x + 10, y + 3);
            break;
        case 13://D - METAL - Black              
            TickStyle = 2;
            TickFinal = juce::Colour(0xFFFFFFFF);
            g.drawImageAt(imgKnob70_black, x + 10, y + 1);
            break; 
        case 14: //E - 70 PLASTIC - Grey with WHITE cap.
            TickStyle = 8;
            TickFinal = juce::Colour(0xFFFFFFFF);
            g.drawImageAt(imgKnob70_plas_wht, x + 10, y + 2);
            break;
        case 15: //F - WHITE Tech Knob            
            TickStyle = 8;
            TickFinal = juce::Colour(0xFF000000);
            g.drawImageAt(imgKnob70_clearhat, x + 10, y + 2);
            break;
        case 16: //10 - AMP SPECULAR CHROME
            TickStyle = 8;
            TickFinal = juce::Colour(0xFF000000);
            g.drawImageAt(imgKnob70_ampspecc, x + 9, y + 2);
            break;
        case 17: //11 - PLASTIC - Black - white tick Ring
            TickStyle = 8;
            g.drawImageAt(imgKnob70_plas_blk, x + 9, y + 2);
            break;
        case 18://12 - AMP with Specular gradients.
            TickStyle = 8;
            TickFinal = juce::Colour(0xFF000000);
            g.drawImageAt(imgKnob70_ampspec, x + 9, y + 2);
            break;
        case 19://13 - PLASTIC - GREYISH BROWN - White Dot
            TickStyle = 2;
            TickFinal = juce::Colour(0xFFFFFFFF);
            g.drawImageAt(imgKnob70_plas_gry, x + 9, y + 2);
            break;
        case 20://14 - PLASTIC - GREYISH BROWN - Chicken Head
            TickStyle = 9;
            TickFinal = juce::Colour(0xFFFFFFFF);
            g.drawImageAt(imgKnob70_plas_gry, x + 9, y + 2);
            break;
        }

        /*
        if (DrawKnob)
        {
            //1.00 Draw the KNOB face.
            g.setGradientFill(ColGrad);
            g.fillEllipse(rx, ry, rw, rw);
        }
        if (DrawKnobEdge)
        {
            //R1.00 Draw shading around knob face.
            ColGrad = juce::ColourGradient(juce::Colour(0xC0FFFFFF), x, y, juce::Colour(0xFF606060), x, y + height, false);
            g.setGradientFill(ColGrad);
            g.drawEllipse(rx - 1.0f, ry - 1.0f, rw + 2.0f, rw + 2.0f, 2.0f);

            ColGrad = juce::ColourGradient(juce::Colour(0xFF000000), x, y, juce::Colour(0xFF404040), x, y + height, false);
            g.setGradientFill(ColGrad);
            g.drawEllipse(rx, ry, rw, rw, 2.0f);
        }
        if (DrawTicks)
        {
            //R4.00 Draw setting marks.
            g.setColour(juce::Colour(0xFFFFFFFF));
            sinA = TICK_Sin[0] * radius; cosA = TICK_Cos[0] * radius; g.drawLine(centreX + (sinA * 1.3f), centreY - (cosA * 1.3f), centreX + sinA * 1.15f, centreY - cosA * 1.15f, 1.0f);
            //sinA = TICK_Sin[5] * radius; cosA = TICK_Cos[5] * radius; g.drawLine(centreX + (sinA * 1.3f), centreY - (cosA * 1.3f), centreX + sinA * 1.15f, centreY - cosA * 1.15f, 1.0f);
            sinA = TICK_Sin[10] * radius; cosA = TICK_Cos[10] * radius; g.drawLine(centreX + (sinA * 1.3f), centreY - (cosA * 1.3f), centreX + sinA * 1.15f, centreY - cosA * 1.15f, 1.0f);
        }
        */

        //R1.00 Draw guitar style knob.        
        if (DrawGuitarStyle)
        {
            //R1.00 Copy our predefined KNOB PATH, scale it, and then transform it to the centre position.
            juce::Path p = pathKnob;
            p.applyTransform(juce::AffineTransform::scale(radius / 11.0f));
            p.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));

            ColGrad = juce::ColourGradient(juce::Colour(0xFFD0D0D0), x, y, juce::Colour(0xFF000000), x, y + height, false);            
            g.setGradientFill(ColGrad);

            //if (DrawGuitarFill)
            //    g.fillPath(p);   //R1.00 Code to FILL a path.                
            //else
                g.strokePath(p, juce::PathStrokeType(2.0f));
        }

        //R1.00 Dont draw anymore objects if the control is disabled.
        if (sld.isEnabled() == false) return;
       
        //R5.00 Draw rotating grip edges around the knob.
        //if (DrawKnobNotches)
        //{
        //    //R4.00 Knob notches.
        //    ColGrad = juce::ColourGradient(juce::Colour(0xFFC0C0C0), 0.0f, y, juce::Colour(0xFF404040), 0.0f, y + height, false);
        //    g.setGradientFill(ColGrad);            
        //    for (float ang = 0.0f; ang < 6.0f; ang += .7854f)
        //    {
        //        sinA = std::sinf(ang + angle) * radius;
        //        cosA = std::cosf(ang + angle) * radius;
        //        g.drawLine(centreX + (sinA * .65f), centreY - (cosA * .65f), centreX + (sinA * .8f), centreY - (cosA * .8f), 2.0f);
        //    }
        //}

        //R5.00 Draw GREEN dot on focused knob.
        if (sld.hasKeyboardFocus(true))
        {
            g.setColour(juce::Colour(0xFF00B000));
            g.fillEllipse(centreX - 4.0f, centreY - 4.0f, 8.0f, 8.0f);
            TickFinal = juce::Colour(0xFF00FF00);
        }
        
        //R5.00 Draw finger adjust dent/indicator.
        sinA = std::sinf(angle);
        cosA = std::cosf(angle);
        auto dentSize = 6.0f;
        auto dentSize2 = 3.0f;
        auto dentX = centreX + (sinA * radius * .7f) - dentSize2;
        auto dentY = centreY - (cosA * radius * .7f) - dentSize2;
        juce::Path p;
        auto pointerLength = radius * 0.23f;
        auto pointerThickness = 6.0f;
        juce::Path filledArc;
        int tPos;

        switch (TickStyle)
        {
        case 0:
            //R5.00 Slot tick mark.
            p.addRectangle(-pointerThickness * 0.5f, -radius, pointerThickness, pointerLength);
            p.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));
            g.setColour(TickFinal);
            g.fillPath(p);
            break;
        case 1:  
            //dentX = centreX + (sinA * radius * .55f) - dentSize2;
            //dentY = centreY - (cosA * radius * .55f) - dentSize2;
            //ColGrad = juce::ColourGradient(juce::Colour(0xFF000000), 0.0f, dentY - dentSize2, juce::Colour(0xFF808080), 0.0f, dentY + dentSize2, false);
            //g.setGradientFill(ColGrad);            
            g.setColour(TickFinal);            
            g.fillEllipse(dentX, dentY, dentSize, dentSize);
            break;
        case 2: //R5.00 Grey shaded indent.
            ColGrad = juce::ColourGradient(juce::Colour(0xFF000000), 0.0f, dentY - dentSize2, juce::Colour(0xFFFFFFEF), 0.0f, dentY + dentSize2, false);
            g.setGradientFill(ColGrad);
            g.fillEllipse(dentX, dentY, dentSize, dentSize);
            break;
        case 3: //R5.00 Color adjusted indent.
            col = sliderPos * 255;
            g.setColour(juce::Colour(0, col, 255));
            g.fillEllipse(dentX, dentY, dentSize, dentSize);
            break;
        case 4: //R5.00 Color adjusted pointer.
            col = sliderPos * 255;
            g.setColour(juce::Colour(0, col, 255));
            g.drawLine(centreX + sinA * radius * .5f, centreY - cosA * radius * .5f, centreX + sinA * radius, centreY - cosA * radius, 4.0f);
            break;
        case 5:
            p.addRectangle(-pointerThickness * 0.5f, -radius * .75f, pointerThickness, pointerLength);
            p.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));
            g.setColour(TickFinal);
            g.fillPath(p);
            break;   
        case 6:
            //R5.00 Draw ORANGE light arc.
            p.addRectangle(-1.0f, -radius * .7f, 2.0f, 10.0f);
            p.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));
            g.setColour(TickFinal);
            g.fillPath(p);
            g.setColour(juce::Colour(0xFFFF8000));            
            filledArc.addCentredArc(centreX, centreY, rw * .46f, rw * .46f, 1.0f, rotaryStartAngle - 1.0f, angle - 1.0f, true);
            g.strokePath(filledArc, juce::PathStrokeType(2.0f)); 
            break;
        case 7:
            //R5.00 Draw Arc Dots.
            tPos = (int(sliderPos * 20.0f) + 1);
            for (int t = 0; t < 21; t++)
            {
                tX = ARCpts[0][t] * radius * 1.2f;
                tY = ARCpts[1][t] * radius * 1.2f;
                if (t < tPos)
                    g.setColour(TickFinal);
                else
                    g.setColour(juce::Colour(0xFF000000));

                g.fillRect(int(centreX) + tX, int(centreY) - tY, 2, 2);
            }
            break;
        case 8:
            p.addRectangle(-1.0f, -radius * .8f, 2.0f, 12.0f);
            p.applyTransform(juce::AffineTransform::rotation(angle).translated(centreX, centreY));
            g.setColour(TickFinal);
            g.fillPath(p);
            break;
        case 9:
            //R5.00 Copy our predefined KNOB PATH, scale it, and then transform it to the center position.
            //R5.00 The knob SIZE must be performed first. It is then ROTATED around its center. Then moved (TRANSLATED) to the screen knob position.
            ColGrad = juce::ColourGradient(juce::Colour(0xFF8D8681), 0.0f, y, juce::Colour(0xFF52504E), 0.0f, y + height, false);
            g.setGradientFill(ColGrad);            
            juce::Path pK = pathKnob2;
            g.fillPath(pK, juce::AffineTransform::scale(radius).followedBy(juce::AffineTransform::rotation(angle).translated(centreX, centreY)));

            if (sld.hasKeyboardFocus(true))
            {
                g.setColour(juce::Colour(0xFF00B000));
                g.fillEllipse(centreX - 4.0f, centreY - 4.0f, 8.0f, 8.0f);
                g.setColour(juce::Colour(0xFF00FF00));
            }
            else
                g.setColour(juce::Colour(0xFFFFFFFF));

            //R5.00 Draw finger adjust dent/indicator.
            g.drawLine(centreX + sinA * radius * .5f, centreY - cosA * radius * .5f, centreX + sinA * radius, centreY - cosA * radius, 2.0f);
            break;
        }
    }
};


//==============================================================================
/**
*/
class MakoDist01AudioProcessorEditor  : public juce::AudioProcessorEditor,  public juce::Button::Listener, public juce::Slider::Listener, public juce::Timer //, public juce::MouseListener
                                        
{
public:
    MakoDist01AudioProcessorEditor (MakoDist01AudioProcessor&);
    ~MakoDist01AudioProcessorEditor() override;
    
    //R3.10 Define the Look and Feel class we created in PluginEditor (Top).
    MakoLookAndFeel RBoxLookAndFeel;

    //==============================================================================
    //R1.00 OUR override functions.
    void paint (juce::Graphics&) override;
    void resized() override;
    void buttonClicked(juce::Button* butt) override;
    void buttonStateChanged(juce::Button* butt);
    void sliderValueChanged(juce::Slider* slider) override;

    void timerCallback() override;
    bool MOUSEHACK_IsDown = false;
    int MOUSE_Down = 0;

    
private:
    // This reference is provided as a quick way for your editor to
    // access the processor object that created it.
    MakoDist01AudioProcessor& makoProcessor;
    
    juce::uint32 colorButton = 0xFF202020;     // 0xFFDCD5CD;
    juce::uint32 colorButtonText = 0xFFFFFFFF; // 0xFFDCD5CD;

    void mouseDown(const juce::MouseEvent&) override;
    void mouseDrag(const juce::MouseEvent&) override;
    void mouseMove(const juce::MouseEvent&) override;
    void mouseUp(const juce::MouseEvent&) override;
    
    void EDITMODE_HideAllControls();
    void Text_Title(juce::Graphics& g, int x, int y, juce::Colour colBot, juce::Colour colTop, juce::String Title);
    void Paint_Input(juce::Graphics& g);
    void Paint_Ped1(juce::Graphics& g);
    void Paint_Ped2(juce::Graphics& g);
    void Paint_Ped3(juce::Graphics& g);
    void Paint_Ped4(juce::Graphics& g);
    void Paint_Ped5(juce::Graphics& g);
    void Paint_Ped6(juce::Graphics& g);
    void Paint_Ped7(juce::Graphics& g);
    void Paint_Ped8(juce::Graphics& g);
    void Paint_Mod1(juce::Graphics& g);
    void Paint_Mod2(juce::Graphics& g);
    void Paint_Amp(juce::Graphics& g);
    void Paint_IR(juce::Graphics& g);
    void Paint_Delay(juce::Graphics& g);
    void Paint_Reverb(juce::Graphics& g);
    void Paint_Mix2(juce::Graphics& g);
    void Paint_Output(juce::Graphics& g);
    void Paint_Perform(juce::Graphics& g);
    void Paint_Splash(juce::Graphics& g);
    void Paint_Back(juce::Graphics& g, juce::Colour col);
    void Paint_Back2(juce::Graphics& g, juce::Colour colTop, juce::Colour colBot);
    void Paint_Back3(juce::Graphics& g, juce::Colour colTop, juce::Colour colBot);

    void Paint_FreqTest(juce::Graphics& g);
    void Paint_IRPulse(juce::Graphics& g);

    int ctrlHelp = 0;
    int ctrlHelpLast = 0;

    //R5.00 Used for Process Block timer.
    long Block_Average = 0;
    long Block_Count = 0;

    juce::Label labHelp;
    juce::Label labError;
    juce::Label labValue;  //R4.00 Added for Pedal/Mod values.
    juce::Label labSuffix; //R4.00 Added for Pedal/Mod values.
    juce::Label labPedInd; //R5.00 Pedal Indicator light.
    juce::Label labModInd; //R5.00 Mod Indicator light.
    
    //R5.00 Added for Input monitoring at Noise Gate.
    juce::Label labdBInL;
    juce::Label labdBInR;
    juce::Label labdBInLGate;
    juce::Label labdBInRGate;
    juce::Label labdBOutL;
    juce::Label labdBOutR;
    int labInput_Last[2] = {}; 
    int labOutput_Last[2] = {};
    
    juce::Label labTuner;
    juce::String Program_Version = "Version 5.00";
    
    juce::Image imgBack;
                
    //R5.00 Images for SIGNAL PATH and CONTROLS.
    juce::Image img_pedal_on[11];
    juce::Image img_pedal_on2[11];
    juce::Image imgMod1_On;
    juce::Image imgMod1_On2;
    juce::Image imgMod2_On;
    juce::Image imgMod2_On2;
    juce::Image imgDel_On;
    juce::Image imgRev_On;
    
    juce::Image img_Panel_01_Amp;
    juce::Image img_Panel_01_AmpSim;
    juce::Image img_Panel_01_SpkrSim;
    juce::Image img_Panel_01_RackBlk1;
    juce::Image img_Panel_01_Azure;
    juce::Image img_Panel_01_Black;
    juce::Image img_Panel_01_Green;
    juce::Image img_Panel_01_Grey;
    juce::Image img_Panel_01_IO;
    juce::Image img_Panel_01_Mod1;
    juce::Image img_Panel_01_Yellow;
    juce::Image img_Panel_01_Orange;
    juce::Image img_Panel_01_Pink;
    juce::Image img_Panel_01_Purple;
    juce::Image img_Panel_01_Delay;
    juce::Image img_Panel_01_Red;
    juce::Image img_Panel_01_Verb;
    juce::Image img_Panel_01_White;
    juce::Image img_Panel_Perform;
    juce::Image img_Panel_Splash;

    juce::Image img_VUOutput;

    juce::Image imgLogGraph;

    bool Splash_Show = true;
    bool tog_knobsm = false;

    juce::Image img_SldExten;

    //R5.00 Tracking the current EDIT MODE.
    int editMode = 0;     
    int editModeLast = 0;
    long editCount = 0;
    
    //R5.00 EDIT MODE enums. FreqTests must be last.
    enum enEditMode : int {
        EM_None, EM_DefAmps, EM_DefIRs, EM_Input, EM_Ped1, EM_Ped2, EM_Ped3, EM_Ped4, EM_Ped5, EM_Ped6, EM_Ped7, EM_Ped8,
        EM_Mod1, EM_Mod2, EM_Amp, EM_IR, EM_Mix2, EM_Delay, EM_Reverb, EM_Output, EM_FreqTest, EM_Load, EM_Save, EM_Perform,
        EM_IRPulse,
    };

    //*********************************************************************************
    //R1.00 Define our UI Juce Slider controls.
    //*********************************************************************************
    //R5.00 Need to change Proc SETTINGs, File Load, and Par attachments at bottom also!
    //R5.00 There are multiple places below that need changed.
    #define KNOBCOUNT 260
    juce::Slider sldKnob[KNOBCOUNT];
    int sldKnob_Help[KNOBCOUNT];         //R5.00 index into the Help String array. Indexes changed for pedals and Mods.
    bool sldKnob_LargeRotary[KNOBCOUNT]; //R5.00
    //float DefaultVals[KNOBCOUNT];      //R5.00 Default Values pulled from Parameters in editor Init. Needs string def array to work.
    
    //R5.00 Added to make coding safer.    
    int e_PedalVarCnt = 20;  //R5.00 N
    int e_PedalCnt = 9;      //R5.00 N + 1
    int e_ModVarCnt = 9;     //R5.00 N + 1

    //R5.00 WHEN ADDING NEW PARAMETERS:
    //R5.00 - This must be changed in pluginprocessor.h as well !!!  
    //R5.00 - e_strs below must be edited or mako_file_load/save will not work.
    //R5.00 - Help strings need adjusted if new parms are added.
    enum enKnobIndexes {
        e_InEnabled, e_InGate, e_InGateF, e_InGain,
        e_OutLP, e_OutHP,
        e_AmpMode, e_AmpEnabled, e_AmpQual, e_AmpGain, e_AmpChan, e_AmpLP, e_AmpSlope, e_AmpThump, e_AmpAir, e_AmpAirF, e_AmpBoom, e_AmpCrisp, e_AmpPower, e_AmpSag, e_AmpClean, e_AmpVol, e_AmpEQMode, e_AmpEQ1, e_AmpEQ2, e_AmpEQ3, e_AmpEQ4, e_AmpEQ5, e_AmpEQ6,
        e_IREnabled, e_IRL, e_IRR, e_IRLVoice, e_IRRVoice, e_IRLSize, e_IRRSize, e_IRLVol, e_IRRVol, e_IRQual,
        e_Mod1Type, e_Mod1Loc, e_Mod1Enabled, e_Mod1Rate, e_Mod1Mix, e_Mod1Depth, e_Mod1Bal, e_Mod1LP, e_Mod1Vol,
        e_Mod2Type, e_Mod2Loc, e_Mod2Enabled, e_Mod2Rate, e_Mod2Mix, e_Mod2Depth, e_Mod2Bal, e_Mod2LP, e_Mod2Vol,
        e_DelEnabled, e_DelTime, e_DelMix, e_DelOffset, e_DelRepeat, e_DelBal, e_DelTone, e_DelDuck,
        e_RevEnabled, e_RevMode, e_RevMix, e_RevTime, e_RevBal, e_RevChor, e_RevSize, e_RevLP, e_RevHP, e_RevPreD, e_RevDuck,
        e_Mix2P1Enabled, e_Mix2P2Enabled, e_Mix2P1L, e_Mix2P1R, e_Mix2P2L, e_Mix2P2R,
        e_P1Mode, e_P1Enabled, e_P1Mix, e_P1Vol, e_P1Drive1, e_P1Drive2, e_P1Drive3, e_P1Drive4, e_P1F1Gain, e_P1F1Freq, e_P1F1Q, e_P1F2Gain, e_P1F2Freq, e_P1F2Q, e_P1F3Gain, e_P1F3Freq, e_P1F3Q, e_P1F4Gain, e_P1F4Freq, e_P1F4Q,
        e_P2Mode, e_P2Enabled, e_P2Mix, e_P2Vol, e_P2Drive1, e_P2Drive2, e_P2Drive3, e_P2Drive4, e_P2F1Gain, e_P2F1Freq, e_P2F1Q, e_P2F2Gain, e_P2F2Freq, e_P2F2Q, e_P2F3Gain, e_P2F3Freq, e_P2F3Q, e_P2F4Gain, e_P2F4Freq, e_P2F4Q,
        e_P3Mode, e_P3Enabled, e_P3Mix, e_P3Vol, e_P3Drive1, e_P3Drive2, e_P3Drive3, e_P3Drive4, e_P3F1Gain, e_P3F1Freq, e_P3F1Q, e_P3F2Gain, e_P3F2Freq, e_P3F2Q, e_P3F3Gain, e_P3F3Freq, e_P3F3Q, e_P3F4Gain, e_P3F4Freq, e_P3F4Q,
        e_P4Mode, e_P4Enabled, e_P4Mix, e_P4Vol, e_P4Drive1, e_P4Drive2, e_P4Drive3, e_P4Drive4, e_P4F1Gain, e_P4F1Freq, e_P4F1Q, e_P4F2Gain, e_P4F2Freq, e_P4F2Q, e_P4F3Gain, e_P4F3Freq, e_P4F3Q, e_P4F4Gain, e_P4F4Freq, e_P4F4Q,
        e_P5Mode, e_P5Enabled, e_P5Mix, e_P5Vol, e_P5Drive1, e_P5Drive2, e_P5Drive3, e_P5Drive4, e_P5F1Gain, e_P5F1Freq, e_P5F1Q, e_P5F2Gain, e_P5F2Freq, e_P5F2Q, e_P5F3Gain, e_P5F3Freq, e_P5F3Q, e_P5F4Gain, e_P5F4Freq, e_P5F4Q,
        e_P6Mode, e_P6Enabled, e_P6Mix, e_P6Vol, e_P6Drive1, e_P6Drive2, e_P6Drive3, e_P6Drive4, e_P6F1Gain, e_P6F1Freq, e_P6F1Q, e_P6F2Gain, e_P6F2Freq, e_P6F2Q, e_P6F3Gain, e_P6F3Freq, e_P6F3Q, e_P6F4Gain, e_P6F4Freq, e_P6F4Q,
        e_P7Mode, e_P7Enabled, e_P7Mix, e_P7Vol, e_P7Drive1, e_P7Drive2, e_P7Drive3, e_P7Drive4, e_P7F1Gain, e_P7F1Freq, e_P7F1Q, e_P7F2Gain, e_P7F2Freq, e_P7F2Q, e_P7F3Gain, e_P7F3Freq, e_P7F3Q, e_P7F4Gain, e_P7F4Freq, e_P7F4Q,
        e_P8Mode, e_P8Enabled, e_P8Mix, e_P8Vol, e_P8Drive1, e_P8Drive2, e_P8Drive3, e_P8Drive4, e_P8F1Gain, e_P8F1Freq, e_P8F1Q, e_P8F2Gain, e_P8F2Freq, e_P8F2Q, e_P8F3Gain, e_P8F3Freq, e_P8F3Q, e_P8F4Gain, e_P8F4Freq, e_P8F4Q,
        e_Scene1, e_Scene2, e_Scene3, e_Scene4, e_Scene5, e_Scene6, e_Scene7, e_Scene8, e_Scene9, e_Scene10,        
        e_Final, //R5.00 After here should only be things not using KNOBs / Parms.
        e_Syn_MoMo1_Path, e_Syn_MoMo2_Path, e_Syn_Sammy1_Path, e_Syn_Sammy2_Path, e_Syn_Harpy1_Path, e_Syn_Harpy2_Path,
        e_End
    };

    //R5.00 These are the parameter names stored in the RBOX rev 5 file format. e_Final is the final value in the parameters.
    //R5.00 Synth filenames are not a normal part of the file and are handled separate.
    juce::String e_strs[KNOBCOUNT] = {
        "e_InEnabled", "e_InGate", "e_InGateF", "e_InGain",
        "e_OutLP", "e_OutHP",
        "e_AmpMode", "e_AmpEnabled", "e_AmpQual", "e_AmpGain", "e_AmpChan", "e_AmpLP", "e_AmpSlope", "e_AmpThump", "e_AmpAir", "e_AmpAirF", "e_AmpBoom", "e_AmpCrisp", "e_AmpPower", "e_AmpSag", "e_AmpClean", "e_AmpVol", "e_AmpEQMode", "e_AmpEQ1", "e_AmpEQ2", "e_AmpEQ3", "e_AmpEQ4", "e_AmpEQ5", "e_AmpEQ6",
        "e_IREnabled", "e_IRL", "e_IRR", "e_IRLVoice", "e_IRRVoice", "e_IRLSize", "e_IRRSize", "e_IRLVol", "e_IRRVol",  "e_IRQual",
        "e_Mod1Type", "e_Mod1Loc", "e_Mod1Enabled", "e_Mod1Rate", "e_Mod1Mix", "e_Mod1Depth", "e_Mod1Bal", "e_Mod1LP", "e_Mod1Vol",
        "e_Mod2Type", "e_Mod2Loc", "e_Mod2Enabled", "e_Mod2Rate", "e_Mod2Mix", "e_Mod2Depth", "e_Mod2Bal", "e_Mod2LP", "e_Mod2Vol",
        "e_DelEnabled", "e_DelTime", "e_DelMix", "e_DelOffset", "e_DelRepeat", "e_DelBal", "e_DelTone", "e_DelDuck",
        "e_RevEnabled", "e_RevMode", "e_RevMix", "e_RevTime", "e_RevBal", "e_RevChor", "e_RevSize", "e_RevLP", "e_RevHP", "e_RevPreD", "e_RevDuck",
        "e_Mix2P1Enabled", "e_Mix2P2Enabled", "e_Mix2P1L", "e_Mix2P1R", "e_Mix2P2L", "e_Mix2P2R",
        "e_P1Mode", "e_P1Enabled", "e_P1Mix", "e_P1Vol", "e_P1Drive1", "e_P1Drive2", "e_P1Drive3", "e_P1Drive4", "e_P1F1Gain", "e_P1F1Freq", "e_P1F1Q", "e_P1F2Gain", "e_P1F2Freq", "e_P1F2Q", "e_P1F3Gain", "e_P1F3Freq", "e_P1F3Q", "e_P1F4Gain", "e_P1F4Freq", "e_P1F4Q",
        "e_P2Mode", "e_P2Enabled", "e_P2Mix", "e_P2Vol", "e_P2Drive1", "e_P2Drive2", "e_P2Drive3", "e_P2Drive4", "e_P2F1Gain", "e_P2F1Freq", "e_P2F1Q", "e_P2F2Gain", "e_P2F2Freq", "e_P2F2Q", "e_P2F3Gain", "e_P2F3Freq", "e_P2F3Q", "e_P2F4Gain", "e_P2F4Freq", "e_P2F4Q",
        "e_P3Mode", "e_P3Enabled", "e_P3Mix", "e_P3Vol", "e_P3Drive1", "e_P3Drive2", "e_P3Drive3", "e_P3Drive4", "e_P3F1Gain", "e_P3F1Freq", "e_P3F1Q", "e_P3F2Gain", "e_P3F2Freq", "e_P3F2Q", "e_P3F3Gain", "e_P3F3Freq", "e_P3F3Q", "e_P3F4Gain", "e_P3F4Freq", "e_P3F4Q",
        "e_P4Mode", "e_P4Enabled", "e_P4Mix", "e_P4Vol", "e_P4Drive1", "e_P4Drive2", "e_P4Drive3", "e_P4Drive4", "e_P4F1Gain", "e_P4F1Freq", "e_P4F1Q", "e_P4F2Gain", "e_P4F2Freq", "e_P4F2Q", "e_P4F3Gain", "e_P4F3Freq", "e_P4F3Q", "e_P4F4Gain", "e_P4F4Freq", "e_P4F4Q",
        "e_P5Mode", "e_P5Enabled", "e_P5Mix", "e_P5Vol", "e_P5Drive1", "e_P5Drive2", "e_P5Drive3", "e_P5Drive4", "e_P5F1Gain", "e_P5F1Freq", "e_P5F1Q", "e_P5F2Gain", "e_P5F2Freq", "e_P5F2Q", "e_P5F3Gain", "e_P5F3Freq", "e_P5F3Q", "e_P5F4Gain", "e_P5F4Freq", "e_P5F4Q",
        "e_P6Mode", "e_P6Enabled", "e_P6Mix", "e_P6Vol", "e_P6Drive1", "e_P6Drive2", "e_P6Drive3", "e_P6Drive4", "e_P6F1Gain", "e_P6F1Freq", "e_P6F1Q", "e_P6F2Gain", "e_P6F2Freq", "e_P6F2Q", "e_P6F3Gain", "e_P6F3Freq", "e_P6F3Q", "e_P6F4Gain", "e_P6F4Freq", "e_P6F4Q",
        "e_P7Mode", "e_P7Enabled", "e_P7Mix", "e_P7Vol", "e_P7Drive1", "e_P7Drive2", "e_P7Drive3", "e_P7Drive4", "e_P7F1Gain", "e_P7F1Freq", "e_P7F1Q", "e_P7F2Gain", "e_P7F2Freq", "e_P7F2Q", "e_P7F3Gain", "e_P7F3Freq", "e_P7F3Q", "e_P7F4Gain", "e_P7F4Freq", "e_P7F4Q",
        "e_P8Mode", "e_P8Enabled", "e_P8Mix", "e_P8Vol", "e_P8Drive1", "e_P8Drive2", "e_P8Drive3", "e_P8Drive4", "e_P8F1Gain", "e_P8F1Freq", "e_P8F1Q", "e_P8F2Gain", "e_P8F2Freq", "e_P8F2Q", "e_P8F3Gain", "e_P8F3Freq", "e_P8F3Q", "e_P8F4Gain", "e_P8F4Freq", "e_P8F4Q",
        "e_Scene1", "e_Scene2", "e_Scene3", "e_Scene4", "e_Scene5", "e_Scene6", "e_Scene7", "e_Scene8", "e_Scene9", "e_Scene10",
        "e_Final", //R5.00 After here should only be things not using KNOBs / Parms.
        "e_Syn_MoMo1_Path","e_Syn_MoMo2_Path","e_Syn_Sammy1_Path","e_Syn_Sammy2_Path","e_Syn_Harpy1_Path","e_Syn_Harpy2_Path",
        "e_End"
    };
    

    void GUI_Init_Large_Slider(int idx, float Vmin, float Vmax, float Vinterval, juce::String Suffix);
    //void GUI_Init_Large_Slider(juce::Slider* slider, float Val, float Vmin, float Vmax, float Vinterval, juce::String Suffix);
    void GUI_Init_Small_Slider(juce::Slider* slider, float Val, float Vmin, float Vmax, float Vinterval, juce::String Suffix);
    void GUI_Init_Switch_Slider(juce::Slider* slider, float Val, float Vmin, float Vmax, float Vinterval, juce::String Suffix);

    //R1.00 Define the coords and text for our knobs. Not JUCE related. 
    t_KnobCoors Knob_Pos[KNOBCOUNT] = {};
    juce::String Knob_Name[KNOBCOUNT] = {};
    void KNOB_DefinePosition(int idx, float x, float y, float sizex, float sizey, juce::String name, bool ForceBounds);

    //R5.00 Added.
    enum enFreqTestStage { e_FToff, e_FTrunning, e_FTcomplete, e_FTdisplay };

    struct makoEditExt
    {
        bool Enabled;
        int x1;
        int y1;
        int x2;
        int y2;
        int SldIndex;
        float Default;
    };
    makoEditExt PedExt[9][12] = {};  //R4.00 Only using 10.
    int PedExt_Width = 60;
    int PedExt_Height = 15;
    void PedExt_CalcSize(int idx);
    juce::String PedExtHelp[9][12] = {};

    makoEditExt ModExt[3][9] = {};        //R4.00 1 Based.
    int ModExt_Width = 60;
    int ModExt_Height = 15;
    void ModExt_CalcSize();
    juce::String ModExtHelp[3][9] = {};
    juce::String ModTitle[3][9] = {};

    struct makoRect
    {
        int x1;
        int y1;
        int x2;
        int y2;
    };
    
    
    enum enLangString : int {
        LS_None,
        LS_In_HP, LS_In_Mid, LS_In_MidQ, LS_In_NGate, LS_In_Attack, LS_In_Tube, LS_In_Bite, LS_In_Frenzy,   //8
        LS_Mod_Type, LS_Mod_Rate, LS_Mod_Mix, LS_Mod_Depth, LS_Mod_Bal, LS_Mod_LP, LS_Mod_Vol,              //15
        LS_IRL_IR, LS_IRR_IR, LS_IRL_Voice, LS_IRR_Voice, LS_IRL_Size, LS_IRR_Size, LS_IRL_Vol, LS_IRR_Vol, //21
        LS_Del_Mix, LS_Del_Time, LS_Del_Offset, LS_Del_Rep, LS_Del_Bal,                                     //28
        LS_Rev_Mix, LS_Rev_Time, LS_Rev_Bal, LS_Rev_Chor, LS_Rev_Mode, LS_Rev_Size, LS_Rev_LP, LS_Rev_HP,   //34
        LS_Dry_Mix, LS_Dry_HP, LS_Dry_Comp,                                                                 //
        LS_Amp_Gain, LS_Amp_Qual, LS_Amp_Chan, LS_Amp_LP, LS_Amp_Slope, LS_Amp_Round, LS_Amp_Air, LS_Amp_Boom, LS_Amp_Power, LS_Amp_Sag, LS_Amp_EQMode, LS_Amp_Vol, LS_Amp_EQ1, LS_Amp_EQ2, LS_Amp_EQ3, LS_Amp_EQ4, LS_Amp_EQ5, LS_Amp_EQ6, LS_Amp_EQ7, LS_Amp_Crisp,
        LS_Out_Bal, LS_Out_Wid, LS_Out_Lo, LS_Out_Hi,
        LS_Ped_Gain, LS_Ped_Drive1, LS_Ped_Drive2, LS_Ped_Drive3, LS_Ped_Drive4, LS_Ped_Low, LS_Ped_Mid, LS_Ped_High, LS_Ped_HiCut, LS_Ped_Mix, LS_Ped_Voice, LS_Ped_Ducking, LS_Ped_Comp, LS_Ped_Release, LS_Ped_Attack, LS_Ped_Comp_Ratio, LS_Ped_Thin, LS_Ped_PreD, LS_Ped_LoCut, LS_Ped_Sense
    };
    
    
    //juce::Rectangle<int> rcInput; // (10, 10, 40, 40);
    makoRect rcInput =  {  10 + 115,  6,  40 + 115, 38 };
    makoRect rcPedal1 = {  50 + 115,  6,  80 + 115, 38 };
    makoRect rcPedal2 = {  90 + 115,  6, 120 + 115, 38 };
    makoRect rcMod1_2 = { 128 + 111,  4, 160 + 111, 36 };  //R2.00 Pre Amp
    makoRect rcMod2_2 = { 168 + 112,  4, 200 + 112, 36 };
    makoRect rcPedal3 = { 210 + 115,  6, 240 + 115, 38 };
    makoRect rcMod1_3 = { 368 + 225,  4, 400 + 225, 36 };  //R2.00 Post Amp
    makoRect rcMod2_3 = { 408 + 225,  4, 440 + 225, 36 };
    makoRect rcMod1_4 = { 450 + 225, 46, 480 + 225, 78 };  //R2.00 Delay/Reverb
    makoRect rcMod2_4 = { 490 + 225, 46, 520 + 225, 78 };
    
    makoRect rcPedal4 = {  50 + 115, 51,  80 + 115, 83 };
    makoRect rcPedal5 = {  90 + 115, 51, 120 + 115, 83 };
    makoRect rcMod1_1 = { 128 + 110, 49, 160 + 110, 81 };  //R2.00 Dry/Clean path
    makoRect rcMod2_1 = { 168 + 110, 49, 200 + 110, 81 };
    makoRect rcPedal6 = { 210 + 115, 51, 240 + 115, 83 };
    makoRect rcAmp    = { 250 + 115,  6, 320 + 115, 38 };
    makoRect rcIR     = { 330 + 115,  6, 360 + 115, 38 };
    makoRect rcMix2   = { 485,  15, 505, 40 };
    makoRect rcMix3   = { 485,  55, 505, 80 };
    makoRect rcPedal7 = { 519, 6, 549, 38 };
    makoRect rcPedal8 = { 559, 6, 589, 38 };
    makoRect rcDelay  = { 450 + 225,  4, 480 + 225, 38 };
    makoRect rcReverb = { 490 + 225,  4, 520 + 225, 38 };
    makoRect rcOutput = { 530 + 225,  5, 560 + 225, 38 };

    makoRect rcPresetLoad = { 577,  15, 677, 39 };
    makoRect rcPresetSave = { 577,  45, 677, 69 };

    makoRect rcFreqTest = { 577,  90, 677, 114 };
    makoRect rcTune     = { 577, 120, 677, 144 };
    makoRect rcLogo     = { 10, 3, 105, 50 };

    makoRect rcPerform = { 570, 55, 610, 75 };
    int Scene_Active = 0;
    int Scene_SetOn[11] = {};  //R5.00 Count down for button on.
    
    int const UI_Knob_Row_1 = 173;
    int const UI_Knob_Row_2 = 240;
    int const UI_Knob_Row_1B = 190;

    
    //R2.00 EDIT MODE - JUCE Combo Boxes. 
    juce::ComboBox cbMod1;
    void cbMod1Changed();
    void Mod1_UpdateControls();
    
    juce::ComboBox cbMod2;
    void cbMod2Changed();
    void Mod2_UpdateControls();
    
    void Mod_Setup(int idx, float rate, float depth, float voice, float mix, float bal, float vol);
    
    void Mouse_Check(int button, int NewMode, int Parm);
    void Mouse_Check_Mod1(int button, int mX, int mY, int location);
    void Mouse_Check_Mod2(int button, int mX, int mY, int location);
    
    void Mouse_Check_Input(int button);
    void Mouse_Check_Mix2(int button, int PathBox);
    void Mouse_Check_Output();

    //R3.00 AMPLIFIER Database Editing.
    juce::ComboBox cbAmpList;
    bool DefAmp_Update = true;
    void DefAmp_UpdateList();
    void cbAmpListChanged();
    int DefAmp_Page = 0;
    

    //R3.00 IMPULSE RESPONSE Database Editing.
    juce::ComboBox cbIRLList;
    juce::ComboBox cbIRRList;
    int DefIR_Page = 0;
    void DefAmp_Draw(juce::Graphics& g);
    void DefIR_Draw(juce::Graphics& g);
    bool DefIR_Update = true;
    void DefIR_UpdateList();
    void cbIRLListChanged();
    void cbIRRListChanged();

    juce::ComboBox cbRevMode;
    void cbRevModeChanged();

    //******************************************************************************************
    // P E D A L S
    //R2.00 To add pedals:
    // - Update PedalsMax here.
    // - add pedal init functions here.
    // - add GUI_Mouse_Check_Pedal1 here. ???
    // - EDITOR Add to Listbox cbPedal.
    // - EDITOR cbPedalChanged function.
    // X EDITOR Increase MODE max in Mako_File_Load
    // - EDITOR add pedal to Mako_UpdateVals.
    // - PROCESSOR add Mako_PedalX_0X functions.
    // - PROCESSOR add Mako_PED1_01_Coeffs.
    // - PROCESSOR add Mako_PEDAL_Audio.
    // - PROCESSOR add Mako_SettingsUpdate.
    // - PROCESSOR SetStateInformation
    // - PROCESSOR Set Audio Parameter limits or GFX get scrambled in VST.
    //******************************************************************************************
    const int PedalsMax = 37;   //N+1
    int DBG_Int1 = 0;
    juce::ComboBox cbPedal[9];
    void cbPedalChanged(int Idx);
    
    #define PLookMax 12
    t_PedLook PLook[PLookMax];    
    void PLook_Set(int idx, int style, int gfx_extra, juce::Colour colText1, juce::Colour colText2, juce::Colour colBack1, juce::Colour colBack2, float x, float y, float width, float height, float radius);

    //R5.00 Added.
    void Draw_Signal_IO(juce::Graphics& g);
    void Draw_Signal_Pedals(juce::Graphics& g);
    void Draw_Signal_Amp(juce::Graphics& g);
    void Draw_Signal_IR(juce::Graphics& g);
    void Draw_Signal_Delay(juce::Graphics& g);
    void Draw_Signal_Reverb(juce::Graphics& g);
    void Draw_Signal_Mod(juce::Graphics& g);
    void Draw_Signal_Mix2(juce::Graphics& g);
        
    void cbPedalChanged1();
    void cbPedalChanged2();
    void cbPedalChanged3();
    void cbPedalChanged4();
    void cbPedalChanged5();
    void cbPedalChanged6();
    void cbPedalChanged7();
    void cbPedalChanged8();

    void cbPedal_UpdateSelection(int button, int idx, int editmode);    
    void PedalKnob_Draw(juce::Graphics& g, int idx);
    void PedalKnob_01_Init(int idx);     //R2.00 Mako OD
    void PedalKnob_02_Init(int idx);     //R2.00 Distorty
    void PedalKnob_03_Init(int idx);     //R2.00 Space Fuzz
    void PedalKnob_04_Init(int idx);     //R2.00 Chimera
    void PedalKnob_05_Init(int idx);     //R2.00 MakoComp
    void PedalKnob_06_Init(int idx);     //R2.00 Bright Comp
    void PedalKnob_07_Init(int idx);     //R2.00 SynthDrive
    void PedalKnob_08_Init(int idx);     //R2.00 SuperFuzz
    void PedalKnob_09_Init(int idx);     //R2.00 Dist EQ
    void PedalKnob_10_Init(int idx);     //R2.00 Overdrive EQ 1
    void PedalKnob_11_Init(int idx);     //R2.00 De-Esser
    void PedalKnob_12_Init(int idx);     //R2.00 Howler
    void PedalKnob_13_Init(int idx);     //R2.00 Distorty2
    void PedalKnob_14_Init(int idx);     //R2.00 Distorty3
    void PedalKnob_15_Init(int idx);     //R2.00 Enhancer
    void PedalKnob_16_Init(int idx);     //R2.10 Simple OD
    void PedalKnob_17_Init(int idx);     //R2.16 70s Crunch
    void PedalKnob_18_Init(int idx);     //R5.00 Bass Bronzer
    void PedalKnob_19_Init(int idx);     //R2.16 90s Metal
    void PedalKnob_20_Init(int idx);     //R2.21 Chimera+
    void PedalKnob_21_Init(int idx);     //R4.00 Fangorn
    void PedalKnob_22_Init(int idx);     //R4.00 Speaker Sim
    void PedalKnob_23_Init(int idx);     //R4.00 Amp Sim
    void PedalKnob_24_Init(int idx);     //R4.00 6 Band EQ
    void PedalKnob_25_Init(int idx);     //R4.00 5 Band EQ
    void PedalKnob_26_Init(int idx);     //R4.00 Stereo EQ
    void PedalKnob_27_Init(int idx);     //R4.00 Para EQ
    void PedalKnob_28_Init(int idx);     //R4.00 Treble Boost
    void PedalKnob_29_Init(int idx);     //R4.00 Noise Gate
    void PedalKnob_30_Init(int idx);     //R5.00 Bronzer
    void PedalKnob_31_Init(int idx);     //R5.00 Swell Attack
    void PedalKnob_32_Init(int idx);     //R5.00 Overdrive EQ 2
    void PedalKnob_33_Init(int idx);     //R5.00 Poster Boy
    void PedalKnob_34_Init(int idx);     //R5.00 Shelf EQ
    void PedalKnob_35_Init(int idx);     //R5.00 Tilted Amp
    void PedalKnob_36_Init(int idx);     //R5.00 Stereo Enhancer

    void PED_Extension_Set(int PedIdx, int ExtIdx, int KnobIdx, int y, float DefValue);

    void Pedal_AmpSim_Default(int idx);
    void Default_Apply_Pedal();
    int Pedal_GetEnumFromEditMode();
    void Default_Apply_Mod();
    void Default_Apply_Delay();
    void Default_Apply_Reverb();
    void Reverb_SetKnobs(float mix, float time, float size, float pred, float lp, float hp, float duck, float bal, float chor);

    void Pedal_PrintValue(int idx);
    void PedVal_Fill(int t, float Min, float Range, int Suffix, bool IsInt);
    t_PedVal PedVals[KNOBCOUNT] = {};

    void Mako_UpdateVals(bool FlagProcessor);
    
    //R5.00 CLIPBOARD vars for copying and pasting pedals.
    //R5.00 Need to implement DRAG-N_DROP at some point.
    int ClipB_Index = 0;          //R4.00 Array start index (e_P1Mode, e_P2Mode, etc)
    int ClipB_Type = 0;           //R4.00 0-none, 1-Pedal, 2-Mod
    int ClipB_Position = 0;       //R4.00 For Pedals (1,2,3,4,5,6), for Mods (1,2)
    float ClipB_Setting[31] = {};
    int ClipB_UpdateThisPedal = 0; //R4.00 For Pedals (1,2,3,4,5,6)
    void ClipB_Copy(int Idx, int Type, int Position);
    void ClipB_Paste(int Idx, int Position);


    //*************************************************************************************
    //R2.00 AMP EQ MODES
    //To add: update nobAmp_EQ_Mode def above to add more EQ modes.
    //To add: update GUI_KnobSmall_Draw_EQ in PLuginEditor.cpp.
    //*************************************************************************************
    std::string str_EQ_mode0[8] = { "150 Hz", "500 Hz", "1.2 kHz", "2.5 kHz", "5.5 kHz", "", "", "" };
    std::string str_EQ_mode1[8] = { "100 Hz", "330 Hz", "700 Hz", "1.8 kHz", "5 kHz", "", "", "" };
    std::string str_EQ_mode2[8] = { "80 Hz", "220 Hz", "750 Hz", "2.2 kHz", "6.6 kHz", "", "", "" };
    std::string str_EQ_mode3[8] = { "120 Hz", "600 Hz", "2 kHz", "10 kHz", "Deep", "Harsh", "", "" };
    std::string str_EQ_mode4[8] = { "100 Hz", "400 Hz", "1 kHz", "2.5 kHz", "6.6 kHz", "", "", "" };
    std::string str_EQ_mode5[8] = { "50 Hz", "120 Hz", "240 Hz", "500 Hz", "1 kHz", "2.2 kHz", "", "" };
    std::string str_EQ_mode6[8] = { "80 Hz", "300 Hz", "900 Hz", "1.5 kHz", "3 kHz", "6 kHz", "", "" };
    std::string str_EQ_mode7[8] = { "100 Hz", "400 Hz", "1 kHz", "2 kHz", "4 kHz", "8 kHz", "", "" };
    std::string str_EQ_mode8[8] = { "80 Hz", "400 Hz", "750 Hz", "1.5 kHz", "3 kHz", "6 kHz", "", "" };
    std::string str_EQ_mode9[8] = { "80 Hz", "200 Hz", "400 Hz", "800 Hz", "1.6 kHz", "3.2 kHz", "", "" };
    std::string str_EQ_mode10[8] = { "100 Hz", "450 Hz", "700 Hz", "900 Hz", "1.5 kHz", "3 kHz", "", "" };
    std::string str_EQ_mode11[8] = { "80 Hz", "180 Hz", "600 Hz", "1.2 kHz", "2 kHz", "4 kHz", "", "" };
    std::string str_EQ_mode12[8] = { "120 Hz", "450 Hz", "800 Hz", "1 kHz", "Harsh", "2.2 kHz", "", "" };
    std::string str_EQ_mode13[8] = { "100 Hz", "200 Hz", "400 Hz", "800 Hz", "1.6 kHz", "3.2 kHz", "", "" };
    std::string str_EQ_mode14[8] = { "80 Hz", "500 Hz", "900 Hz", "1.4 kHz", "2.5 kHz", "5 kHz", "", "" };
    std::string str_EQ_mode15[8] = { "200 Hz", "700 Hz", "1.2 kHz", "1.9 kHz", "3 kHz", "8 kHz", "", "" };
    std::string str_EQ_mode16[8] = { "50 Hz", "120 Hz", "360 Hz", "600 Hz", "900 Hz", "4 kHz", "", "" };
    std::string str_EQ_mode17[8] = { "Fen Bass", "Fen Mid", "Fen Treb", "", "", "", "", "" };
    std::string str_EQ_mode18[8] = { "Bass", "240 Hz", "660 Hz", "1.2 kHz", "2.4 kHz", "Treble", "", "" };
    std::string str_EQ_mode19[8] = { "100 Hz", "350 Hz", "700 Hz", "1.4 kHz", "2.8 kHz", "10 kHz", "", "" };
    
    std::string str_EQ[21][6] = {};
    
    //R5.00 Setup the various AMP EQs.
    void Mako_EQ_Update(bool VisOnly);
    void Mako_EQ_VolReset();
    void Mako_EQ_Set_0(bool VisOnly);  
    void Mako_EQ_Set_1(bool VisOnly);  
    void Mako_EQ_Set_2(bool VisOnly);  
    void Mako_EQ_Set_3(bool VisOnly);  
    void Mako_EQ_Set_4(bool VisOnly);  
    void Mako_EQ_Set_5(bool VisOnly);  
    void Mako_EQ_Set_6(bool VisOnly);  
    void Mako_EQ_Set_7(bool VisOnly);  
    void Mako_EQ_Set_8(bool VisOnly);  
    void Mako_EQ_Set_9(bool VisOnly);  
    void Mako_EQ_Set_10(bool VisOnly); 
    void Mako_EQ_Set_11(bool VisOnly); 
    void Mako_EQ_Set_12(bool VisOnly); 
    void Mako_EQ_Set_13(bool VisOnly); 
    void Mako_EQ_Set_14(bool VisOnly); 
    void Mako_EQ_Set_15(bool VisOnly); 
    void Mako_EQ_Set_16(bool VisOnly); 
    void Mako_EQ_Set_17(bool VisOnly); 
    void Mako_EQ_Set_18(bool VisOnly); 
    void Mako_EQ_Set_19(bool VisOnly); 

    //R5.00 VU Meters are updated in the TIMER. 
    //R5.00 The VU states are tracked so we dont set them 10 times a second.
    juce::Label labVU_Out1;
    juce::Label labVU_Out2;
    juce::Label labVU_Out3;
    juce::Label labVU_Out4;
    juce::Label labVU_Out5;
    juce::Label labVU_Out6;
    bool labVU_Out1_On = false;
    bool labVU_Out2_On = false;
    bool labVU_Out3_On = false;
    bool labVU_Out4_On = false;
    bool labVU_Out5_On = false;
    bool labVU_Out6_On = false;
    bool labVU_Out1_On_Last = false;
    bool labVU_Out2_On_Last = false;
    bool labVU_Out3_On_Last = false;
    bool labVU_Out4_On_Last = false;
    bool labVU_Out5_On_Last = false;
    bool labVU_Out6_On_Last = false;
    juce::Colour colVUoff = juce::Colour(32, 64, 32);
    juce::Colour colVUon = juce::Colour(32, 255, 32);

    void VU_Off();
    juce::Label labVU_In1;
    juce::Label labVU_In2;
    juce::Label labVU_In3;
    juce::Label labVU_In4;
    juce::Label labVU_In5;
    juce::Label labVU_In6;
    bool labVU_In1_On = false;
    bool labVU_In2_On = false;
    bool labVU_In3_On = false;
    bool labVU_In4_On = false;
    bool labVU_In5_On = false;
    bool labVU_In6_On = false;
    bool labVU_In1_On_Last = false;
    bool labVU_In2_On_Last = false;
    bool labVU_In3_On_Last = false;
    bool labVU_In4_On_Last = false;
    bool labVU_In5_On_Last = false;
    bool labVU_In6_On_Last = false;

    void UIStyle_Set(int tStyle);

    //R5.00 Various Labels.
    juce::Label labPreset;
    juce::Label labChan;
    juce::Label labFX1;
    juce::Label labClip;
    juce::Label labSampleRate;
    float SampleRate = 0.0f;
        
    juce::Label labStage1;
    juce::Label labStage2;
    
    //R2.00 Convert buttons to Combo Box.
    juce::ComboBox cbPreset;
    
    //*********************************************************
    //R5.00 Setup buttons and variables.
    //*********************************************************
    juce::TextButton butMONO;
    juce::TextButton butVUHide;
    juce::TextButton butUIStyle;
    juce::TextButton butIRPulse;
    juce::TextButton butFreqTest;
    void GUI_FreqTest_Draw(juce::Graphics& g);

    juce::TextButton butTune;
    juce::TextButton butPresetLoad;
    juce::TextButton butPresetSave;
    juce::TextButton butFreqSweep;
    juce::TextButton butTuner;
    juce::TextButton butDefAmps;    //R3.00 AMP and IR Lists.
    juce::TextButton butDefIRs;    
    juce::TextButton butDefReLoad;
    juce::TextButton butPageUp;
    juce::TextButton butPageDn;

    juce::TextButton butGetDefIR;
    juce::TextButton butResetEQ;
    juce::TextButton butAmp4x;
    
    juce::TextButton butCopy;
    juce::TextButton butPaste;

    juce::TextButton butPed_Default;
    juce::TextButton butMod_Default;
    juce::TextButton butDel_Default;
    juce::TextButton butRev_Default;

    juce::TextButton butIRCalcL;
    juce::TextButton butIRCalcR;

    juce::TextButton butMix2MuteP1;
    juce::TextButton butMix2MuteP2;
    juce::TextButton butMix2FullP1;
    juce::TextButton butMix2FullP2;
    float Mix2MuteVol1[2] = { 1.0f, 1.0f };
    float Mix2MuteVol2[2] = { 0.0f, 0.0f };

    //R5.00 Database backup and restore.
    juce::TextButton butDBase_Load;
    juce::TextButton butDBase_Save;

    juce::TextButton butMoMo1_Load;
    juce::TextButton butMoMo2_Load;
    juce::TextButton butSammy1_Load;
    juce::TextButton butSammy2_Load;
    juce::TextButton butHarpy1_Load;
    juce::TextButton butHarpy2_Load;

    juce::TextButton butSave_IRPulse;
    
    int Num_Normalize(float V);

    void FILE_DBase_Load(juce::String tFile);
    void FILE_DBase_Save(juce::String tFile);

    void MoMo1_Update();
    void FILE_MoMo1_Load_Wave(juce::String tFile);
    void MoMo2_Update();
    void FILE_MoMo2_Load_Wave(juce::String tFile);

    void Sammy1_Update();
    void FILE_Sammy1_Load_Wave(juce::String tFile);
    void Sammy2_Update();
    void FILE_Sammy2_Load_Wave(juce::String tFile);

    void Harpy1_Update();
    void FILE_Harpy1_Load_Wave(juce::String tFile);
    void Harpy2_Update();
    void FILE_Harpy2_Load_Wave(juce::String tFile);
    
    //R5.00 Handle mouse click events.
    void GUI_Mouse_Check_Pedal(int mButton, int posX, int posY, int idx);
    void GUI_Mouse_Check_Mod(int mButton, int posX, int posY, int idx);
    void GUI_Mouse_Check_Perform(int mButton, int posX, int posY);
    void GUI_Mouse_Check_Perform_Click(int SceneMode, int SceneID, int idx);

    void GUI_Mouse_Check_DefAmp(int mButton, int posX, int posY);  //R3.00 Added.
    void GUI_Mouse_Check_DefIR(int mButton, int posX, int posY);   //R3.00 Added.

    //R2.23 Added amp Loading.
    void FILE_Mako_Amp_Load_Wave(juce::String tFile);
    int DefAmp_CurrentIdx = 0;
    int DefAmp_Editing = 0;                             //R3.00 Edit mode. 0-Not editing, 1-Editing, 2-Data needs saved.
    void MAKO_Amp_UpdateDef();
    void FILE_Mako_Amp_Load_Def(juce::String tFile);

    int DefIR_CurrentIdx = 0;
    void MAKO_IR_UpdateDef();
    void FILE_Mako_IR_Load_Def(juce::String tFile);

    void FILE_Mako_Load(juce::String tFile);
    void FILE_Mako_Save(juce::String tFile);
    void ERROR_Post(juce::String ErrString);

    //R5.00 Speaker/Cab IR Loading.
    void Mako_IRL_Load_Wave(juce::String tFile);
    void Mako_IRR_Load_Wave(juce::String tFile);
    int FILE_Load_IR_Wave(juce::String tFile, int* IR_Len, float* IRFinal);

    //void FILE_Mako_IRR_Load_Wave(juce::String tFile);
    float FILE_ClipFloat(float val, float min, float max);
    int FILE_ClipInt(int val, int min, int max);
    
    //R5.00 Save a Wave file.
    void FILE_WriteWave(juce::String tFile);
    void FFT_TestComplete();
    void FFT_Calc(float* buffer, float* result);
    void FFT_CopyToTraceA(float* buffer);
    juce::Path TraceA;
    float trcIRPulse[1024] = {};    

    //R5.00 Code run inside of the Timer.
    void TIMER_UpdateVUMeters();
    void TIMER_UpdateInput();
    void TIMER_UpdateOutput();
    void TIMER_UpdateSampleRate();
    void TIMER_UpdatePedalLight();
    void TIMER_UpdateModLight();
    void TIMER_FreqTestComplete();
    void TIMER_UpdateSceneButtons();

    //R5.00 BUTTON PRESS functions
    void btn_DBase_Amps_Editing();
    void btn_DBase_IRs_Editing();
    void btn_DBase_Edit_PgUp();
    void btn_DBase_Edit_PgDn();
    void btn_DBase_Load();
    void btn_DBase_Save();
    void btn_IR_Calc_Left();
    void btn_IR_Calc_Right();
    void btn_Mix2_P1_Full();
    void btn_Mix2_P2_Full();
    void btn_Mix2_P1_Mute();
    void btn_Mix2_P2_Mute();
    void btn_Preset_Load();
    void btn_Preset_Save();
    void btn_Test_Freq();
    void btn_Test_IRPulse();
    void btn_Test_IRPulse_Save();
    void btn_Tuner_Toggle();
    void btn_UI_Style();
    float Mako_TanH(float tS);
    void btn_VU_Toggle();
    void btn_Pedal_Copy();
    void btn_Pedal_Paste();

    //R2.00 Default language strings (English).
    std::string LangString[100] =
    {
        //R2.00 NONE, 0, empty.
        "",                 

        "Path 1 Low Cut (Hz)",      //2.23 INPUT
        "Path 1 Mid Boost (Hz)",    //
        "Path 1 Mid Q",             //
        "Noise Gate",               //
        "Attack",                   //
        "Tube",                     //
        "Bite",                     //
        "Frenzy",                   //

        "Type",              //   MOD1
        "Rate/Gliss",        //
        "Mix",               //
        "Depth/Decay",       //
        "Bal",               //
        "Tone/Voice",
        "Volume",

        "IR Left",           //   IR
        "IR Right",          //
        "L Voice",           //
        "R Voice",           //
        "L Size",            //
        "R Size",            //                
        "L Volume",          //
        "R Volume",          //                

        "Mix",               //   DELAY
        "Time",              //
        "Offset",            //
        "Repeats",           //
        "Balance",           //

        "Mix",               //   REVERB
        "Time/Decay",        //
        "Balance",           //
        "Chorus",            //
        "Verb Mode",         //
        "Room Size",         //
        "Low Pass",
        "High Pass",

        "Path 2 Mix",            //    DRY
        "Path 2 Low Cut (Hz)",   //
        "Path 2 Compressor",     //

        "Gain",              //    AMP
        "Qual",              //R2.22 Added.
        "Chan",              //
        "Low Pass",          //
        "Slope",             //
        "Thump",             //
        "Air",               //R2.21 Added
        "Boom",              //
        "Power",             //
        "Sag",               //
        "EQ Style",          //4.00 Changed to Style.
        "Vol",               //
        "",                  //R2.00 AMP EQ, these are stored elsewhere and must be blank.
        "",                  //
        "",                  //
        "",                  //
        "",                  //
        "",                  //
        "",                  //
        "Crisp",             //
                
        "Balance",           // OUTPUT
        "Stereo Width",      //
        "Low Cut (Hz)",      //
        "High Cut (Hz)",     //

        "Vol",               // PEDALS
        "Drive 1",           //
        "Drive 2",           //
        "Drive 3",           //
        "Drive 4",           //
        "Low",               //
        "Mid",               //
        "High",              //
        "Hi Cut",            //
        "Mix",               //
        "Voice",             //
        "Ducking",           //
        "Comp",              //
        "Release",           //
        "Attack",            //
        "Ratio",
        "Thin",              //R2.22 Added.
        "PreDelay",          //R2.22 Added.
        "Low Cut",           //R3.00 Added.
        "Sense",             //R3.00 Added.
    };

    juce::String* HelpString[KNOBCOUNT];

    juce::String LangStringHelp[KNOBCOUNT] =
    {   
        //R5.00 INPUT
        "GATE ENABLE: Toggle the noise gates on/off.",                                 //Enabled
        "NOISE GATE: Increase this value to reduce noise/hiss when not playing.",
        "FREQUENCY GATE: Increase this value to reduce noise/hiss when not playing.",
        "INPUT GAIN: Adjust the volume as it enters the Audio code.",                  //Gain

        //R5.00 OUTPUT
        "OUTPUT HIGH CUT: Remove high freq from the final output.",                    //Hi Cut
        "OUTPUT LOW CUT: Remove excessive bass from the final output.",                //Lo Cut
        
        //R5.00 AMPLIFIER
        //e_AmpMode, e_AmpEnabled, e_AmpQual, e_AmpGain, e_AmpChan, e_AmpLP, e_AmpSlope, e_AmpThump,
        //e_AmpAir, e_AmpAirF, e_AmpBoom, e_AmpCrisp, e_AmpPower, e_AmpSag, e_AmpClean, e_AmpVol,
        // e_AmpEQmode, e_AmpEQ1, e_AmpEQ2, e_AmpEQ3, e_AmpEQ4, e_AmpEQ5, e_AmpEQ6,
        "AMP MODE: Path 1 before amp Mono/Stereo Operation setting.",
        "AMP ENABLE: Toggle Amp block on/off. Some adjustments still work.",
        "AMP QUALITY: Adjust amp IR resolution. 0-Less CPU, 3-more CPU.",
        "AMP GAIN: Adjust the volume/distortion into the gain stage.",        
        "AMP CHANNEL: Select an amplifier model to play.",                                         
        "AMP LOW PASS: Reduce high freqs after the gain stages.",                                  
        "AMP SLOPE: Mix between hard and soft (HT) clipping. 0-Hard 1-Soft",                       
        "AMP THUMP: Add a distorted bass boost.",                                                  
        "AMP AIR: Add a distorted high freq boost.",
        "AMP AIR FREQ: Set the frequency to boost.",
        "AMP BOOM: Reduce lows entering the amp gain section. Adjust this before Amp EQ.",                        
        "CRISP: Reduce highs entering the amp gain section. Adjust this before Amp EQ.",                          
        "AMP POWER: Post gain distortion. Acts as power amp. Great for cleans.",
        "AMP SAG: Simulate power supply distortion from high power draw.",
        "AMP CLEAN: Adjust the clean (unamplified) signal volume.", 
        "AMP VOLUME: Adjust the final volume of the signal.",
        "AMP EQ STYLE: Select from several different EQ styles.",
        "AMP EQ1: Adjust the amplifiers frequency response.",
        "AMP EQ2: Adjust the amplifiers frequency response.",
        "AMP EQ3: Adjust the amplifiers frequency response.",
        "AMP EQ4: Adjust the amplifiers frequency response.",
        "AMP EQ5: Adjust the amplifiers frequency response.",
        "AMP EQ6: Adjust the amplifiers frequency response.",
                
        //R5.00 IMPULSE RESPONSE
        //e_IREnabled, e_IRL, e_IRR, e_IRLVoice, e_IRRVoice, e_IRLSize, e_IRRSize, e_IRLVol, e_IRRVol,
        "", 
        "IR LEFT: Select the IR to use for the left channel.",         //30     
        "IR RIGHT: Select the IR to use for the left channel.",       
        "IR LEFT MIX: Adjust the mix of Left and Right IRs. 0.0 = Left channel only.",  
        "IR RIGHT MIX: Adjust the mix of Left and Right IRs. 1.0 = Right channel only.", 
        "IR LEFT SHIFT: Use this to align/shift/move the IRs (+/- 100 samples).",
        "IR RIGHT SHIFT: Use this to align/shift/move the IRs (+/- 100 samples).",
        "IR VOL LEFT: Adjust the volume for this channel. Negative values invert R phase.",
        "IR VOL RIGHT: Adjust the volume for this channel. Negative values invert R phase.",

        //R5.00 MODULATION 1
        //e_Mod1Type, e_Mod1Loc, e_Mod1Enabled, e_Mod1Rate, e_Mod1Mix, e_Mod1Depth, e_Mod1Bal, e_Mod1LP, e_Mod1Vol,
        "MOD TYPE: Select the Mod effect type.", //38
        "MOD LOCATION: Place the MOD effect in the signal path.",
        "", //"MOD ENABLE: Turn the effect on or off.",
        "MOD: Select the control ? for help.", //Rate
        "MOD: Select the control ? for help.", //Mix
        "MOD: Select the control ? for help.", //Depth
        "MOD: Select the control ? for help.", //Bal
        "MOD: Select the control ? for help.", //Voice
        "MOD: Select the control ? for help.", //Vol

        //R5.00 MODULATION 2
        "MOD TYPE: Select the Mod effect type.", //47
        "MOD LOCATION: Place the MOD effect in the signal path.",
        "", //"MOD ENABLE: Turn the effect on or off.",
        "MOD: Select the control ? for help.", //Rate
        "MOD: Select the control ? for help.", //Mix
        "MOD: Select the control ? for help.", //Depth
        "MOD: Select the control ? for help.", //Bal
        "MOD: Select the control ? for help.", //Voice
        "MOD: Select the control ? for help.", //Vol

        //R5.00 DELAY
        //e_DelEnabled, e_DelTime, e_DelMix, e_DelOffset, e_DelRepeat, e_DelBal, e_DelDuck,
        "",
        "DELAY TIME : Adjust the amount of time between echoes.",                          //57
        "DELAY MIX: Adjust the blend amount between the clean and delayed signal." ,
        "DELAY OFFSET: Adjust the time diff between L and R delays.",
        "DELAY REPEATS: Adjust how many echoes will be recreated.",
        "DELAY BAL: Adjust the Left/Right balance of the effect.",
        "DELAY TONE: Reduce the high frequencies of the echoes.",
        "DELAY DUCK: Reduce the effect volume when playing.",         

        //R5.00 REVERB
        //e_RevEnabled, e_RevMode, e_RevMix, e_RevTime, e_RevBal, e_RevChor, e_RevSize, e_RevLP, e_RevHP, e_RevPreD, e_RevDuck,
        "",
        "REVERB MODE: Adjust the mode/style of reverb to apply.",                         //65
        "REVERB MIX: Adjust the blend amount between the clean and delayed signal." ,    
        "REVERB TIME/DECAY: Adjust how long the reverb echoes will persist.",            
        "REVERB BAL: Adjust the Left/Right balance of the effect.",                      
        "REVERB CHORUS: Adjust the amount of chorus effect to apply.",                   
        "REVERB SIZE: Adjust the reverb chamber room size.",
        "REVERB LOW PASS: Reduce the reverb high frequency response.",
        "REVERB HIGH PASS: Reduce the reverb low frequency response.",
        "REVERB PREDELAY: Time before the first sound reflections occur.",
        "REVERB DUCK: Reduce the effect volume when playing.",                            //74   

        "MIXER 2: Path 1 Enable/Disable.",
        "MIXER 2: Path 2 Enable/Disable.",
        "MIXER 2: Path 1 Left volume.",
        "MIXER 2: Path 1 Right volume.",
        "MIXER 2: Path 2 Left volume.",
        "MIXER 2: Path 2 Right volume.", //80
        
    };

    //R5.00 Default MOD help language strings (English).
    juce::String ModHelpString[26] = 
    {   
        "",
        "Chorus: Oscillating frequency modulation.",
        "Tremolo: Classic volume modulator.",
        "Mod Filter A: Oscillating wah pedal. Tone sets the filter Q.",
        "Phaser: Oscillating phase pedal.",
        "Autowah: Envelope filter. Wah triggered by playing volume.",
        "Octa Waver: Chorus with fixed up/dn speeds to create an octave.",
        "Organa: Chorus with fixed up/dn speeds to create an octave up/dn.",
        "Flange: Very slow frequency modulation.",
        "Fiffy: Chorus with fixed up/dn speeds to create a fifth note.",
        "UniChorus: One direction chorus modulation.",
        "Wide Load: Stereo slap back delay.",
        "Mono synth: Voice selects waveform (10,20,30...). Neck Pickup.",
        "Mono synth: A220 sample waveform req'd. Neck Pickup.",
        "Mono synth: A220 sample Req'd. Neck Pickup.",
        "Mono with decay. A220 note sample req'd. Clean Neck Pickup. Silence triggers new note.", //R2.22 end of Modulations       
        "Rotobox: Stereo Tremolo effect.",
        "Mini Echo: Reduced ability echo pedal. Mod1/Mod2 channel swap.",
        "Mini Verb: Reduced ability reverb pedal.",
        "Ambience A: Wide small room reverb. Mod1/Mod2 channel swap.",
        "Ambience B: Small room reverb. Mod1/Mod2 channel swap.",
        "Mod Filter B: Oscillating Mid Cut filter. High CPU usage.",
        "Mod Filter C: Oscillating High/low pass filter. Low CPU usage.",
        "Video Game: Chorus with fixed speeds to create note flurry.",
        "Double Chorus: Dual Oscillating frequency modulators.",
        "Index 24: No help defined.",
    };

    //R4.00 Default MOD help language strings (English).
    std::string PedalHelpString[40] =
    {
       "No pedal selected.",
       "Mako OverDrive",
       "Distorty",
       "Space Fuzz",
       "Chimera",
       "Mako Compressor - Simple compressor that has distortion qualities.",
       "The Zone - Classic Metal pedal.",
       "Synth Drive",
       "Basic Fuzz",
       "Distortion EQ 1",
       "OverDrive EQ 1",
       "Bright Comp",
       "Howler",
       "MD2 OG AMP - Dist and Chimera combo. Best on clean channel(0).",
       "Distortion EQ 3",
       "Amp Enhancer",
       "Simple OverDrive",
       "70's Crunch",
       "Bass Bronzer",
       "Thrasher - Distortion geared to fast dry playing.",
       "Chimera+",
       "Fangorn",
       "Speaker Sim",
       "Amp Sim",      //24
       "6 Band EQ",
       "5 Band EQ",
       "Stereo EQ",
       "Parametric EQ",
       "Treble Boost",
       "Gates of Hell",
       "Bronzer",
       "Swell Attack",   //32
       "OverDrive EQ 2", 
       "Lame Duck",
       "Shelf EQ",
       "Tilted Amplifier",
       "Stereo Enhancer",  //37

    };

    //R2.22 Default MOD help language strings (English).
    std::string PedalHelpString2[40] =
    {
       "Select a pedal from the Effect Type drop down list.",
       "Dual band EQ with soft clipping. Can add picking clarity.",                                //R2.22 Mako OverDrive.
       "Adjustable mid boost filter with voice(Q) and Drive. Soft Clipping.",                      //R2.22 Distorty.
       "Adjustabe Fuzz with additional fizz.",                                                     //R5.00 Space Fuzz.
       "Low and High pass filters with soft clipping that gives a bright amp sound.",              //R2.22 Chimera.
       "Aggressive settings will distort. Use drive to further compress and distort.",             //R2.22 Mako Compressor.
       "Mid boost distortion pedal with post gain Bass and Treble adjustments.",                   //R2.22 The Zone.
       "Mild OD with a synth style envelope based harmonic effect. Touch sensitive.",              //R2.22 Synth Drive.
       "Simple bass boost Fuzz pedal.",                                                            //R5.00 Basic Fuzz.  
       "Dist pedal with pre-gain EQ and post gain Low Pass filter.",                               //R4.00 Distortion EQ 1.
       "Dist pedal with pre-gain EQ, mix option, and post gain high cut filter.",                  //R4.00 Distortion EQ 2.  
       "Fixed compressor settings with optional brightness filter.",                               //R5.00 Bright Comp.
       "Basic distortion pedal combined with an auto wah",                                         //R2.22 Howler.
       "Fixed Q mid freq boost can be adjusted by freq and gain.",                                 //R2.22 MD2 OG AMP - Distorty 2.
       "Dist pedal with pre-gain steep Low Cut, EQ, and post gain high cut filter.",               //R4.00 Distortion EQ 3.
       "Dual bandpass low gain enhancements.",                                                     //R2.22 Enhancer.
       "A generic mid boost overdrive. Mid filter with soft clipping stage.",                      //R2.22 Simple OD.
       "Generic mid boost distortion with post gain EQ. Soft gain stage.",                         //R2.22 70s Crunch.
       "Has dual band gain stages and signal rectify to create an octave distortion.",             //R2.22 Bronzer.
       "Dual overdrive effect with an 80's thrash metal tone.",                                    //R4.00 Thrasher.
       "Low and High with soft clipping. Mid boost. Best before clean amps.",                      //R2.22 Chimera+.
       "Crisp hard clipping distortion with Bass and Treble control.",                             //R4.00 Fangorn.
       "Create a filter based speaker. Good for Path 2 use.",                                      //R4.00 Speaker Sim.
       "Select 1 of 10 voices (0-.1, .1-.2, .2-.3, etc). Good for Path 2 use. Edit Low Cut first.",//R4.00 Amp Sim.
       "Use to tweak the tone entering the amp block.",                                            //R4.00 5 Band EQ. 
       "Use to tweak the tone entering the amp block.",                                            //R4.00 6 Band EQ.
       "Use to tweak the tone entering the amp block. Use in stereo mode.",                        //R4.00 Stereo EQ.
       "Use to customize the tone entering the amp block.",                                        //R4.00 Para EQ.
       "Wide (low Q) filter with boost. Add Drive to create custom drive tones.",                  //R4.00 Treble Booster.
       "Three noise reduction methods to get it under control.",                                   //R4.00 Noise Gate.
       "Has dual band gain stages and signal rectify to create an octave distortion.",             //R2.22 Bronzer.
       "Auto volume envelope. Resets with silence.",                                               //R5.00 Swell Attack.
       "Graphic EQ with gain stage to dial in tones with lower gain amps.",                        //R5.00 OverDrive EQ 2.
       "A ducking boost using filters to assist in note singing and sustain.",                     //R5.00 Lame Duck.
       "High and low freq Shelf EQ with mid filter assist.",                                       //R5.00 Shelf EQ.
       "Shelf filter based pre amp eq that creates a tilted response. Good on path 2.",            //R5.00 Tilted Amplifier.
       "Stereo enhancers to help create a stereo image field.",                                    //R5.00 Stereo Enhancer.
    };

    //R5.00 PreDefined PEDAL help strings.    
    //R5.00 Help index can reach 20. 11 is the max right now.
    struct t_PedalKnobHelp
    {
        juce::String Help[12];
    };
    t_PedalKnobHelp PedalKnobHelp[40];
    void HELP_DefinePedalHelp();

    //R5.00 PreDefined MODULATION help strings.    
    struct t_PedalModHelp
    {
        juce::String Help[6];
    };
    t_PedalModHelp ModKnobHelp[26];
    void HELP_DefineModHelp();

    juce::String SetupName_Current = "";
    juce::String SetupPath_Current = "";

    std::unique_ptr<juce::FileChooser> dlgFile;

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MakoDist01AudioProcessorEditor)


public:
    
    //R1.00 Define our SLIDER attachment variables.
    std::unique_ptr <juce::AudioProcessorValueTreeState::SliderAttachment> ParAtt[KNOBCOUNT];
    //std::unique_ptr <juce::AudioProcessorValueTreeState::ComboBoxAttachment> ParPedMode[9];  //R3.10 Pedal Mode list boxes. Index 0-not used.
    std::unique_ptr <juce::AudioProcessorValueTreeState::ComboBoxAttachment> ParAmpChan;     //
    std::unique_ptr <juce::AudioProcessorValueTreeState::ComboBoxAttachment> ParIRL;         //
    std::unique_ptr <juce::AudioProcessorValueTreeState::ComboBoxAttachment> ParIRR;         //
    std::unique_ptr <juce::AudioProcessorValueTreeState::ComboBoxAttachment> ParMod1Type;    //
    std::unique_ptr <juce::AudioProcessorValueTreeState::ComboBoxAttachment> ParMod2Type;    //
    std::unique_ptr <juce::AudioProcessorValueTreeState::ComboBoxAttachment> ParRevMode;     //

};

