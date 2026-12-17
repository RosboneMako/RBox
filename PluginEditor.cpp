/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin editor.

  ==============================================================================
*/
//#include <chrono> //R5.00 Used for Process Block Timer.
#include "PluginProcessor.h"
#include "PluginEditor.h"

//==============================================================================
MakoDist01AudioProcessorEditor::MakoDist01AudioProcessorEditor (MakoDist01AudioProcessor& p)
    : AudioProcessorEditor (&p), makoProcessor (p)
{
    addMouseListener(this, true);
    
    // Make sure that before the constructor has finished, you've set the
    // editor's size to whatever you need it to be.
    setSize(800, 340);

    //R5.00 Background and Log graph image. 
    imgBack = juce::ImageCache::getFromMemory(BinaryData::rbox_back_png, BinaryData::rbox_back_pngSize);
    
    //R5.00 Background images for each type of signal path block.
    img_Panel_01_Amp = juce::ImageCache::getFromMemory(BinaryData::panel_01_amp_jpg, BinaryData::panel_01_amp_jpgSize);
    img_Panel_01_AmpSim = juce::ImageCache::getFromMemory(BinaryData::panel_01_ampsim_jpg, BinaryData::panel_01_ampsim_jpgSize);
    img_Panel_01_RackBlk1 = juce::ImageCache::getFromMemory(BinaryData::panel_01_rackblk_jpg, BinaryData::panel_01_rackblk_jpgSize);
    img_Panel_01_Azure = juce::ImageCache::getFromMemory(BinaryData::panel_01_azure_jpg, BinaryData::panel_01_azure_jpgSize);
    img_Panel_01_SpkrSim = juce::ImageCache::getFromMemory(BinaryData::panel_02_rackblk_jpg, BinaryData::panel_02_rackblk_jpgSize);
    img_Panel_01_Green = juce::ImageCache::getFromMemory(BinaryData::panel_01_green_jpg, BinaryData::panel_01_green_jpgSize);
    img_Panel_01_Grey = juce::ImageCache::getFromMemory(BinaryData::panel_01_grey_jpg, BinaryData::panel_01_grey_jpgSize);
    img_Panel_01_IO = juce::ImageCache::getFromMemory(BinaryData::panel_01_io_jpg, BinaryData::panel_01_io_jpgSize);
    img_Panel_01_Mod1 = juce::ImageCache::getFromMemory(BinaryData::panel_02_mod1_jpg, BinaryData::panel_02_mod1_jpgSize);
    img_Panel_01_Yellow = juce::ImageCache::getFromMemory(BinaryData::panel_01_yellow_jpg, BinaryData::panel_01_yellow_jpgSize);
    img_Panel_01_Orange = juce::ImageCache::getFromMemory(BinaryData::panel_01_orange_jpg, BinaryData::panel_01_orange_jpgSize);
    img_Panel_01_Pink = juce::ImageCache::getFromMemory(BinaryData::panel_01_pink_png, BinaryData::panel_01_pink_pngSize);
    img_Panel_01_Purple = juce::ImageCache::getFromMemory(BinaryData::panel_01_purple_jpg, BinaryData::panel_01_purple_jpgSize);
    img_Panel_01_Verb = juce::ImageCache::getFromMemory(BinaryData::panel_01_verb_jpg, BinaryData::panel_01_verb_jpgSize);
    img_Panel_01_Red = juce::ImageCache::getFromMemory(BinaryData::panel_01_red_jpg, BinaryData::panel_01_red_jpgSize);
    img_Panel_01_Delay = juce::ImageCache::getFromMemory(BinaryData::panel_01_delay_png, BinaryData::panel_01_delay_pngSize);
    img_Panel_01_White = juce::ImageCache::getFromMemory(BinaryData::panel_01_white_jpg, BinaryData::panel_01_white_jpgSize);
    img_Panel_Perform = juce::ImageCache::getFromMemory(BinaryData::panel_perform_jpg, BinaryData::panel_perform_jpgSize);
    img_Panel_Splash = juce::ImageCache::getFromMemory(BinaryData::panel_splash_png, BinaryData::panel_splash_pngSize);

    //R5.00 Output VU meter.
    img_VUOutput = juce::ImageCache::getFromMemory(BinaryData::vu_output_01_png, BinaryData::vu_output_01_pngSize);

    //R5.00 Freq Sweep Log Graph.
    imgLogGraph = juce::ImageCache::getFromMemory(BinaryData::panel_graphlog_png, BinaryData::panel_graphlog_pngSize);

    //R5.00 Control Extension image. Default, +, -, and Help.
    img_SldExten = juce::ImageCache::getFromMemory(BinaryData::sldextension_png, BinaryData::sldextension_pngSize);

    //R5.00 Signal path images for several styles of pedals.
    img_pedal_on[0] = juce::ImageCache::getFromMemory(BinaryData::ped_on_png, BinaryData::ped_on_pngSize);
    img_pedal_on2[0] = juce::ImageCache::getFromMemory(BinaryData::ped_on2_png, BinaryData::ped_on2_pngSize);
    img_pedal_on[1] = juce::ImageCache::getFromMemory(BinaryData::ped2_on_png, BinaryData::ped2_on_pngSize);
    img_pedal_on2[1] = juce::ImageCache::getFromMemory(BinaryData::ped2_on2_png, BinaryData::ped2_on2_pngSize);
    img_pedal_on[2] = juce::ImageCache::getFromMemory(BinaryData::ped3_on_png, BinaryData::ped3_on_pngSize);
    img_pedal_on2[2] = juce::ImageCache::getFromMemory(BinaryData::ped3_on2_png, BinaryData::ped3_on2_pngSize);
    img_pedal_on[3] = juce::ImageCache::getFromMemory(BinaryData::ped4_on_png, BinaryData::ped4_on_pngSize);
    img_pedal_on2[3] = juce::ImageCache::getFromMemory(BinaryData::ped4_on2_png, BinaryData::ped4_on2_pngSize);
    img_pedal_on[4] = juce::ImageCache::getFromMemory(BinaryData::ped5_on_png, BinaryData::ped5_on_pngSize);
    img_pedal_on2[4] = juce::ImageCache::getFromMemory(BinaryData::ped5_on2_png, BinaryData::ped5_on2_pngSize);
    img_pedal_on[5] = juce::ImageCache::getFromMemory(BinaryData::ped6_on_png, BinaryData::ped6_on_pngSize);
    img_pedal_on2[5] = juce::ImageCache::getFromMemory(BinaryData::ped6_on2_png, BinaryData::ped6_on2_pngSize);
    img_pedal_on[6] = juce::ImageCache::getFromMemory(BinaryData::ped7_on_png, BinaryData::ped7_on_pngSize);
    img_pedal_on2[6] = juce::ImageCache::getFromMemory(BinaryData::ped7_on2_png, BinaryData::ped7_on2_pngSize);
    img_pedal_on[7] = juce::ImageCache::getFromMemory(BinaryData::ped8_on_png, BinaryData::ped8_on_pngSize);
    img_pedal_on2[7] = juce::ImageCache::getFromMemory(BinaryData::ped8_on2_png, BinaryData::ped8_on2_pngSize);
    img_pedal_on[8] = juce::ImageCache::getFromMemory(BinaryData::ped_blk_on_png, BinaryData::ped_blk_on_pngSize);
    img_pedal_on2[8] = juce::ImageCache::getFromMemory(BinaryData::ped_blk_on2_png, BinaryData::ped_blk_on2_pngSize);
    img_pedal_on[9] = juce::ImageCache::getFromMemory(BinaryData::ped9_on_png, BinaryData::ped9_on_pngSize);
    img_pedal_on2[9] = juce::ImageCache::getFromMemory(BinaryData::ped9_on2_png, BinaryData::ped9_on2_pngSize);
    img_pedal_on[10] = juce::ImageCache::getFromMemory(BinaryData::ped10_on_png, BinaryData::ped10_on_pngSize);
    img_pedal_on2[10] = juce::ImageCache::getFromMemory(BinaryData::ped10_on2_png, BinaryData::ped10_on2_pngSize);

    //R5.00 Modulation, Delay, and Reverb signal path images.
    imgMod1_On = juce::ImageCache::getFromMemory(BinaryData::mod1_on_png, BinaryData::mod1_on_pngSize);
    imgMod1_On2 = juce::ImageCache::getFromMemory(BinaryData::mod1_on2_png, BinaryData::mod1_on2_pngSize);
    imgMod2_On = juce::ImageCache::getFromMemory(BinaryData::mod2_on_png, BinaryData::mod2_on_pngSize);
    imgMod2_On2 = juce::ImageCache::getFromMemory(BinaryData::mod2_on2_png, BinaryData::mod2_on2_pngSize);
    imgDel_On = juce::ImageCache::getFromMemory(BinaryData::delay_on_png, BinaryData::delay_on_pngSize);
    imgRev_On = juce::ImageCache::getFromMemory(BinaryData::reverb_on_png, BinaryData::reverb_on_pngSize);
    
    //R5.00 Initialize the HELP string array indexes.
    HELP_DefinePedalHelp();
    for (int t = 0; t < 260; t++) HelpString[t] = &LangStringHelp[t];
    HELP_DefineModHelp();

    //****************************************************************************************
    //R2.00 INITIALIZE OUR CUSTOM CONTROLS.
    //****************************************************************************************
    //R5.00 Initialize the ROTARY tracking array. Set to TRUE in GUI_Init_Large_Slider.
    for (int t = 0; t < KNOBCOUNT; t++) sldKnob_LargeRotary[t] = false;
     
    //R5.00 Define JUCE Sliders
    GUI_Init_Switch_Slider(&sldKnob[e_InEnabled], *makoProcessor.Setting[e_InEnabled], 0, 1, 1, "");
    GUI_Init_Large_Slider(e_InGate,  0.0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_InGateF, 0.0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_InGain,  0.0f, 1.0f, .01f, "");
        
    GUI_Init_Large_Slider( e_OutLP, 20, 5000, 10, " Hz");
    GUI_Init_Large_Slider(e_OutHP, 2000, 20000, 100, " Hz");

    GUI_Init_Switch_Slider(&sldKnob[e_AmpMode], *makoProcessor.Setting[e_AmpMode], 0, 1, 1, "");
    GUI_Init_Switch_Slider(&sldKnob[e_AmpEnabled], *makoProcessor.Setting[e_AmpEnabled], 0, 1, 1, "");      //R5.00
    GUI_Init_Large_Slider(e_AmpQual, .0f, 3.0f, 1.0f, "");
    GUI_Init_Large_Slider(e_AmpGain, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpLP, 2000, 12000, 100, "");
    GUI_Init_Large_Slider(e_AmpSlope, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpThump, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpAir, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpAirF, 500, 3500, 50, "");       //R5.00
    GUI_Init_Large_Slider(e_AmpBoom, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpCrisp, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider( e_AmpPower, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpSag,    .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpClean,  .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpVol,    .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpEQMode,  0, 10, 1, "");
    GUI_Init_Large_Slider(e_AmpEQ1,    .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpEQ2,    .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpEQ3,    .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpEQ4,    .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpEQ5,    .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_AmpEQ6,    .0f, 1.0f, .01f, "");

    GUI_Init_Switch_Slider(&sldKnob[e_IREnabled], *makoProcessor.Setting[e_IREnabled], 0, 1, 1, "");        //R5.00
    GUI_Init_Switch_Slider(&sldKnob[e_IRQual], *makoProcessor.Setting[e_IRQual], 0, 1, 1, "");
    GUI_Init_Small_Slider(&sldKnob[e_IRL], *makoProcessor.Setting[e_IRL], .0f, 199.0f, 1.0f, "");           
    GUI_Init_Small_Slider(&sldKnob[e_IRR], *makoProcessor.Setting[e_IRR], .0f, 199.0f, 1.0f, "");           
    GUI_Init_Small_Slider(&sldKnob[e_IRLVoice], *makoProcessor.Setting[e_IRLVoice], .0f, 1.0f, .01f, "");   
    GUI_Init_Small_Slider(&sldKnob[e_IRRVoice], *makoProcessor.Setting[e_IRRVoice], .0f, 1.0f, .01f, "");   
    GUI_Init_Small_Slider(&sldKnob[e_IRLSize], *makoProcessor.Setting[e_IRLSize], -100.0f, 100.0f, 1.0f, "");
    GUI_Init_Small_Slider(&sldKnob[e_IRRSize], *makoProcessor.Setting[e_IRRSize], -100.0f, 100.0f, 1.0f, "");
    GUI_Init_Small_Slider(&sldKnob[e_IRLVol], *makoProcessor.Setting[e_IRLVol], .0f, 1.0f, .01f, "");       
    GUI_Init_Small_Slider(&sldKnob[e_IRRVol], *makoProcessor.Setting[e_IRRVol], .0f, 1.0f, .01f, "");       

    GUI_Init_Large_Slider(e_Mod1Type, .0f, 21.0f, 1.0f, "");
    GUI_Init_Large_Slider(e_Mod1Loc,  .0f, 1.0f, .01f, "");
    GUI_Init_Switch_Slider(&sldKnob[e_Mod1Enabled],*makoProcessor.Setting[e_Mod1Enabled], .0f, 1.0f, 1.0f, "");
    GUI_Init_Large_Slider(e_Mod1Rate,  .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mod1Depth,  .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mod1LP,  .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mod1Mix, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mod1Bal, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mod1Vol, .0f, 1.0f, .01f, "");
    
    GUI_Init_Large_Slider(e_Mod2Type,  .0f, 21.0f, 1.0f, "");
    GUI_Init_Large_Slider(e_Mod2Loc,   .0f, 1.0f, .01f, "");
    GUI_Init_Switch_Slider(&sldKnob[e_Mod2Enabled],*makoProcessor.Setting[e_Mod2Enabled], .0f, 1.0f, 1.0f, "");
    GUI_Init_Large_Slider(e_Mod2Rate,  .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mod2Depth, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mod2LP,    .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mod2Mix,   .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mod2Bal,   .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mod2Vol,   .0f, 1.0f, .01f, "");         //R3.10 60

    GUI_Init_Switch_Slider(&sldKnob[e_DelEnabled], *makoProcessor.Setting[e_DelEnabled], 0.0f, 1.0f, 1.0f, "");
    GUI_Init_Large_Slider(e_DelTime,  .0f, 1.0f, .01f, "");         //R3.10 61
    GUI_Init_Large_Slider(e_DelMix,   .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_DelOffset,.0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_DelRepeat,.0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_DelBal,   .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_DelTone,  .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_DelDuck,  .0f, 1.0f, .01f, "");
    
    GUI_Init_Switch_Slider(&sldKnob[e_RevEnabled], *makoProcessor.Setting[e_RevEnabled], 0.0f, 1.0f, 1.0f, "");
    GUI_Init_Small_Slider(&sldKnob[e_RevMode], *makoProcessor.Setting[e_RevMode], 0, 20, 1, "");                //R3.10 67
    GUI_Init_Large_Slider(e_RevMix,  .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_RevTime, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_RevBal,  .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_RevChor, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_RevSize, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_RevLP,   500.0f, 5500.0f, 10.0f, " Hz");
    GUI_Init_Large_Slider(e_RevHP,   50.0f, 550.0f, 10.0f, " Hz");
    GUI_Init_Large_Slider(e_RevPreD, .0f, 200.0f, 1.0f, " mS");
    GUI_Init_Large_Slider(e_RevDuck, .0f, 1.0f, .01f, "");

    GUI_Init_Switch_Slider(&sldKnob[e_Mix2P1Enabled], *makoProcessor.Setting[e_Mix2P1Enabled], .0f, 1.0f, 1.0f, "");
    GUI_Init_Switch_Slider(&sldKnob[e_Mix2P2Enabled], *makoProcessor.Setting[e_Mix2P2Enabled], .0f, 1.0f, 1.0f, "");
    GUI_Init_Large_Slider(e_Mix2P1L, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mix2P1R, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mix2P2L, .0f, 1.0f, .01f, "");
    GUI_Init_Large_Slider(e_Mix2P2R, .0f, 1.0f, .01f, "");
    
    //R5.00 Initialize all of the pedals, 20 variables each.
    for (int t = 0; t < (e_PedalCnt - 1); t++)
    {
        GUI_Init_Large_Slider(e_P1Mode + (t * e_PedalVarCnt), 0, 100, 1, "");             //R3.10 77
        GUI_Init_Switch_Slider(&sldKnob[e_P1Enabled + (t * e_PedalVarCnt)], *makoProcessor.Setting[e_P1Enabled + (t * e_PedalVarCnt)], 0, 1, 1, "");
        GUI_Init_Large_Slider(e_P1Mix + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1Vol + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1Drive1 + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1Drive2 + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1Drive3 + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1Drive4 + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F1Gain + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F1Freq + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F1Q + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F2Gain + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F2Freq + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F2Q + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F3Gain + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F3Freq + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F3Q + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F4Gain + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F4Freq + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
        GUI_Init_Large_Slider(e_P1F4Q + (t * e_PedalVarCnt), .0f, 1.0f, .01f, "");
    }
 
    GUI_Init_Large_Slider(e_Scene1, 0, 65535, 1, "");
    GUI_Init_Large_Slider(e_Scene2, 0, 65535, 1, "");
    GUI_Init_Large_Slider(e_Scene3, 0, 65535, 1, "");
    GUI_Init_Large_Slider(e_Scene4, 0, 65535, 1, "");
    GUI_Init_Large_Slider(e_Scene5, 0, 65535, 1, "");
    GUI_Init_Large_Slider(e_Scene6, 0, 65535, 1, "");
    GUI_Init_Large_Slider(e_Scene7, 0, 65535, 1, "");
    GUI_Init_Large_Slider(e_Scene8, 0, 65535, 1, "");
    GUI_Init_Large_Slider(e_Scene9, 0, 65535, 1, "");
    GUI_Init_Large_Slider(e_Scene10, 0, 65535, 1, "");


    int Xoff = 110;
    //R5.00 Define the knob (slider) positions on the screen/UI.
    KNOB_DefinePosition(e_InEnabled, 705, 113, 80, 20, "Enable", true);
    KNOB_DefinePosition(e_InGain, 320, 196, 70, 75, "Gain", true);
    KNOB_DefinePosition(e_InGate, 420, 196, 70, 75, "Noise Gate", true);
    KNOB_DefinePosition(e_InGateF, 520, 196, 70, 75, "Freq Gate", true);
    sldKnob[e_InGain].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B));
    sldKnob[e_InGate].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B));
    sldKnob[e_InGateF].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B));
  
    //R5.00 Output    
    KNOB_DefinePosition(e_OutHP, 220, 196, 70, 75, "Low Cut", true);
    KNOB_DefinePosition(e_OutLP, 295, 196, 70, 75, "High Cut", true);
    sldKnob[e_OutHP].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B));
    sldKnob[e_OutLP].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B));


    //R5.00 Amp
    KNOB_DefinePosition(e_AmpMode, 555, 113, 90, 20, "Mono/Stereo", true);
    KNOB_DefinePosition(e_AmpEnabled, 705, 113, 80, 20, "", true);
    KNOB_DefinePosition(e_AmpVol, 10 + Xoff, 160, 60, 60, "Volume", true);
    KNOB_DefinePosition(e_AmpGain, 70 + Xoff, 160, 60, 60, "Gain", true);
    KNOB_DefinePosition(e_AmpThump, 130 + Xoff, 160, 60, 60, "Thump", true);
    KNOB_DefinePosition(e_AmpAir, 190 + Xoff, 160, 60, 60, "Air", true);
    KNOB_DefinePosition(e_AmpAirF, 250 + Xoff, 160, 60, 60, "Air F", true);
    KNOB_DefinePosition(e_AmpPower, 310 + Xoff, 160, 60, 60, "Power", true);
    KNOB_DefinePosition(e_AmpQual, 540, 160, 60, 60, "Quality", true);
    KNOB_DefinePosition(e_AmpSlope, 600, 160, 60, 60, "Slope", true);    
    KNOB_DefinePosition(e_AmpSag, 660, 160, 60, 60, "Sag", true);
    KNOB_DefinePosition(e_AmpClean, 720, 160, 60, 60, "Mix", true);
    
    sldKnob[e_AmpQual].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000007));
    sldKnob[e_AmpSlope].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000007));
    sldKnob[e_AmpThump].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000006));
    sldKnob[e_AmpAir].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000006));
    sldKnob[e_AmpAirF].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000006));
    sldKnob[e_AmpPower].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000006));
    sldKnob[e_AmpSag].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000007));
    sldKnob[e_AmpClean].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000007));
    sldKnob[e_AmpVol].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000006));
        
    KNOB_DefinePosition(e_AmpBoom, 10 + Xoff, 250, 60, 60, "Boom", true);
    KNOB_DefinePosition(e_AmpCrisp, 70 + Xoff, 250, 60, 60, "Crisp", true);
    KNOB_DefinePosition(e_AmpEQMode, 190 + Xoff, 250, 60, 60, "EQ Mode", true);
    KNOB_DefinePosition(e_AmpEQ1, 250 + Xoff, 250, 60, 60, "", true);
    KNOB_DefinePosition(e_AmpEQ2, 310 + Xoff, 250, 60, 60, "", true);
    KNOB_DefinePosition(e_AmpEQ3, 370 + Xoff, 250, 60, 60, "", true);
    KNOB_DefinePosition(e_AmpEQ4, 430 + Xoff, 250, 60, 60, "", true);
    KNOB_DefinePosition(e_AmpEQ5, 490 + Xoff, 250, 60, 60, "", true);
    KNOB_DefinePosition(e_AmpEQ6, 550 + Xoff, 250, 60, 60, "", true);
    KNOB_DefinePosition(e_AmpLP, 610 + Xoff, 250, 60, 60, "", true);
    sldKnob[e_AmpGain].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000006));
    sldKnob[e_AmpBoom].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000008));
    sldKnob[e_AmpCrisp].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000008));    
    sldKnob[e_AmpEQMode].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000008));
    sldKnob[e_AmpEQ1].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000008));
    sldKnob[e_AmpEQ2].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000008));
    sldKnob[e_AmpEQ3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000008));
    sldKnob[e_AmpEQ4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000008));
    sldKnob[e_AmpEQ5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000008));
    sldKnob[e_AmpEQ6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000008));
    sldKnob[e_AmpLP].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000008));

    //R5.00 IR
    KNOB_DefinePosition(e_IREnabled, 705, 113, 80, 20, "", true);
    KNOB_DefinePosition(e_IRQual, 405, 113, 80, 20, "", true);
    KNOB_DefinePosition(e_IRLVoice, 175, 245, 180, 20, "L Mix", true);
    KNOB_DefinePosition(e_IRRVoice, 175, 275, 180, 20, "R Mix", true);
    KNOB_DefinePosition(e_IRLSize, 365, 245, 180, 20, "L Shift", true);
    KNOB_DefinePosition(e_IRRSize, 365, 275, 180, 20, "R Shift", true);
    KNOB_DefinePosition(e_IRLVol, 555, 245, 180, 20, "L Vol", true);
    KNOB_DefinePosition(e_IRRVol, 555, 275, 180, 20, "R Vol", true);

    //R5.00 Modulation 1
    KNOB_DefinePosition(e_Mod1Enabled, 705, 117, 80, 20, "", true);
    KNOB_DefinePosition(e_Mod1Rate,  220, 193, 70, 75, "Rate / Gliss", true);
    KNOB_DefinePosition(e_Mod1Depth, 300, 193, 70, 75, "Depth / Decay", true);
    KNOB_DefinePosition(e_Mod1LP,    380, 193, 70, 75, "Tone / Voice", true);
    KNOB_DefinePosition(e_Mod1Mix,   460, 193, 70, 75, "Mix", true);
    KNOB_DefinePosition(e_Mod1Bal,   540, 193, 70, 75, "Balance", true);
    KNOB_DefinePosition(e_Mod1Vol,   620, 193, 70, 75, "Volume", true);
    sldKnob[e_Mod1Rate].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A)); //1 - White Plastic
    sldKnob[e_Mod1Depth].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));
    sldKnob[e_Mod1LP].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));
    sldKnob[e_Mod1Mix].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));
    sldKnob[e_Mod1Bal].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));
    sldKnob[e_Mod1Vol].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));

    //R5.00 Modulation 2
    KNOB_DefinePosition(e_Mod2Enabled, 705, 117, 80, 20, "", true);
    KNOB_DefinePosition(e_Mod2Rate, 160, 175, 70, 75, "Rate / Gliss", true);
    KNOB_DefinePosition(e_Mod2Depth, 240, 175, 70, 75, "Depth / Decay", true);
    KNOB_DefinePosition(e_Mod2LP, 320, 175, 70, 75, "Tone / Voice", true);
    KNOB_DefinePosition(e_Mod2Mix, 400, 175, 70, 75, "Mix", true);
    KNOB_DefinePosition(e_Mod2Bal, 480, 175, 70, 75, "Balance", true);
    KNOB_DefinePosition(e_Mod2Vol, 560, 175, 70, 75, "Volume", true);
    sldKnob[e_Mod2Rate].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000004));
    sldKnob[e_Mod2Depth].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000004));
    sldKnob[e_Mod2LP].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000004));
    sldKnob[e_Mod2Mix].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000004));
    sldKnob[e_Mod2Bal].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000004));
    sldKnob[e_Mod2Vol].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000004));

    //R5.00 Delay
    KNOB_DefinePosition(e_DelEnabled, 705, 120, 80, 20, "", true);
    KNOB_DefinePosition(e_DelMix,    180, 189, 70, 75, "Mix", true);
    KNOB_DefinePosition(e_DelTime,   260, 189, 70, 75, "Time", true);
    KNOB_DefinePosition(e_DelOffset, 340, 189, 70, 75, "Offset", true);
    KNOB_DefinePosition(e_DelRepeat, 420, 189, 70, 75, "Repeat", true);
    KNOB_DefinePosition(e_DelBal,    500, 189, 70, 75, "Balance", true);
    KNOB_DefinePosition(e_DelTone,   580, 189, 70, 75, "Tone", true);
    KNOB_DefinePosition(e_DelDuck,   660, 189, 70, 75, "Ducking", true);
    sldKnob[e_DelMix].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009)); //D
    sldKnob[e_DelTime].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));
    sldKnob[e_DelOffset].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));
    sldKnob[e_DelRepeat].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));
    sldKnob[e_DelBal].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));
    sldKnob[e_DelTone].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));
    sldKnob[e_DelDuck].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));

    //R5.00 Reverb
    KNOB_DefinePosition(e_RevEnabled, 705, 120, 80, 20, "", true);
    KNOB_DefinePosition(e_RevMix,  160, 195, 70, 75, "Mix", true);
    KNOB_DefinePosition(e_RevTime, 230, 195, 70, 75, "Decay", true);
    KNOB_DefinePosition(e_RevSize, 300, 195, 70, 75, "Room Size", true);
    KNOB_DefinePosition(e_RevPreD, 370, 195, 70, 75, "PreDelay", true);
    KNOB_DefinePosition(e_RevLP,   440, 195, 70, 75, "High Cut", true);
    KNOB_DefinePosition(e_RevHP,   510, 195, 70, 75, "Lo Cut", true);    
    KNOB_DefinePosition(e_RevDuck, 580, 195, 70, 75, "Ducking", true);
    KNOB_DefinePosition(e_RevBal,  650, 195, 70, 75, "Balance", true);
    KNOB_DefinePosition(e_RevChor, 720, 195, 70, 75, "Chorus", true);
    sldKnob[e_RevMix].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000C)); 
    sldKnob[e_RevTime].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000C));
    sldKnob[e_RevBal].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000C));
    sldKnob[e_RevChor].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000C));
    sldKnob[e_RevSize].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000C));
    sldKnob[e_RevLP].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000C));
    sldKnob[e_RevHP].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000C));
    sldKnob[e_RevPreD].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000C));
    sldKnob[e_RevDuck].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000C));


    //R5.00 Mixer 2 - Post Amp
    KNOB_DefinePosition(e_Mix2P1Enabled, 280, 175, 90, 20, "P1 On", true);
    KNOB_DefinePosition(e_Mix2P2Enabled, 537, 175, 90, 20, "P2 On", true);
    KNOB_DefinePosition(e_Mix2P1L, 225, 196, 70, 75, "Vol 1 L", true);//258
    KNOB_DefinePosition(e_Mix2P1R, 355, 196, 70, 75, "Vol 1 R", true);
    KNOB_DefinePosition(e_Mix2P2L, 481, 196, 70, 75, "Vol 2 L", true);
    KNOB_DefinePosition(e_Mix2P2R, 611, 196, 70, 75, "Vol 2 R", true);
    sldKnob[e_Mix2P1L].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B));
    sldKnob[e_Mix2P1R].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B));
    sldKnob[e_Mix2P2L].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B));
    sldKnob[e_Mix2P2R].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B));


    //R5.00 Define generic position of pedal knobs. These will change in code. Y must be 0 for drawing code to function!!!
    for (int t = e_P1Mode; t < e_P8F4Q; t++) KNOB_DefinePosition(t, 0, 0, 70, 70, "", true);
    
    //R3.00 AMPLIFIER selection dropdown.
    cbAmpList.setHasFocusOutline(true);
    cbAmpList.setColour(juce::ComboBox::focusedOutlineColourId, juce::Colour(0xFF00FF00));
    cbAmpList.setColour(juce::ComboBox::textColourId, juce::Colour(0xFFFFFFFF));
    cbAmpList.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF000000));
    cbAmpList.setColour(juce::ComboBox::arrowColourId, juce::Colour(192, 192, 192));
    cbAmpList.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xFFFF8000));
    addAndMakeVisible(cbAmpList);
    cbAmpList.onChange = [this] { cbAmpListChanged(); };
    cbAmpList.setSelectedId(1);
    DefAmp_UpdateList();
    cbAmpList.setVisible(false);

    //R3.00 IR selection dropdown.
    cbIRLList.setHasFocusOutline(true);
    cbIRLList.setColour(juce::ComboBox::focusedOutlineColourId, juce::Colour(0xFF00FF00));
    cbIRLList.setColour(juce::ComboBox::textColourId, juce::Colour(0xFFFFFFFF));
    cbIRLList.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF000000));
    cbIRLList.setColour(juce::ComboBox::arrowColourId, juce::Colour(192, 192, 192));
    cbIRLList.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xFFFF8000));
    addAndMakeVisible(cbIRLList);
    cbIRLList.onChange = [this] { cbIRLListChanged(); };
    cbIRLList.setVisible(false);

    cbIRRList.setHasFocusOutline(true);
    cbIRRList.setColour(juce::ComboBox::focusedOutlineColourId, juce::Colour(0xFF00FF00));
    cbIRRList.setColour(juce::ComboBox::textColourId, juce::Colour(0xFFFFFFFF));
    cbIRRList.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF000000));
    cbIRRList.setColour(juce::ComboBox::arrowColourId, juce::Colour(192, 192, 192));
    cbIRRList.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xFFFF8000));
    addAndMakeVisible(cbIRRList);
    cbIRRList.onChange = [this] { cbIRRListChanged(); };
    cbIRRList.setVisible(false);
    
    DefIR_UpdateList();

    //R3.10 Setup LOAD PRESET button.
    butPresetLoad.setButtonText("Load Preset");
    butPresetLoad.setClickingTogglesState(false);
    butPresetLoad.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butPresetLoad.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butPresetLoad.addListener(this);
    addAndMakeVisible(butPresetLoad);

    //R3.10 Setup SAVE PRESET button.
    butPresetSave.setButtonText("Save Preset");
    butPresetSave.setClickingTogglesState(false);
    butPresetSave.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butPresetSave.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butPresetSave.addListener(this);
    addAndMakeVisible(butPresetSave);

    //R3.10 Setup FREQUENCY SWEEP button.
    butFreqSweep.setButtonText("Freq Sweep");
    butFreqSweep.setClickingTogglesState(true);
    butFreqSweep.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butFreqSweep.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butFreqSweep.addListener(this);
    addAndMakeVisible(butFreqSweep);

    //R3.10 Setup TUNER button.
    butTuner.setButtonText("Tuner");
    butTuner.setClickingTogglesState(true);
    butTuner.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butTuner.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butTuner.addListener(this);
    addAndMakeVisible(butTuner);

    //R2.10 Setup VU button.
    butVUHide.setButtonText("VU off");
    butVUHide.setClickingTogglesState(true);
    butVUHide.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butVUHide.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butVUHide.addListener(this);
    addAndMakeVisible(butVUHide);

    //R5.00 Toggle the Knob Scroll modes.
    butUIStyle.setButtonText("UI Style");
    butUIStyle.setClickingTogglesState(true);
    butUIStyle.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butUIStyle.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butUIStyle.addListener(this);
    addAndMakeVisible(butUIStyle);

    //R2.10 Setup IR PULSE button.
    butIRPulse.setButtonText("IR Pulse");
    butIRPulse.setClickingTogglesState(false);
    butIRPulse.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butIRPulse.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butIRPulse.addListener(this);
    addAndMakeVisible(butIRPulse);

    
    //R4.00 Get Default Speaker IR.
    butGetDefIR.setButtonText("Load Spkr");
    butGetDefIR.setClickingTogglesState(false);
    butGetDefIR.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butGetDefIR.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butGetDefIR.addListener(this);
    addChildComponent(butGetDefIR);

    //R5.00 Set all EQ knobs to default (.5f).
    butResetEQ.setButtonText("Reset EQ");
    butResetEQ.setClickingTogglesState(false);
    butResetEQ.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butResetEQ.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butResetEQ.addListener(this);
    addChildComponent(butResetEQ);


    //R5.00 Toggle 4x Over sampling.
    butAmp4x.setButtonText("4x OS");
    butAmp4x.setClickingTogglesState(true);
    butAmp4x.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butAmp4x.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butAmp4x.addListener(this);
    addAndMakeVisible(butAmp4x);
     
    //R3.00 Setup Amplifier Definition button.
    butDefAmps.setButtonText("Define Amps");
    butDefAmps.setClickingTogglesState(false);
    butDefAmps.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butDefAmps.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butDefAmps.addListener(this);
    addAndMakeVisible(butDefAmps);
    
    //R3.00 Setup IR Definition button.
    butDefIRs.setButtonText("Define IRs");
    butDefIRs.setClickingTogglesState(false);
    butDefIRs.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butDefIRs.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butDefIRs.addListener(this);
    addAndMakeVisible(butDefIRs);
        
    
    //R4.00 Setup Amplifier Definition button.
    butDBase_Load.setButtonText("Restore Defs");
    butDBase_Load.setClickingTogglesState(false);
    butDBase_Load.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butDBase_Load.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butDBase_Load.addListener(this);
    addChildComponent(butDBase_Load);

    butDBase_Save.setButtonText("Backup Defs");
    butDBase_Save.setClickingTogglesState(false);
    butDBase_Save.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butDBase_Save.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butDBase_Save.addListener(this);
    addChildComponent(butDBase_Save);
    

    //R2.10 Setup AMP & IR paging.
    butPageUp.setButtonText("Page Up");
    butPageUp.setClickingTogglesState(false);
    butPageUp.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butPageUp.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butPageUp.addListener(this);
    addChildComponent(butPageUp);

    butPageDn.setButtonText("Page Down");
    butPageDn.setClickingTogglesState(false);
    butPageDn.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butPageDn.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butPageDn.addListener(this);
    addChildComponent(butPageDn);

    butPed_Default.setButtonText("Defaults");
    butPed_Default.setClickingTogglesState(false);
    butPed_Default.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butPed_Default.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butPed_Default.addListener(this);
    addChildComponent(butPed_Default);


    butMod_Default.setButtonText("Defaults");
    butMod_Default.setClickingTogglesState(false);
    butMod_Default.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butMod_Default.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butMod_Default.addListener(this);
    addChildComponent(butMod_Default);

    butDel_Default.setButtonText("Defaults");
    butDel_Default.setClickingTogglesState(false);
    butDel_Default.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butDel_Default.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butDel_Default.addListener(this);
    addChildComponent(butDel_Default);


    butRev_Default.setButtonText("Defaults");
    butRev_Default.setClickingTogglesState(false);
    butRev_Default.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butRev_Default.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butRev_Default.addListener(this);
    addChildComponent(butRev_Default);

    butMoMo1_Load.setButtonText("Load Waveform");
    butMoMo1_Load.setClickingTogglesState(false);
    butMoMo1_Load.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butMoMo1_Load.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butMoMo1_Load.addListener(this);
    addChildComponent(butMoMo1_Load);

    butMoMo2_Load.setButtonText("Load Waveform");
    butMoMo2_Load.setClickingTogglesState(false);
    butMoMo2_Load.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butMoMo2_Load.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butMoMo2_Load.addListener(this);
    addChildComponent(butMoMo2_Load);

    butSammy1_Load.setButtonText("Load Sample");
    butSammy1_Load.setClickingTogglesState(false);
    butSammy1_Load.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butSammy1_Load.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butSammy1_Load.addListener(this);
    addChildComponent(butSammy1_Load);

    butSammy2_Load.setButtonText("Load Sample");
    butSammy2_Load.setClickingTogglesState(false);
    butSammy2_Load.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butSammy2_Load.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butSammy2_Load.addListener(this);
    addChildComponent(butSammy2_Load);

    butHarpy1_Load.setButtonText("Load Sample");
    butHarpy1_Load.setClickingTogglesState(false);
    butHarpy1_Load.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butHarpy1_Load.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butHarpy1_Load.addListener(this);
    addChildComponent(butHarpy1_Load);

    butHarpy2_Load.setButtonText("Load Sample");
    butHarpy2_Load.setClickingTogglesState(false);
    butHarpy2_Load.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butHarpy2_Load.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butHarpy2_Load.addListener(this);
    addChildComponent(butHarpy2_Load);

    butSave_IRPulse.setButtonText("Save IR");
    butSave_IRPulse.setClickingTogglesState(false);
    butSave_IRPulse.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butSave_IRPulse.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butSave_IRPulse.addListener(this);
    addChildComponent(butSave_IRPulse);

    butCopy.setButtonText("Copy");
    butCopy.setClickingTogglesState(false);
    butCopy.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butCopy.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butCopy.addListener(this);
    addChildComponent(butCopy);

    butPaste.setButtonText("Paste");
    butPaste.setClickingTogglesState(false);
    butPaste.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butPaste.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butPaste.addListener(this);    
    addChildComponent(butPaste);

    //R5.00 Mute Mixer 2 path MUTE.
    butMix2MuteP1.setButtonText("Mute");
    butMix2MuteP1.setClickingTogglesState(true);
    butMix2MuteP1.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butMix2MuteP1.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butMix2MuteP1.addListener(this);
    addChildComponent(butMix2MuteP1);

    //R5.00 Mute Mixer 2 path MUTE.
    butMix2MuteP2.setButtonText("Mute");
    butMix2MuteP2.setClickingTogglesState(true);
    butMix2MuteP2.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butMix2MuteP2.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butMix2MuteP2.addListener(this);
    addChildComponent(butMix2MuteP2);

    //R5.00 Mute Mixer 2 path FULL volume.
    butMix2FullP1.setButtonText("Full");
    butMix2FullP1.setClickingTogglesState(false);
    butMix2FullP1.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butMix2FullP1.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butMix2FullP1.addListener(this);
    addChildComponent(butMix2FullP1);

    //R5.00 Mute Mixer 2 path FULL volume.
    butMix2FullP2.setButtonText("Full");
    butMix2FullP2.setClickingTogglesState(false);
    butMix2FullP2.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butMix2FullP2.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butMix2FullP2.addListener(this);    
    addChildComponent(butMix2FullP2);

    butIRCalcL.setButtonText("Align L");
    butIRCalcL.setClickingTogglesState(false);
    butIRCalcL.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butIRCalcL.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butIRCalcL.addListener(this);    
    addChildComponent(butIRCalcL);

    butIRCalcR.setButtonText("Align R");
    butIRCalcR.setClickingTogglesState(false);
    butIRCalcR.setColour(juce::TextButton::textColourOffId, juce::Colour(colorButtonText));
    butIRCalcR.setColour(juce::TextButton::buttonColourId, juce::Colour(colorButton));
    butIRCalcR.addListener(this);    
    addChildComponent(butIRCalcR);

    labdBInL.setText("---", juce::dontSendNotification);
    labdBInL.setJustificationType(juce::Justification::right);
    labdBInL.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    labdBInL.setColour(juce::Label::textColourId, juce::Colour(0xFFE0E0E0));
    labdBInL.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addChildComponent(labdBInL);

    labdBInR.setText("---", juce::dontSendNotification);
    labdBInR.setJustificationType(juce::Justification::right);
    labdBInR.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    labdBInR.setColour(juce::Label::textColourId, juce::Colour(0xFFE0E0E0));
    labdBInR.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addChildComponent(labdBInR);

    labdBInLGate.setText("", juce::dontSendNotification);
    labdBInLGate.setJustificationType(juce::Justification::right);
    labdBInLGate.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    labdBInLGate.setColour(juce::Label::textColourId, juce::Colour(0xFFE0E0E0));
    labdBInLGate.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addChildComponent(labdBInLGate);

    labdBInRGate.setText("", juce::dontSendNotification);
    labdBInRGate.setJustificationType(juce::Justification::right);
    labdBInRGate.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    labdBInRGate.setColour(juce::Label::textColourId, juce::Colour(0xFFE0E0E0));
    labdBInRGate.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addChildComponent(labdBInRGate);

    labdBOutL.setText("---", juce::dontSendNotification);
    labdBOutL.setJustificationType(juce::Justification::right);
    labdBOutL.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    labdBOutL.setColour(juce::Label::textColourId, juce::Colour(0xFFE0E0E0));
    labdBOutL.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addChildComponent(labdBOutL);

    labdBOutR.setText("---", juce::dontSendNotification);
    labdBOutR.setJustificationType(juce::Justification::right);
    labdBOutR.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    labdBOutR.setColour(juce::Label::textColourId, juce::Colour(0xFFE0E0E0));
    labdBOutR.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addChildComponent(labdBOutR);



    labHelp.setText("---", juce::dontSendNotification);
    //labHelp.setEditable(true, false, false);
    labHelp.setJustificationType(juce::Justification::left);
    labHelp.setColour(juce::Label::backgroundColourId, juce::Colour(0x00000000));
    labHelp.setColour(juce::Label::textColourId, juce::Colour(0xFFE0E0E0));
    labHelp.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addAndMakeVisible(labHelp);
    
    labError.setText("", juce::dontSendNotification);
    labError.setJustificationType(juce::Justification::left);
    labError.setColour(juce::Label::backgroundColourId, juce::Colour(0xFFC00000));
    labError.setColour(juce::Label::textColourId, juce::Colour(0xFFFFFFFF));
    labError.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addChildComponent(labError);
    
    labValue.setText("---", juce::dontSendNotification);
    labValue.setJustificationType(juce::Justification::right);
    labValue.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    labValue.setColour(juce::Label::textColourId, juce::Colour(0xFFC0C0C0));
    labValue.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addChildComponent(labValue);
    
    labSuffix.setText("--", juce::dontSendNotification);
    labSuffix.setJustificationType(juce::Justification::left);
    labSuffix.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    labSuffix.setColour(juce::Label::textColourId, juce::Colour(0xFFFF8000));
    labSuffix.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addChildComponent(labSuffix);

    labPedInd.setText("", juce::dontSendNotification);
    labPedInd.setJustificationType(juce::Justification::left);
    labPedInd.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    labPedInd.setColour(juce::Label::textColourId, juce::Colour(0xFFFF8000));
    labPedInd.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addChildComponent(labPedInd);

    labModInd.setText("", juce::dontSendNotification);
    labModInd.setJustificationType(juce::Justification::left);
    labModInd.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    labModInd.setColour(juce::Label::textColourId, juce::Colour(0xFFFF8000));
    labModInd.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addChildComponent(labModInd);


    //R5.00 Version needs changed when Tuner turns off also.
    labTuner.setText(Program_Version, juce::dontSendNotification);
    labTuner.setJustificationType(juce::Justification::left);
    labTuner.setColour(juce::Label::backgroundColourId, juce::Colour(0x00000000));
    labTuner.setColour(juce::Label::textColourId, juce::Colour(0xFFC0C0C0));
    labTuner.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addAndMakeVisible(labTuner);

    //R5.00 Added.
    labSampleRate.setText("--", juce::dontSendNotification);
    labSampleRate.setJustificationType(juce::Justification::centred);
    labSampleRate.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    labSampleRate.setColour(juce::Label::textColourId, juce::Colour(0xFFFF8000));
    labSampleRate.setColour(juce::Label::outlineColourId, juce::Colour(0x00808080));
    addAndMakeVisible(labSampleRate);

    //R1.00 VU Meters.
    labVU_Out1.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_Out1);
    labVU_Out2.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_Out2);
    labVU_Out3.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_Out3);
    labVU_Out4.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_Out4);
    labVU_Out5.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_Out5);
    labVU_Out6.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_Out6);

    labVU_In1.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_In1);
    labVU_In2.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_In2);
    labVU_In3.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_In3);
    labVU_In4.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_In4);
    labVU_In5.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_In5);
    labVU_In6.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    addAndMakeVisible(labVU_In6);
   
    //R3.10 REVERB mode. 
    cbRevMode.setHasFocusOutline(true);
    cbRevMode.setColour(juce::ComboBox::focusedOutlineColourId, juce::Colour(0xFF00FF00));
    cbRevMode.setColour(juce::ComboBox::textColourId, juce::Colour(0xFFFFFFFF));
    cbRevMode.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF000000));
    cbRevMode.setColour(juce::ComboBox::arrowColourId, juce::Colour(192, 192, 192));
    cbRevMode.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xFFFF8000));
    addAndMakeVisible(cbRevMode);
    cbRevMode.addItem("O - Basic", 1);
    cbRevMode.addItem("1 - Slap Smear", 2);
    cbRevMode.addItem("2 - Haunted", 3);
    cbRevMode.addItem("3 - Stereo", 4);
    cbRevMode.addItem("4 - Springy", 5);
    cbRevMode.addItem("5 - FlangeVerb", 6);
    cbRevMode.addItem("6 - Medium Room", 7);
    cbRevMode.addItem("7 - Small Room", 8);
    cbRevMode.addItem("8 - Box", 9);
    cbRevMode.addItem("9 - Nature", 10);
    cbRevMode.addItem("10 - Fields", 11);
    cbRevMode.addItem("11 - Garage", 12);
    cbRevMode.addItem("12 - TremVerb", 13);
    cbRevMode.addItem("13 - FlangeVerb 2", 14);
    cbRevMode.addItem("14 - Stereo 2", 15);
    cbRevMode.addItem("15 - Garage 2", 16);
    cbRevMode.addItem("16 - Inverted", 17);
    cbRevMode.addItem("17 - Hangar", 18);
    cbRevMode.addItem("18 - Inverted 2", 19);
    cbRevMode.addItem("19 - Regent", 20);
    cbRevMode.onChange = [this] { cbRevModeChanged(); };
    cbRevMode.setVisible(false);

    //R2.00 MODULATION Editing controls. 
    cbMod1.setHasFocusOutline(true);
    cbMod1.setColour(juce::ComboBox::focusedOutlineColourId, juce::Colour(0xFF00FF00));
    cbMod1.setColour(juce::ComboBox::textColourId, juce::Colour(0xFFFFFFFF));
    cbMod1.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF000000));
    cbMod1.setColour(juce::ComboBox::arrowColourId, juce::Colour(192, 192, 192));
    cbMod1.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xFFFF8000));
    addAndMakeVisible(cbMod1);
    cbMod1.addSectionHeading("Effects");
    cbMod1.addItem("Off", 1);
    cbMod1.addItem("Chorus", 2);
    cbMod1.addItem("Tremolo", 3);
    cbMod1.addItem("Mod Filter A", 4);
    cbMod1.addItem("Phaser", 5);
    cbMod1.addItem("AutoWah", 6);
    cbMod1.addItem("OctaWaver", 7);
    cbMod1.addItem("Organa", 8);
    cbMod1.addItem("Flange", 9);
    cbMod1.addItem("Fiffy", 10);
    cbMod1.addItem("UniChorus", 11);
    cbMod1.addItem("Wide Load", 12);
    cbMod1.addItem("MoPho Synth", 13);
    cbMod1.addItem("MoMo Synth", 14);
    cbMod1.addItem("Sammy Synth", 15);
    cbMod1.addItem("Harpy Synth", 16);
    //cbMod1.addItem("Up/Dn Chorus", 17);
    cbMod1.addItem("RotoBox", 17);
    cbMod1.addItem("Mini Echo", 18);
    cbMod1.addItem("Mini Verb", 19);
    cbMod1.addItem("Ambience A", 20);
    cbMod1.addItem("Ambience B", 21);
    cbMod1.addItem("Mod Filter B", 22);
    cbMod1.addItem("Mod Filter C", 23);
    cbMod1.addItem("Video Game", 24);
    cbMod1.addItem("Double Chorus", 25);
    cbMod1.onChange = [this] { cbMod1Changed(); };    
    cbMod1.setVisible(false);

    cbMod2.setHasFocusOutline(true);
    cbMod2.setColour(juce::ComboBox::focusedOutlineColourId, juce::Colour(0xFF00FF00));
    cbMod2.setColour(juce::ComboBox::textColourId, juce::Colour(0xFFFFFFFF));
    cbMod2.setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF000000));
    cbMod2.setColour(juce::ComboBox::arrowColourId, juce::Colour(192, 192, 192));
    cbMod2.setColour(juce::ComboBox::outlineColourId, juce::Colour(0xFFFF8000));
    addAndMakeVisible(cbMod2);
    cbMod2.addSectionHeading("Effects");
    cbMod2.addItem("Off", 1);
    cbMod2.addItem("Chorus", 2);
    cbMod2.addItem("Tremolo", 3);
    cbMod2.addItem("Mod Filter A", 4);
    cbMod2.addItem("Phaser", 5);
    cbMod2.addItem("AutoWah", 6);
    cbMod2.addItem("OctaWaver", 7);
    cbMod2.addItem("Organa", 8);
    cbMod2.addItem("Flange", 9);
    cbMod2.addItem("Fiffy", 10);
    cbMod2.addItem("UniChorus", 11);
    cbMod2.addItem("Wide Load", 12);
    cbMod2.addItem("MoPho Synth", 13);
    cbMod2.addItem("MoMo Synth", 14);
    cbMod2.addItem("Sammy Synth", 15);
    cbMod2.addItem("Harpy Synth", 16);
    //cbMod2.addItem("Up/Dn Chorus", 17);
    cbMod2.addItem("RotoBox", 17);
    cbMod2.addItem("Mini Echo", 18);
    cbMod2.addItem("Mini Verb", 19);
    cbMod2.addItem("Ambience A", 20);
    cbMod2.addItem("Ambience B", 21);
    cbMod2.addItem("Mod Filter B", 22);
    cbMod2.addItem("Mod Filter C", 23);
    cbMod2.addItem("Video Game", 24);
    cbMod2.addItem("Double Chorus", 25);
    cbMod2.onChange = [this] { cbMod2Changed(); };
    cbMod2.setVisible(false);

    //R3.10 PEDAL combo boxes need to exist after all other Objects because they setup the other objects
    //R3.10 when the parameters are attached below.
    for (int t = 1; t < e_PedalCnt; t++)
    {
        cbPedal[t].setHasFocusOutline(true);
        cbPedal[t].setColour(juce::ComboBox::focusedOutlineColourId, juce::Colour(0xFF00FF00));
        cbPedal[t].setColour(juce::ComboBox::textColourId, juce::Colour(0xFFFFFFFF));
        cbPedal[t].setColour(juce::ComboBox::backgroundColourId, juce::Colour(0xFF000000));
        cbPedal[t].setColour(juce::ComboBox::arrowColourId, juce::Colour(192, 192, 192));
        cbPedal[t].setColour(juce::ComboBox::outlineColourId, juce::Colour(0xFFFF8000));
        cbPedal[t].addItem("Off", 1);
        cbPedal[t].addSectionHeading("OverDrive");
        cbPedal[t].addItem("Mako OD", 2);
        cbPedal[t].addItem("Simple OD", 17);
        cbPedal[t].addItem("Treble Boost", 29);
        cbPedal[t].addItem("Overdrive EQ 1", 11);
        cbPedal[t].addItem("Overdrive EQ 2", 33);
        cbPedal[t].addItem("Chimera", 5);
        cbPedal[t].addItem("Chimera+", 21);        
        cbPedal[t].addSectionHeading("EQs");
        cbPedal[t].addItem("5 Band EQ", 26);
        cbPedal[t].addItem("6 Band EQ", 25);
        cbPedal[t].addItem("Stereo EQ", 27);
        cbPedal[t].addItem("Para EQ", 28);
        cbPedal[t].addItem("Shelf EQ", 35);
        cbPedal[t].addSectionHeading("Simulators");
        cbPedal[t].addItem("Amp Sim", 24);
        cbPedal[t].addItem("MD2 OG Amp", 14);        
        cbPedal[t].addItem("Speaker Sim", 23);
        cbPedal[t].addItem("Amp Enhancer", 16);
        cbPedal[t].addItem("Stereo Enhancer", 37);
        cbPedal[t].addItem("Lame Duck", 34);
        cbPedal[t].addItem("Tilted Amp", 36);
        cbPedal[t].addSectionHeading("Distortion");
        cbPedal[t].addItem("Distorty", 3);
        cbPedal[t].addItem("Dist EQ 1", 10);
        cbPedal[t].addItem("Dist EQ 3", 15);
        cbPedal[t].addItem("Howler", 13);
        cbPedal[t].addItem("70s Crunch", 18);
        cbPedal[t].addItem("Thrasher", 20);
        cbPedal[t].addItem("The Zone", 7);
        cbPedal[t].addItem("Fangorn", 22);        
        cbPedal[t].addSectionHeading("Fuzz");
        cbPedal[t].addItem("SynthDrive", 8);
        cbPedal[t].addItem("Bronzer", 31);
        cbPedal[t].addItem("Bass Bronzer", 19);
        cbPedal[t].addItem("Space Fuzz", 4);
        cbPedal[t].addItem("Basic Fuzz", 9);
        cbPedal[t].addSectionHeading("Misc");
        cbPedal[t].addItem("Mako Comp", 6);        
        cbPedal[t].addItem("Bright Comp", 12);
        cbPedal[t].addItem("Gates of Hell", 30);
        cbPedal[t].addItem("Swell Attack", 32);
        addAndMakeVisible(cbPedal[t]);        
        cbPedal[t].setVisible(false);
    }
    cbPedal[1].onChange = [this] { cbPedalChanged1(); };
    cbPedal[2].onChange = [this] { cbPedalChanged2(); };
    cbPedal[3].onChange = [this] { cbPedalChanged3(); };
    cbPedal[4].onChange = [this] { cbPedalChanged4(); };
    cbPedal[5].onChange = [this] { cbPedalChanged5(); };
    cbPedal[6].onChange = [this] { cbPedalChanged6(); };
    cbPedal[7].onChange = [this] { cbPedalChanged7(); };
    cbPedal[8].onChange = [this] { cbPedalChanged8(); };
    //cbPedal[1].focus = [this] { cbPedalChanged1(); };


    //R3.10 Add our SLIDER parameters.
    ParAtt[e_InEnabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "in_enabled", sldKnob[e_InEnabled]);
    ParAtt[e_InGate] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "in_ngate", sldKnob[e_InGate]);
    ParAtt[e_InGateF] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "in_fgate", sldKnob[e_InGateF]);
    ParAtt[e_InGain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "in_gain", sldKnob[e_InGain]);
    
    ParAtt[e_OutHP] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "out_locut", sldKnob[e_OutHP]);
    ParAtt[e_OutLP] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "out_hicut", sldKnob[e_OutLP]);

    ParAtt[e_AmpMode] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_mode", sldKnob[e_AmpMode]);
    ParAtt[e_AmpEnabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_enabled", sldKnob[e_AmpEnabled]);
    ParAmpChan = std::make_unique <juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters, "amp_chan", cbAmpList);
    ParAtt[e_AmpQual] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_qual", sldKnob[e_AmpQual]);
    ParAtt[e_AmpSlope] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_slope", sldKnob[e_AmpSlope]);
    ParAtt[e_AmpThump] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_thump", sldKnob[e_AmpThump]);
    ParAtt[e_AmpAir] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_air", sldKnob[e_AmpAir]);
    ParAtt[e_AmpAirF] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_airf", sldKnob[e_AmpAirF]);
    ParAtt[e_AmpPower] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_power", sldKnob[e_AmpPower]);
    ParAtt[e_AmpSag] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_sag", sldKnob[e_AmpSag]);
    ParAtt[e_AmpClean] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_clean", sldKnob[e_AmpClean]);
    ParAtt[e_AmpVol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_vol", sldKnob[e_AmpVol]);

    ParAtt[e_AmpGain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_gain", sldKnob[e_AmpGain]);
    ParAtt[e_AmpBoom] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_boom", sldKnob[e_AmpBoom]);
    ParAtt[e_AmpCrisp] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_crisp", sldKnob[e_AmpCrisp]);
    ParAtt[e_AmpEQMode] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_eqmode", sldKnob[e_AmpEQMode]);
    ParAtt[e_AmpEQ1] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_eq1", sldKnob[e_AmpEQ1]);
    ParAtt[e_AmpEQ2] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_eq2", sldKnob[e_AmpEQ2]);
    ParAtt[e_AmpEQ3] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_eq3", sldKnob[e_AmpEQ3]);
    ParAtt[e_AmpEQ4] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_eq4", sldKnob[e_AmpEQ4]);
    ParAtt[e_AmpEQ5] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_eq5", sldKnob[e_AmpEQ5]);
    ParAtt[e_AmpEQ6] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_eq6", sldKnob[e_AmpEQ6]);
    ParAtt[e_AmpLP] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "amp_lp", sldKnob[e_AmpLP]);

    ParAtt[e_IREnabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ir_enabled", sldKnob[e_IREnabled]);
    ParAtt[e_IRQual] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ir_qual", sldKnob[e_IRQual]);
    ParIRL = std::make_unique <juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters, "irl", cbIRLList);
    ParIRR = std::make_unique <juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters, "irr", cbIRRList);
    ParAtt[e_IRLVoice] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "irl_voice", sldKnob[e_IRLVoice]);
    ParAtt[e_IRRVoice] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "irr_voice", sldKnob[e_IRRVoice]);
    ParAtt[e_IRLSize] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "irl_size", sldKnob[e_IRLSize]);
    ParAtt[e_IRRSize] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "irr_size", sldKnob[e_IRRSize]);
    ParAtt[e_IRLVol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "irl_vol", sldKnob[e_IRLVol]);
    ParAtt[e_IRRVol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "irr_vol", sldKnob[e_IRRVol]);

    ParAtt[e_Mod1Loc] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod1_loc", sldKnob[e_Mod1Loc]);
    ParAtt[e_Mod1Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod1_enabled", sldKnob[e_Mod1Enabled]);
    ParAtt[e_Mod1Rate] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod1_rate", sldKnob[e_Mod1Rate]);
    ParAtt[e_Mod1Mix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod1_mix", sldKnob[e_Mod1Mix]);
    ParAtt[e_Mod1Depth] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod1_depth", sldKnob[e_Mod1Depth]);
    ParAtt[e_Mod1LP] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod1_lp", sldKnob[e_Mod1LP]);
    ParAtt[e_Mod1Bal] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod1_bal", sldKnob[e_Mod1Bal]);
    ParAtt[e_Mod1Vol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod1_vol", sldKnob[e_Mod1Vol]);
    ParMod1Type = std::make_unique <juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters, "mod1_type", cbMod1);

    ParAtt[e_Mod2Loc] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod2_loc", sldKnob[e_Mod2Loc]);
    ParAtt[e_Mod2Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod2_enabled", sldKnob[e_Mod2Enabled]);
    ParAtt[e_Mod2Rate] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod2_rate", sldKnob[e_Mod2Rate]);
    ParAtt[e_Mod2Mix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod2_mix", sldKnob[e_Mod2Mix]);
    ParAtt[e_Mod2Depth] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod2_depth", sldKnob[e_Mod2Depth]);
    ParAtt[e_Mod2LP] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod2_lp", sldKnob[e_Mod2LP]);
    ParAtt[e_Mod2Bal] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod2_bal", sldKnob[e_Mod2Bal]);
    ParAtt[e_Mod2Vol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mod2_vol", sldKnob[e_Mod2Vol]);
    ParMod2Type = std::make_unique <juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters, "mod2_type", cbMod2);

    ParAtt[e_DelEnabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "delay_enabled", sldKnob[e_DelEnabled]);
    ParAtt[e_DelTime] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "delay_time", sldKnob[e_DelTime]);
    ParAtt[e_DelMix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "delay_mix", sldKnob[e_DelMix]);
    ParAtt[e_DelOffset] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "delay_offset", sldKnob[e_DelOffset]);
    ParAtt[e_DelRepeat] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "delay_repeat", sldKnob[e_DelRepeat]);
    ParAtt[e_DelBal] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "delay_bal", sldKnob[e_DelBal]);
    ParAtt[e_DelTone] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "delay_tone", sldKnob[e_DelTone]);
    ParAtt[e_DelDuck] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "delay_duck", sldKnob[e_DelDuck]);

    ParAtt[e_RevEnabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverb_enabled", sldKnob[e_RevEnabled]);
    ParAtt[e_RevMix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverb_mix", sldKnob[e_RevMix]);
    ParAtt[e_RevTime] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverb_time", sldKnob[e_RevTime]);
    ParAtt[e_RevBal] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverb_bal", sldKnob[e_RevBal]);
    ParAtt[e_RevChor] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverb_chor", sldKnob[e_RevChor]);
    ParAtt[e_RevSize] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverb_size", sldKnob[e_RevSize]);
    ParAtt[e_RevLP] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverb_lp", sldKnob[e_RevLP]);
    ParAtt[e_RevHP] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverb_hp", sldKnob[e_RevHP]);
    ParAtt[e_RevPreD] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverb_pred", sldKnob[e_RevPreD]);
    ParAtt[e_RevDuck] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "reverb_duck", sldKnob[e_RevDuck]);
    ParRevMode = std::make_unique <juce::AudioProcessorValueTreeState::ComboBoxAttachment>(p.parameters, "reverb_mode", cbRevMode);

    ParAtt[e_Mix2P1Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mix2_p1on", sldKnob[e_Mix2P1Enabled]);
    ParAtt[e_Mix2P2Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mix2_p2on", sldKnob[e_Mix2P2Enabled]);
    ParAtt[e_Mix2P1L] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mix2_p1l", sldKnob[e_Mix2P1L]);
    ParAtt[e_Mix2P1R] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mix2_p1r", sldKnob[e_Mix2P1R]);
    ParAtt[e_Mix2P2L] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mix2_p2l", sldKnob[e_Mix2P2L]);
    ParAtt[e_Mix2P2R] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "mix2_p2r", sldKnob[e_Mix2P2R]);

    ParAtt[e_P1Mode] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_mode", sldKnob[e_P1Mode]);
    ParAtt[e_P2Mode] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_mode", sldKnob[e_P2Mode]);
    ParAtt[e_P3Mode] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_mode", sldKnob[e_P3Mode]);
    ParAtt[e_P4Mode] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_mode", sldKnob[e_P4Mode]);
    ParAtt[e_P5Mode] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_mode", sldKnob[e_P5Mode]);
    ParAtt[e_P6Mode] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_mode", sldKnob[e_P6Mode]);
    ParAtt[e_P7Mode] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_mode", sldKnob[e_P7Mode]);
    ParAtt[e_P8Mode] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_mode", sldKnob[e_P8Mode]);

    //R3.10 PEDALS
    ParAtt[e_P1Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_enabled", sldKnob[e_P1Enabled]);
    ParAtt[e_P1Mix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_mix", sldKnob[e_P1Mix]);
    ParAtt[e_P1Vol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_vol", sldKnob[e_P1Vol]);
    ParAtt[e_P1Drive1] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v4", sldKnob[e_P1Drive1]);
    ParAtt[e_P1Drive2] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v5", sldKnob[e_P1Drive2]);
    ParAtt[e_P1Drive3] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v6", sldKnob[e_P1Drive3]);
    ParAtt[e_P1Drive4] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v7", sldKnob[e_P1Drive4]);
    ParAtt[e_P1F1Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v8", sldKnob[e_P1F1Gain]);
    ParAtt[e_P1F1Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v9", sldKnob[e_P1F1Freq]);
    ParAtt[e_P1F1Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v10", sldKnob[e_P1F1Q]);
    ParAtt[e_P1F2Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v11", sldKnob[e_P1F2Gain]);
    ParAtt[e_P1F2Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v12", sldKnob[e_P1F2Freq]);
    ParAtt[e_P1F2Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v13", sldKnob[e_P1F2Q]);
    ParAtt[e_P1F3Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v14", sldKnob[e_P1F3Gain]);
    ParAtt[e_P1F3Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v15", sldKnob[e_P1F3Freq]);
    ParAtt[e_P1F3Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v16", sldKnob[e_P1F3Q]);
    ParAtt[e_P1F4Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v17", sldKnob[e_P1F4Gain]);
    ParAtt[e_P1F4Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v18", sldKnob[e_P1F4Freq]);
    ParAtt[e_P1F4Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped1_v19", sldKnob[e_P1F4Q]);

    ParAtt[e_P2Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_enabled", sldKnob[e_P2Enabled]);
    ParAtt[e_P2Mix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_mix", sldKnob[e_P2Mix]);
    ParAtt[e_P2Vol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_vol", sldKnob[e_P2Vol]);
    ParAtt[e_P2Drive1] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v4", sldKnob[e_P2Drive1]);
    ParAtt[e_P2Drive2] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v5", sldKnob[e_P2Drive2]);
    ParAtt[e_P2Drive3] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v6", sldKnob[e_P2Drive3]);
    ParAtt[e_P2Drive4] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v7", sldKnob[e_P2Drive4]);
    ParAtt[e_P2F1Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v8", sldKnob[e_P2F1Gain]);
    ParAtt[e_P2F1Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v9", sldKnob[e_P2F1Freq]);
    ParAtt[e_P2F1Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v10", sldKnob[e_P2F1Q]);
    ParAtt[e_P2F2Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v11", sldKnob[e_P2F2Gain]);
    ParAtt[e_P2F2Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v12", sldKnob[e_P2F2Freq]);
    ParAtt[e_P2F2Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v13", sldKnob[e_P2F2Q]);
    ParAtt[e_P2F3Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v14", sldKnob[e_P2F3Gain]);
    ParAtt[e_P2F3Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v15", sldKnob[e_P2F3Freq]);
    ParAtt[e_P2F3Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v16", sldKnob[e_P2F3Q]);
    ParAtt[e_P2F4Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v17", sldKnob[e_P2F4Gain]);
    ParAtt[e_P2F4Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v18", sldKnob[e_P2F4Freq]);
    ParAtt[e_P2F4Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped2_v19", sldKnob[e_P2F4Q]);

    ParAtt[e_P3Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_enabled", sldKnob[e_P3Enabled]);
    ParAtt[e_P3Mix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_mix", sldKnob[e_P3Mix]);
    ParAtt[e_P3Vol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_vol", sldKnob[e_P3Vol]);
    ParAtt[e_P3Drive1] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v4", sldKnob[e_P3Drive1]);
    ParAtt[e_P3Drive2] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v5", sldKnob[e_P3Drive2]);
    ParAtt[e_P3Drive3] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v6", sldKnob[e_P3Drive3]);
    ParAtt[e_P3Drive4] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v7", sldKnob[e_P3Drive4]);
    ParAtt[e_P3F1Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v8", sldKnob[e_P3F1Gain]);
    ParAtt[e_P3F1Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v9", sldKnob[e_P3F1Freq]);
    ParAtt[e_P3F1Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v10", sldKnob[e_P3F1Q]);
    ParAtt[e_P3F2Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v11", sldKnob[e_P3F2Gain]);
    ParAtt[e_P3F2Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v12", sldKnob[e_P3F2Freq]);
    ParAtt[e_P3F2Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v13", sldKnob[e_P3F2Q]);
    ParAtt[e_P3F3Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v14", sldKnob[e_P3F3Gain]);
    ParAtt[e_P3F3Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v15", sldKnob[e_P3F3Freq]);
    ParAtt[e_P3F3Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v16", sldKnob[e_P3F3Q]);
    ParAtt[e_P3F4Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v17", sldKnob[e_P3F4Gain]);
    ParAtt[e_P3F4Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v18", sldKnob[e_P3F4Freq]);
    ParAtt[e_P3F4Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped3_v19", sldKnob[e_P3F4Q]);

    ParAtt[e_P4Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_enabled", sldKnob[e_P4Enabled]);
    ParAtt[e_P4Mix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_mix", sldKnob[e_P4Mix]);
    ParAtt[e_P4Vol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_vol", sldKnob[e_P4Vol]);
    ParAtt[e_P4Drive1] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v4", sldKnob[e_P4Drive1]);
    ParAtt[e_P4Drive2] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v5", sldKnob[e_P4Drive2]);
    ParAtt[e_P4Drive3] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v6", sldKnob[e_P4Drive3]);
    ParAtt[e_P4Drive4] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v7", sldKnob[e_P4Drive4]);
    ParAtt[e_P4F1Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v8", sldKnob[e_P4F1Gain]);
    ParAtt[e_P4F1Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v9", sldKnob[e_P4F1Freq]);
    ParAtt[e_P4F1Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v10", sldKnob[e_P4F1Q]);
    ParAtt[e_P4F2Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v11", sldKnob[e_P4F2Gain]);
    ParAtt[e_P4F2Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v12", sldKnob[e_P4F2Freq]);
    ParAtt[e_P4F2Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v13", sldKnob[e_P4F2Q]);
    ParAtt[e_P4F3Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v14", sldKnob[e_P4F3Gain]);
    ParAtt[e_P4F3Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v15", sldKnob[e_P4F3Freq]);
    ParAtt[e_P4F3Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v16", sldKnob[e_P4F3Q]);
    ParAtt[e_P4F4Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v17", sldKnob[e_P4F4Gain]);
    ParAtt[e_P4F4Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v18", sldKnob[e_P4F4Freq]);
    ParAtt[e_P4F4Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped4_v19", sldKnob[e_P4F4Q]);

    ParAtt[e_P5Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_enabled", sldKnob[e_P5Enabled]);
    ParAtt[e_P5Mix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_mix", sldKnob[e_P5Mix]);
    ParAtt[e_P5Vol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_vol", sldKnob[e_P5Vol]);
    ParAtt[e_P5Drive1] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v4", sldKnob[e_P5Drive1]);
    ParAtt[e_P5Drive2] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v5", sldKnob[e_P5Drive2]);
    ParAtt[e_P5Drive3] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v6", sldKnob[e_P5Drive3]);
    ParAtt[e_P5Drive4] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v7", sldKnob[e_P5Drive4]);
    ParAtt[e_P5F1Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v8", sldKnob[e_P5F1Gain]);
    ParAtt[e_P5F1Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v9", sldKnob[e_P5F1Freq]);
    ParAtt[e_P5F1Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v10", sldKnob[e_P5F1Q]);
    ParAtt[e_P5F2Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v11", sldKnob[e_P5F2Gain]);
    ParAtt[e_P5F2Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v12", sldKnob[e_P5F2Freq]);
    ParAtt[e_P5F2Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v13", sldKnob[e_P5F2Q]);
    ParAtt[e_P5F3Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v14", sldKnob[e_P5F3Gain]);
    ParAtt[e_P5F3Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v15", sldKnob[e_P5F3Freq]);
    ParAtt[e_P5F3Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v16", sldKnob[e_P5F3Q]);
    ParAtt[e_P5F4Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v17", sldKnob[e_P5F4Gain]);
    ParAtt[e_P5F4Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v18", sldKnob[e_P5F4Freq]);
    ParAtt[e_P5F4Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped5_v19", sldKnob[e_P5F4Q]);

    ParAtt[e_P6Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_enabled", sldKnob[e_P6Enabled]);
    ParAtt[e_P6Mix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_mix", sldKnob[e_P6Mix]);
    ParAtt[e_P6Vol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_vol", sldKnob[e_P6Vol]);
    ParAtt[e_P6Drive1] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v4", sldKnob[e_P6Drive1]);
    ParAtt[e_P6Drive2] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v5", sldKnob[e_P6Drive2]);
    ParAtt[e_P6Drive3] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v6", sldKnob[e_P6Drive3]);
    ParAtt[e_P6Drive4] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v7", sldKnob[e_P6Drive4]);
    ParAtt[e_P6F1Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v8", sldKnob[e_P6F1Gain]);
    ParAtt[e_P6F1Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v9", sldKnob[e_P6F1Freq]);
    ParAtt[e_P6F1Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v10", sldKnob[e_P6F1Q]);
    ParAtt[e_P6F2Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v11", sldKnob[e_P6F2Gain]);
    ParAtt[e_P6F2Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v12", sldKnob[e_P6F2Freq]);
    ParAtt[e_P6F2Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v13", sldKnob[e_P6F2Q]);
    ParAtt[e_P6F3Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v14", sldKnob[e_P6F3Gain]);
    ParAtt[e_P6F3Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v15", sldKnob[e_P6F3Freq]);
    ParAtt[e_P6F3Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v16", sldKnob[e_P6F3Q]);
    ParAtt[e_P6F4Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v17", sldKnob[e_P6F4Gain]);
    ParAtt[e_P6F4Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v18", sldKnob[e_P6F4Freq]);
    ParAtt[e_P6F4Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped6_v19", sldKnob[e_P6F4Q]);

    ParAtt[e_P7Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_enabled", sldKnob[e_P7Enabled]);
    ParAtt[e_P7Mix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_mix", sldKnob[e_P7Mix]);
    ParAtt[e_P7Vol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_vol", sldKnob[e_P7Vol]);
    ParAtt[e_P7Drive1] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v4", sldKnob[e_P7Drive1]);
    ParAtt[e_P7Drive2] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v5", sldKnob[e_P7Drive2]);
    ParAtt[e_P7Drive3] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v6", sldKnob[e_P7Drive3]);
    ParAtt[e_P7Drive4] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v7", sldKnob[e_P7Drive4]);
    ParAtt[e_P7F1Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v8", sldKnob[e_P7F1Gain]);
    ParAtt[e_P7F1Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v9", sldKnob[e_P7F1Freq]);
    ParAtt[e_P7F1Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v10", sldKnob[e_P7F1Q]);
    ParAtt[e_P7F2Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v11", sldKnob[e_P7F2Gain]);
    ParAtt[e_P7F2Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v12", sldKnob[e_P7F2Freq]);
    ParAtt[e_P7F2Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v13", sldKnob[e_P7F2Q]);
    ParAtt[e_P7F3Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v14", sldKnob[e_P7F3Gain]);
    ParAtt[e_P7F3Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v15", sldKnob[e_P7F3Freq]);
    ParAtt[e_P7F3Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v16", sldKnob[e_P7F3Q]);
    ParAtt[e_P7F4Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v17", sldKnob[e_P7F4Gain]);
    ParAtt[e_P7F4Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v18", sldKnob[e_P7F4Freq]);
    ParAtt[e_P7F4Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped7_v19", sldKnob[e_P7F4Q]);

    ParAtt[e_P8Enabled] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_enabled", sldKnob[e_P8Enabled]);
    ParAtt[e_P8Mix] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_mix", sldKnob[e_P8Mix]);
    ParAtt[e_P8Vol] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_vol", sldKnob[e_P8Vol]);
    ParAtt[e_P8Drive1] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v4", sldKnob[e_P8Drive1]);
    ParAtt[e_P8Drive2] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v5", sldKnob[e_P8Drive2]);
    ParAtt[e_P8Drive3] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v6", sldKnob[e_P8Drive3]);
    ParAtt[e_P8Drive4] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v7", sldKnob[e_P8Drive4]);
    ParAtt[e_P8F1Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v8", sldKnob[e_P8F1Gain]);
    ParAtt[e_P8F1Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v9", sldKnob[e_P8F1Freq]);
    ParAtt[e_P8F1Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v10", sldKnob[e_P8F1Q]);
    ParAtt[e_P8F2Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v11", sldKnob[e_P8F2Gain]);
    ParAtt[e_P8F2Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v12", sldKnob[e_P8F2Freq]);
    ParAtt[e_P8F2Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v13", sldKnob[e_P8F2Q]);
    ParAtt[e_P8F3Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v14", sldKnob[e_P8F3Gain]);
    ParAtt[e_P8F3Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v15", sldKnob[e_P8F3Freq]);
    ParAtt[e_P8F3Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v16", sldKnob[e_P8F3Q]);
    ParAtt[e_P8F4Gain] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v17", sldKnob[e_P8F4Gain]);
    ParAtt[e_P8F4Freq] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v18", sldKnob[e_P8F4Freq]);
    ParAtt[e_P8F4Q] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "ped8_v19", sldKnob[e_P8F4Q]);

    ParAtt[e_Scene1] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "scene1", sldKnob[e_Scene1]);
    ParAtt[e_Scene2] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "scene2", sldKnob[e_Scene2]);
    ParAtt[e_Scene3] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "scene3", sldKnob[e_Scene3]);
    ParAtt[e_Scene4] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "scene4", sldKnob[e_Scene4]);
    ParAtt[e_Scene5] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "scene5", sldKnob[e_Scene5]);
    ParAtt[e_Scene6] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "scene6", sldKnob[e_Scene6]);
    ParAtt[e_Scene7] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "scene7", sldKnob[e_Scene7]);
    ParAtt[e_Scene8] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "scene8", sldKnob[e_Scene8]);
    ParAtt[e_Scene9] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "scene9", sldKnob[e_Scene9]);
    ParAtt[e_Scene10] = std::make_unique <juce::AudioProcessorValueTreeState::SliderAttachment>(p.parameters, "scene10", sldKnob[e_Scene10]);


    //R1.00 Update the Look and Feel (Global colors) so drop down menu is the correct color. 
    getLookAndFeel().setColour(juce::DocumentWindow::backgroundColourId, juce::Colour(32, 32, 32));
    getLookAndFeel().setColour(juce::DocumentWindow::textColourId, juce::Colour(255, 255, 255));    
    getLookAndFeel().setColour(juce::DialogWindow::backgroundColourId, juce::Colour(32, 32, 32));
    getLookAndFeel().setColour(juce::PopupMenu::backgroundColourId, juce::Colour(0, 0, 0));
    getLookAndFeel().setColour(juce::PopupMenu::highlightedBackgroundColourId, juce::Colour(0xFF003060));
    getLookAndFeel().setColour(juce::TextButton::buttonOnColourId, juce::Colour(200, 96, 0));
    getLookAndFeel().setColour(juce::TextButton::buttonColourId, juce::Colour(0, 0, 0));
    getLookAndFeel().setColour(juce::TextButton::textColourOffId, juce::Colour(255, 255, 255));
    getLookAndFeel().setColour(juce::ComboBox::backgroundColourId, juce::Colour(0, 0, 0));
    getLookAndFeel().setColour(juce::ComboBox::focusedOutlineColourId, juce::Colour(0, 255, 0));
    getLookAndFeel().setColour(juce::ListBox::backgroundColourId, juce::Colour(32, 32, 32));
    getLookAndFeel().setColour(juce::Label::backgroundColourId, juce::Colour(32, 32, 32));
   
    //R3.10 PEDAL CONTROLS are setup when the cbPedal parameters are attached. RESET them to invisible.
    //R3.10 Define generic position of pedal knobs. These will change in code. Y must be 0 for drawing code to function!!!
    for (int t = e_P1Mode; t <= e_P8F4Q; t++) sldKnob[t].setVisible(false);
    sldKnob[e_IRQual].setVisible(false);
    sldKnob[e_AmpMode].setVisible(false);
    sldKnob[e_AmpEnabled].setVisible(false);
    sldKnob[e_IREnabled].setVisible(false);
    sldKnob[e_Mod1Enabled].setVisible(false);
    sldKnob[e_Mod2Enabled].setVisible(false);
    sldKnob[e_DelEnabled].setVisible(false);
    sldKnob[e_RevEnabled].setVisible(false);
    sldKnob[e_Mix2P1Enabled].setVisible(false);
    sldKnob[e_Mix2P2Enabled].setVisible(false);
    sldKnob[e_InEnabled].setVisible(false);


    Mako_UpdateVals(false);  //R2.18 Calulate the GUI control Vals from makoProcessor variables. 
        
    ModExt_CalcSize();

    //R5.00 Copy the EZ mode string defs into the ones that get used.
    for (int t = 0; t < 6; t++) str_EQ[0][t] = str_EQ_mode0[t];
    for (int t = 0; t < 6; t++) str_EQ[1][t] = str_EQ_mode1[t];
    for (int t = 0; t < 6; t++) str_EQ[2][t] = str_EQ_mode2[t];
    for (int t = 0; t < 6; t++) str_EQ[3][t] = str_EQ_mode3[t];
    for (int t = 0; t < 6; t++) str_EQ[4][t] = str_EQ_mode4[t];
    for (int t = 0; t < 6; t++) str_EQ[5][t] = str_EQ_mode5[t];
    for (int t = 0; t < 6; t++) str_EQ[6][t] = str_EQ_mode6[t];
    for (int t = 0; t < 6; t++) str_EQ[7][t] = str_EQ_mode7[t];
    for (int t = 0; t < 6; t++) str_EQ[8][t] = str_EQ_mode8[t];
    for (int t = 0; t < 6; t++) str_EQ[9][t] = str_EQ_mode9[t];
    for (int t = 0; t < 6; t++) str_EQ[10][t] = str_EQ_mode10[t];
    for (int t = 0; t < 6; t++) str_EQ[11][t] = str_EQ_mode11[t];
    for (int t = 0; t < 6; t++) str_EQ[12][t] = str_EQ_mode12[t];
    for (int t = 0; t < 6; t++) str_EQ[13][t] = str_EQ_mode13[t];
    for (int t = 0; t < 6; t++) str_EQ[14][t] = str_EQ_mode14[t];
    for (int t = 0; t < 6; t++) str_EQ[15][t] = str_EQ_mode15[t];
    for (int t = 0; t < 6; t++) str_EQ[16][t] = str_EQ_mode16[t];
    for (int t = 0; t < 6; t++) str_EQ[17][t] = str_EQ_mode17[t];
    for (int t = 0; t < 6; t++) str_EQ[18][t] = str_EQ_mode18[t];
    for (int t = 0; t < 6; t++) str_EQ[19][t] = str_EQ_mode19[t];

    //R5.00 Set each pedal to its selected style/mode.
    cbPedal[1].setSelectedId(*makoProcessor.Setting[e_P1Mode]);
    cbPedal[2].setSelectedId(*makoProcessor.Setting[e_P2Mode]);
    cbPedal[3].setSelectedId(*makoProcessor.Setting[e_P3Mode]);
    cbPedal[4].setSelectedId(*makoProcessor.Setting[e_P4Mode]);
    cbPedal[5].setSelectedId(*makoProcessor.Setting[e_P5Mode]);
    cbPedal[6].setSelectedId(*makoProcessor.Setting[e_P6Mode]);
    cbPedal[7].setSelectedId(*makoProcessor.Setting[e_P7Mode]);
    cbPedal[8].setSelectedId(*makoProcessor.Setting[e_P8Mode]);
    
    //R5.00 We could pull DEFAULT values if we had an array of string defs. Get Default
    //for (int t = 0; t < KNOBCOUNT; t++) DefaultVals[t] = p.parameters.getParameter("in_gain")->getDefaultValue();
    
    //R5.00 Initialize the STYLE of pedals or image index can crash.
    for (int t = 0; t < PLookMax; t++) PLook[t].Style = 0;
            
    //R5.00 Update button toggle state when DAW resets everything.
    if (makoProcessor.InputEQ_4xOS == true)
        butAmp4x.setToggleState(true, juce::dontSendNotification);
    else
        butAmp4x.setToggleState(false, juce::dontSendNotification);

    //R5.00 Upate button toggle state when DAW resets everything.
    if (makoProcessor.makoVUHide == 1)
        butVUHide.setToggleState(true, juce::dontSendNotification);
    else
        butVUHide.setToggleState(false, juce::dontSendNotification);

    //R5.00 Upate button toggle state when DAW resets everything.
    if (makoProcessor.makoUIStyle == 1)
        butUIStyle.setToggleState(true, juce::dontSendNotification);
    else
        butUIStyle.setToggleState(false, juce::dontSendNotification);
    UIStyle_Set(makoProcessor.makoUIStyle);

    //R5.00 Set the edit mode to the stored processor value. DAW resets everything when focus is lost/gained.    
    editMode = makoProcessor.makoEditMode;
    
    //R3.10 Start Timer
    startTimerHz(10);
    
    //R5.00 Tell the Processor that the editor is loaded.
    makoProcessor.EDITOR_Loaded = true;
}

//R5.00 Draw the Frequency Response curve.
void MakoDist01AudioProcessorEditor::GUI_FreqTest_Draw(juce::Graphics& g)
{
    float x, y;
    float max = -1000.0f;
    float Xfac = 637.0f / 3.0f;  //637 pixels / 3 decades (4.3-1.3).
    float Yfac = 151.0f / 50.0f; //151 pixels / 50 dB

    /*
    //R1.00 Get loudest amplitude.
    for (int t = 20; t <= 20000; t++)
        if (max < makoProcessor.makoFreqGfxAmpl[t]) max = makoProcessor.makoFreqGfxAmpl[t];

    //R1.00 Normalize to 0 dB. 
    max = 0.0f - max;
    for (int t = 20; t <= 20000; t++)
    {
        makoProcessor.makoFreqGfxAmpl[t] += max;
        if (makoProcessor.makoFreqGfxAmpl[t] < -50.0f) makoProcessor.makoFreqGfxAmpl[t] = -50.0f;
    }
    */

    //637,151 Corners: 145,134-782,285 X = 1.30103 - 4.30103 (20-20k)   
    g.setColour(juce::Colour(0xFFFF8000));

    //R5.00 Draw the measured Frequency Response curve.
    juce::Path pathTrace;
    y = 134 - (makoProcessor.makoFreqGfxAmpl[20] * Yfac);
    x = 145 + int((log10f(float(20)) - 1.30103f) * Xfac); //212.0f
    pathTrace.startNewSubPath(x, y);
    for (int t = 20; t <= 20000; t++)
    {
        y = 134 - (makoProcessor.makoFreqGfxAmpl[t] * Yfac); //R1.00 Amplitude 0-50 dB.
        x = 145 + int((log10f(float(t)) - 1.30103f) * Xfac);    
        pathTrace.lineTo(x,y);
    }
    //pathTrace.closeSubPath();
    g.strokePath(pathTrace, juce::PathStrokeType(1.0f));

    
}

MakoDist01AudioProcessorEditor::~MakoDist01AudioProcessorEditor()
{
    stopTimer();
}

//R5.00 Handle any SLIDER control changes.
void MakoDist01AudioProcessorEditor::sliderValueChanged(juce::Slider* slider)
{    
    //R3.10 Check which slider has been adjusted.
    for (int t = 0; t < e_Final; t++)
    {
        if (slider == &sldKnob[t])
        {
            //R5.00 Update HELP bar.
            //if (LangStringHelp[t] != "") labHelp.setText(LangStringHelp[t], juce::dontSendNotification);
            if (HelpString[t] != nullptr) labHelp.setText(*HelpString[t], juce::dontSendNotification);
            
            //R3.10 Flag that this needs updated.
            makoProcessor.SettingRqd[t] = true;

            //R3.10 Check for PEDAL updates.
            if ((e_P1Mode <= t) && (t <= e_P8F4Q))
            {
                if ((e_P1Mode <= t) && (t <= e_P1F4Q)) makoProcessor.SettingPed[1] = true;
                if ((e_P2Mode <= t) && (t <= e_P2F4Q)) makoProcessor.SettingPed[2] = true;
                if ((e_P3Mode <= t) && (t <= e_P3F4Q)) makoProcessor.SettingPed[3] = true;
                if ((e_P4Mode <= t) && (t <= e_P4F4Q)) makoProcessor.SettingPed[4] = true;
                if ((e_P5Mode <= t) && (t <= e_P5F4Q)) makoProcessor.SettingPed[5] = true;
                if ((e_P6Mode <= t) && (t <= e_P6F4Q)) makoProcessor.SettingPed[6] = true;
                if ((e_P7Mode <= t) && (t <= e_P7F4Q)) makoProcessor.SettingPed[7] = true;
                if ((e_P8Mode <= t) && (t <= e_P8F4Q)) makoProcessor.SettingPed[8] = true;
            }

            //R3.10 Update our Amp EQs.
            if (t == e_AmpEQMode) 
            {
                Mako_EQ_Update(false);
                repaint();
            }            

            //R3.10 We need to update settings in processor.
            //R3.10 Increment changed var to be sure, every change gets made, changed var is decremented in processor.
            makoProcessor.makoSettingsChanged += 1;

            //R3.10 Refresh screen if selecting ENABLED.
            if (t == e_InEnabled) repaint();
            if (t == e_AmpEnabled) repaint();
            if (t == e_IREnabled) repaint();
            if (t == e_P1Enabled) makoProcessor.Indicator[1] = 0; repaint();
            if (t == e_P2Enabled) makoProcessor.Indicator[2] = 0; repaint();
            if (t == e_P3Enabled) makoProcessor.Indicator[3] = 0; repaint();
            if (t == e_P4Enabled) makoProcessor.Indicator[4] = 0; repaint();
            if (t == e_P5Enabled) makoProcessor.Indicator[5] = 0; repaint();
            if (t == e_P6Enabled) makoProcessor.Indicator[6] = 0; repaint();
            if (t == e_P7Enabled) makoProcessor.Indicator[7] = 0; repaint();
            if (t == e_P8Enabled) makoProcessor.Indicator[8] = 0; repaint();
            if (t == e_Mod1Enabled) makoProcessor.Indicator[1] = 0; repaint();
            if (t == e_Mod2Enabled) makoProcessor.Indicator[2] = 0; repaint();
            if (t == e_Mod1Enabled) repaint();
            if (t == e_Mod2Enabled) repaint();
            if (t == e_DelEnabled) repaint();
            if (t == e_RevEnabled) repaint();
            
            if ((EM_Ped1 <= editMode) && (editMode <= EM_Ped8)) Pedal_PrintValue(t);

            //R3.10 We have captured the correct slider change, exit this function.
            return;
        }
    }

}

//==============================================================================
void MakoDist01AudioProcessorEditor::paint (juce::Graphics& g)
{          
    //R5.00 If we changed edit mode, hide the last used controls. 
    if (editMode != editModeLast)
    {   
        EDITMODE_HideAllControls();
        makoProcessor.makoEditMode = editMode;
    }
    
    //R1.00 Paint the background.
    g.drawImageAt(imgBack, 0, 0);                
   
    //R4.00 Draw Pedal and Mod SIGNAL PATHs. 
    Draw_Signal_Amp(g);
    Draw_Signal_IR(g);
    Draw_Signal_Pedals(g);    
    Draw_Signal_Mod(g);  
    Draw_Signal_Mix2(g);
    Draw_Signal_Delay(g);
    Draw_Signal_Reverb(g);
    Draw_Signal_IO(g);
    
    
    //R5.00 Check for FREQUENCY TEST, do normal paint otherwise.
    if (makoProcessor.makoFreqTest != e_FToff)
        Paint_FreqTest(g);
    else
    {
        //R4.00 Paint the current objects being edited.
        switch (editMode)
        {
        case EM_DefAmps: DefAmp_Draw(g); break;
        case EM_DefIRs: DefIR_Draw(g); break;
        case EM_Input: Paint_Input(g); break;
        case EM_Ped1: Paint_Ped1(g); break;
        case EM_Ped2: Paint_Ped2(g); break;
        case EM_Ped3: Paint_Ped3(g); break;
        case EM_Ped4: Paint_Ped4(g); break;
        case EM_Ped5: Paint_Ped5(g); break;
        case EM_Ped6: Paint_Ped6(g); break;
        case EM_Ped7: Paint_Ped7(g); break;
        case EM_Ped8: Paint_Ped8(g); break;
        case EM_Mod1: Paint_Mod1(g); break;
        case EM_Mod2: Paint_Mod2(g); break;
        case EM_Amp: Paint_Amp(g); break;
        case EM_IR: Paint_IR(g); break;
        case EM_Mix2: Paint_Mix2(g); break;
        case EM_Delay: Paint_Delay(g); break;
        case EM_Reverb: Paint_Reverb(g); break;
        case EM_Output: Paint_Output(g); break;
        case EM_Perform: Paint_Perform(g); break;
        case EM_IRPulse: Paint_IRPulse(g); break;
        default: Paint_Splash(g); break;
        }
    }

    //R4.00 Update last Edit Mode.
    editModeLast = editMode;    
    
}

//R5.00 Set unused controls to invisible when changing Edit Modes.
void MakoDist01AudioProcessorEditor::EDITMODE_HideAllControls()
{
    
    //R5.00 Hide ALL knob objects except AmpMode (Stereo/Mono).
    for (int t = 0; t < e_Final; t++) sldKnob[t].setVisible(false);
            
    cbRevMode.setVisible(false);
    butDel_Default.setVisible(false);
    butRev_Default.setVisible(false);
    butSave_IRPulse.setVisible(false);

    //R5.00 Hide the Pedal indicator labels.
    for (int t = 0; t < e_PedalCnt; t++) makoProcessor.Indicator[t] = 0;
    makoProcessor.Indicator_Mod[1] = 0;
    makoProcessor.Indicator_Mod[2] = 0;

    if (editMode != EM_Mix2)
    {
        butMix2MuteP1.setVisible(false);
        butMix2MuteP2.setVisible(false);
        butMix2FullP1.setVisible(false);
        butMix2FullP2.setVisible(false);
    }
    if (editMode != EM_None) labError.setVisible(false);
    if (editMode != EM_Input)
    {
        labdBInL.setVisible(false);
        labdBInR.setVisible(false);
        labdBInLGate.setVisible(false);
        labdBInRGate.setVisible(false);
    }
    if (editMode != EM_Output)
    {
        labdBOutL.setVisible(false);
        labdBOutR.setVisible(false);        
    }

    //R5.00 Turn OFF any JUCE controls in the EDIT area when NOT editing. 
    if ((editMode < EM_Ped1) || (EM_Ped8 < editMode) && (EM_Ped1 <= editModeLast) && (editModeLast <= EM_Ped8))
    {
        for (int t = 1; t < e_PedalCnt; t++) cbPedal[t].setVisible(false);
        labValue.setVisible(false);
        labSuffix.setVisible(false);
        labPedInd.setVisible(false); 
        labPedInd.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));        
        butCopy.setVisible(false);
        butPaste.setVisible(false);
        butPed_Default.setVisible(false);
    }
    
    //R5.00 Turn off the Modulator ComboBox selectors.
    if ((editMode != EM_Mod1) && (editModeLast == EM_Mod1))
    {
        cbMod1.setVisible(false);
        butMod_Default.setVisible(false);
        labModInd.setVisible(false); 
        labModInd.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    }
    if ((editMode != EM_Mod2) && (editModeLast == EM_Mod2))
    {
        cbMod2.setVisible(false); 
        butMod_Default.setVisible(false);
        labModInd.setVisible(false); 
        labModInd.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    }

    //R4.00 Check AMP/IR database editing.
    if ((editMode != EM_DefIRs) && (editModeLast == EM_DefIRs) && (editMode != EM_DefAmps))
    {
        butPageUp.setVisible(false);
        butPageDn.setVisible(false);
        butDBase_Load.setVisible(false);
        butDBase_Save.setVisible(false);        

        //R4.00 If we have unsaved edits, force a save in processor.
        if (DefAmp_Editing == 2)
        {
            DefAmp_Editing = 0;                //R3.00 reset our Database editing var.
            makoProcessor.DefAmp_Save = true;  //R3.00 Tell Proc to save the database.
        }
    }
    if ((editMode != EM_DefAmps) && (editModeLast == EM_DefAmps) && (editMode != EM_DefIRs))
    {
        butPageUp.setVisible(false);
        butPageDn.setVisible(false);
        butDBase_Load.setVisible(false);
        butDBase_Save.setVisible(false);        

        //R4.00 If we have unsaved edits, force a save in processor.
        if (DefAmp_Editing == 2)
        {
            DefAmp_Editing = 0;                //R3.00 reset our Database editing var.
            makoProcessor.DefAmp_Save = true;  //R3.00 Tell Proc to save the database.
        }
    }


    //R4.00 Modulation 1
    if ((editMode != EM_Mod1) && (editModeLast == EM_Mod1))
    {
        butMoMo1_Load.setVisible(false);
        butSammy1_Load.setVisible(false);
        butHarpy1_Load.setVisible(false);
        butCopy.setVisible(false);
        butPaste.setVisible(false);
    }

    //R4.00 Modulation 2
    if ((editMode != EM_Mod2) && (editModeLast == EM_Mod2))
    {
        butMoMo2_Load.setVisible(false);
        butSammy2_Load.setVisible(false);
        butHarpy2_Load.setVisible(false);
        butCopy.setVisible(false);
        butPaste.setVisible(false);
    }

    //R4.00 AMPLIFIER
    if ((editMode != EM_Amp) && (editModeLast == EM_Amp))
    {
        cbAmpList.setVisible(false);
        butResetEQ.setVisible(false);
        butGetDefIR.setVisible(false);
        //butAmpOS.setVisible(false);
    }

    //R4.00 IMPULSE RESPONSES
    if ((editMode != EM_IR) && (editModeLast == EM_IR))
    {
        cbIRLList.setVisible(false);
        cbIRRList.setVisible(false);
        butIRCalcL.setVisible(false);
        butIRCalcR.setVisible(false);
        sldKnob[e_AmpMode].setVisible(false); 
        sldKnob[e_IRQual].setVisible(false);
    }

    //R5.00 If Modulating, update controls being used.
    //R5.00 Weird case we are turning on controls here. 
    //Needs fixed.
    if (editMode == EM_Mod1) Mod1_UpdateControls();
    if (editMode == EM_Mod2) Mod2_UpdateControls();
}

void MakoDist01AudioProcessorEditor::Text_Title(juce::Graphics& g, int x, int y, juce::Colour colBot, juce::Colour colTop, juce::String Title)
{
    g.setColour(colBot);
    g.drawText(Title, x - 1, y + 1, 580, 15, juce::Justification::centredLeft, 0);
    g.setColour(colTop);
    g.drawText(Title, x, y, 580, 15, juce::Justification::centredLeft, 0);
}


void MakoDist01AudioProcessorEditor::Paint_Input(juce::Graphics& g)
{
    //R5.00 Draw the background image.
    g.drawImageAt(img_Panel_01_IO, 116, 109);

    //R4.00 HEADERS    
    g.setFont(14.0f);
    Text_Title(g, 120, 120, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "INPUT");
    g.setColour(juce::Colour(0xFFC0C0C0));
    g.drawText("Path 2 is always stereo.", 120, 290, 285, 15, juce::Justification::centredLeft, 0);    
    g.drawText("Path 2 is always stereo.Path 2 bypasses Amp/IR section.", 120, 305, 285, 15, juce::Justification::centredLeft, 0);

    g.setColour(juce::Colour(0xFF000000));
    g.setFont(12.0f);    
    g.drawText("Gain", 320, 180, 70, 15, juce::Justification::centred, 0);
    g.drawText("Noise Gate", 420, 180, 70, 15, juce::Justification::centred, 0);
    g.drawText("Freq Gate", 520, 180, 70, 15, juce::Justification::centred, 0);    

    //R5.00 Write Gates Enabled indicator.
    if (sldKnob[e_InEnabled].getValue() < .5f)
    {
        g.setColour(juce::Colour(0xFF00FF00));
        g.drawText("Gates Bypassed", 214, 154, 90, 15, juce::Justification::centred, 0);
    }

    /*
    g.setColour(juce::Colour(0xFF00FF00));
    int tPeak = int(makoProcessor.makoClip_Input * 100);
    g.fillRect(225, 275 - tPeak, 10, tPeak);
    g.setColour(juce::Colour(0xFFFFFF00));
    tPeak = juce::Decibels::gainToDecibels(makoProcessor.makoClip_Input);    
    labdBIn1.setVisible(true);
    labdBIn1.setText(std::to_string(tPeak), juce::sendNotification);
    tPeak = abs(tPeak);
    g.fillRect(235, 175 + tPeak, 10, 100-tPeak);
    makoProcessor.makoClip_Input = 0.0f;
    */

    sldKnob[e_InEnabled].setVisible(true);
    sldKnob[e_InGain].setVisible(true);
    sldKnob[e_InGate].setVisible(true);
    sldKnob[e_InGateF].setVisible(true);    
}

void MakoDist01AudioProcessorEditor::Paint_Ped1(juce::Graphics& g)
{
    int tInt;

    PedalKnob_Draw(g, 1);

    //R4.00 HEADERS
    g.setFont(12.0f);
    Text_Title(g, 120, 115, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "PEDAL 1");
    
    g.setColour(juce::Colour(0xFFE0E0E0));
    g.drawText("Effect Type", 170, 115, 80, 15, juce::Justification::centredLeft, 0);
    tInt = int(*makoProcessor.Setting[e_P1Mode]) - 1;
    g.drawText(PedalHelpString[tInt], 120, 290, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText(PedalHelpString2[tInt], 120, 305, 580, 15, juce::Justification::centredLeft, 0);
    cbPedal[1].setVisible(true); 
    labValue.setVisible(true);
    labSuffix.setVisible(true);
    labPedInd.setVisible(true);

    butPed_Default.setVisible(true);

    butCopy.setVisible(true);
    butPaste.setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Ped2(juce::Graphics& g)
{
    int tInt;

    PedalKnob_Draw(g, 2);

    //R4.00 HEADERS    
    g.setFont(12.0f);
    Text_Title(g, 120, 115, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "PEDAL 2");

    g.setColour(juce::Colour(0xFFE0E0E0));
    g.drawText("Effect Type", 170, 115, 80, 15, juce::Justification::centredLeft, 0);
    tInt = int(*makoProcessor.Setting[e_P2Mode]) - 1;
    g.drawText(PedalHelpString[tInt], 120, 290, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText(PedalHelpString2[tInt], 120, 305, 580, 15, juce::Justification::centredLeft, 0);
    cbPedal[2].setVisible(true);    
    labValue.setVisible(true);
    labSuffix.setVisible(true);
    labPedInd.setVisible(true);

    butPed_Default.setVisible(true);

    butCopy.setVisible(true);
    butPaste.setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Ped3(juce::Graphics& g)
{
    int tInt;

    PedalKnob_Draw(g, 3);

    //R4.00 HEADERS
    g.setFont(12.0f);
    Text_Title(g, 120, 115, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "PEDAL 3");

    g.setColour(juce::Colour(0xFFE0E0E0));
    g.drawText("Effect Type", 170, 115, 80, 15, juce::Justification::centredLeft, 0);
    tInt = int(*makoProcessor.Setting[e_P3Mode]) - 1;
    g.drawText(PedalHelpString[tInt], 120, 290, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText(PedalHelpString2[tInt], 120, 305, 580, 15, juce::Justification::centredLeft, 0);
    cbPedal[3].setVisible(true); 
    labValue.setVisible(true);
    labSuffix.setVisible(true);
    labPedInd.setVisible(true);

    butPed_Default.setVisible(true);

    butCopy.setVisible(true);
    butPaste.setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Ped4(juce::Graphics& g)
{
    int tInt;

    PedalKnob_Draw(g, 4);

    //R4.00 HEADERS
    g.setFont(12.0f);
    Text_Title(g, 120, 115, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "PEDAL 4");

    g.setColour(juce::Colour(0xFFE0E0E0));
    g.drawText("Effect Type", 170, 115, 80, 15, juce::Justification::centredLeft, 0);
    tInt = int(*makoProcessor.Setting[e_P4Mode]) - 1;
    g.drawText(PedalHelpString[tInt], 120, 290, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText(PedalHelpString2[tInt], 120, 305, 580, 15, juce::Justification::centredLeft, 0);
    cbPedal[4].setVisible(true);
    labValue.setVisible(true);
    labSuffix.setVisible(true);
    labPedInd.setVisible(true);

    butPed_Default.setVisible(true);

    butCopy.setVisible(true);
    butPaste.setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Ped5(juce::Graphics& g)
{
    int tInt;

    PedalKnob_Draw(g, 5);

    //R4.00 HEADERS
    g.setFont(12.0f);
    Text_Title(g, 120, 115, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "PEDAL 5");

    g.setColour(juce::Colour(0xFFE0E0E0));
    g.drawText("Effect Type", 170, 115, 80, 15, juce::Justification::centredLeft, 0);
    tInt = int(*makoProcessor.Setting[e_P5Mode]) - 1;
    g.drawText(PedalHelpString[tInt], 120, 290, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText(PedalHelpString2[tInt], 120, 305, 580, 15, juce::Justification::centredLeft, 0);
    cbPedal[5].setVisible(true);
    labValue.setVisible(true);
    labSuffix.setVisible(true);
    labPedInd.setVisible(true);

    butPed_Default.setVisible(true);

    butCopy.setVisible(true);
    butPaste.setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Ped6(juce::Graphics& g)
{
    int tInt;

    PedalKnob_Draw(g, 6);

    //R4.00 HEADERS
    g.setFont(12.0f);
    Text_Title(g, 120, 115, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "PEDAL 6");

    g.setColour(juce::Colour(0xFFE0E0E0));
    g.drawText("Effect Type", 170, 115, 80, 15, juce::Justification::centredLeft, 0);
    tInt = int(*makoProcessor.Setting[e_P6Mode]) - 1;
    g.drawText(PedalHelpString[tInt], 120, 290, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText(PedalHelpString2[tInt], 120, 305, 580, 15, juce::Justification::centredLeft, 0);
    cbPedal[6].setVisible(true);
    labValue.setVisible(true);
    labSuffix.setVisible(true);
    labPedInd.setVisible(true);

    butPed_Default.setVisible(true);

    butCopy.setVisible(true);
    butPaste.setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Ped7(juce::Graphics& g)
{
    int tInt;

    PedalKnob_Draw(g, 7);

    //R4.00 HEADERS
    g.setFont(12.0f);
    Text_Title(g, 120, 115, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "PEDAL 7");

    g.setColour(juce::Colour(0xFFE0E0E0));
    g.drawText("Effect Type", 170, 115, 80, 15, juce::Justification::centredLeft, 0);
    tInt = int(*makoProcessor.Setting[e_P7Mode]) - 1;
    g.drawText(PedalHelpString[tInt], 120, 290, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText(PedalHelpString2[tInt], 120, 305, 580, 15, juce::Justification::centredLeft, 0);
    cbPedal[7].setVisible(true);
    labValue.setVisible(true);
    labSuffix.setVisible(true);
    labPedInd.setVisible(true);

    butPed_Default.setVisible(true);

    butCopy.setVisible(true);
    butPaste.setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Ped8(juce::Graphics& g)
{
    int tInt;

    PedalKnob_Draw(g, 8);

    //R4.00 HEADERS
    g.setFont(12.0f);
    Text_Title(g, 120, 115, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "PEDAL 8");

    g.setColour(juce::Colour(0xFFE0E0E0));
    g.drawText("Effect Type", 170, 115, 80, 15, juce::Justification::centredLeft, 0);
    tInt = int(*makoProcessor.Setting[e_P8Mode]) - 1;
    g.drawText(PedalHelpString[tInt], 120, 290, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText(PedalHelpString2[tInt], 120, 305, 580, 15, juce::Justification::centredLeft, 0);
    cbPedal[8].setVisible(true);
    labValue.setVisible(true);
    labSuffix.setVisible(true);
    labPedInd.setVisible(true);

    butPed_Default.setVisible(true);

    butCopy.setVisible(true);
    butPaste.setVisible(true);
}


void MakoDist01AudioProcessorEditor::Paint_Mod1(juce::Graphics& g)
{    
    //R5.00 Draw color Background.
    g.drawImageAt(img_Panel_01_Mod1, 116, 109);
    
    //R2.00 HEADERS
    g.setFont(12.0f);
    Text_Title(g, 120, 117, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "MODULATION 1");
    
    g.setColour(juce::Colour(0xFFC0C0C0));    
    g.drawText("Effect Type", 300, 117, 580, 15, juce::Justification::centredLeft, 0);    
    g.drawText(ModHelpString[int(*makoProcessor.Setting[e_Mod1Type])], 120, 305, 580, 15, juce::Justification::centredLeft, 0);
        
    //R4.00 Setup synth file loading options.
    switch (int(*makoProcessor.Setting[e_Mod1Type]))
    {
    case 13:
        butMoMo1_Load.setVisible(true);
        g.drawText(makoProcessor.Syn_MoMo1_File, 120, 290, 580, 15, juce::Justification::centredLeft, 0);
        break;
    case 14:
        butSammy1_Load.setVisible(true);
        g.drawText(makoProcessor.Syn_Sammy1_File, 120, 290, 580, 15, juce::Justification::centredLeft, 0);
        break;
    case 15:
        butHarpy1_Load.setVisible(true);
        g.drawText(makoProcessor.Syn_Harpy1_File, 120, 290, 580, 15, juce::Justification::centredLeft, 0);
        break;
    }

    sldKnob[e_Mod1Enabled].setVisible(true);
    //Mod1_UpdateControls();
    cbMod1.setVisible(true);
    cbMod2.setVisible(false);
    butMod_Default.setVisible(true);
    labModInd.setVisible(true);

    //R4.00 Draw the control Title and outline. 
    for (int t = e_Mod1Rate; t < (e_Mod1Rate + 6); t++)
    {
        g.setColour(juce::Colour(0xFF000000));        
        g.drawText(sldKnob[t].getTitle(), sldKnob[t].getPosition().x + 1, sldKnob[t].getPosition().y - 14, 70, 15, juce::Justification::centred, 0);
        g.setColour(juce::Colour(0xFFFFFFFF));
        g.drawText(sldKnob[t].getTitle(), sldKnob[t].getPosition().x, sldKnob[t].getPosition().y - 15, 70, 15, juce::Justification::centred, 0);
        //g.setColour(juce::Colour(0xFF404040));
        //g.drawEllipse(sldKnob[t].getPosition().x + 24.0f, sldKnob[t].getPosition().y + 15.0f, 20.0f, 20.0f, 1.0f);        
    }
    g.setColour(juce::Colour(0xFFFFFFFF));

    //R4.00 Draw the Control Extension if enabled.
    for (int t = 0; t < 6; t++)
    {
        if (ModExt[1][t].Enabled) g.drawImageAt(img_SldExten, ModExt[1][t].x1, ModExt[1][t].y1);
    }

    butCopy.setVisible(true);
    butPaste.setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Mod2(juce::Graphics& g)
{
    //R5.00 Draw color Background.    
    //g.drawImageAt(img_Panel_01_Mod2, 116, 109);
    g.drawImageAt(img_Panel_01_RackBlk1, 116, 109);
     
    //R5.00 LED Display
    g.setFont(20.0f);
    g.setColour(juce::Colour(0xFF40B0FF));
    int tI = *makoProcessor.Setting[e_Mod2Type];
    //g.drawText("Effect " + std::to_string(tI), 660, 188, 77, 15, juce::Justification::centred, 0);
    g.drawText("Effect " + std::to_string(tI), 660, 217, 77, 15, juce::Justification::centred, 0);

    //R2.00 HEADERS
    g.setFont(12.0f);
    Text_Title(g, 120, 117, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "MODULATION 2");    
    g.setColour(juce::Colour(0xFFC0C0C0));    
    g.drawText("Effect Type", 300, 117, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText(ModHelpString[int(*makoProcessor.Setting[e_Mod2Type])], 120, 305, 580, 15, juce::Justification::centredLeft, 0);

    //R4.00 Setup synth file loading options.
    switch (int(*makoProcessor.Setting[e_Mod2Type]))
    {
    case 13:
        butMoMo2_Load.setVisible(true);
        g.drawText(makoProcessor.Syn_MoMo2_File, 120, 290, 580, 15, juce::Justification::centredLeft, 0);
        break;
    case 14:
        butSammy2_Load.setVisible(true);
        g.drawText(makoProcessor.Syn_Sammy2_File, 120, 290, 580, 15, juce::Justification::centredLeft, 0);
        break;
    case 15:
        butHarpy2_Load.setVisible(true);
        g.drawText(makoProcessor.Syn_Harpy2_File, 120, 290, 580, 15, juce::Justification::centredLeft, 0);
        break;
    }

    sldKnob[e_Mod2Enabled].setVisible(true);    
    cbMod1.setVisible(false);
    cbMod2.setVisible(true);
    butMod_Default.setVisible(true);
    labModInd.setVisible(true);

    //R4.00 Draw the control Title and outline.
    for (int t = e_Mod2Rate; t < (e_Mod2Rate + 6); t++)
    {
        g.setColour(juce::Colour(0xFF000000));
        g.drawText(sldKnob[t].getTitle(), sldKnob[t].getPosition().x + 1, sldKnob[t].getPosition().y - 14, 70, 15, juce::Justification::centred, 0);
        g.setColour(juce::Colour(0xFFFFFFFF));
        g.drawText(sldKnob[t].getTitle(), sldKnob[t].getPosition().x, sldKnob[t].getPosition().y - 15, 70, 15, juce::Justification::centred, 0);
        //g.setColour(juce::Colour(0xFF404040));
        //g.drawEllipse(sldKnob[t].getPosition().x + 24.0f, sldKnob[t].getPosition().y + 15.0f, 20.0f, 20.0f, 1.0f);
    }
    g.setColour(juce::Colour(0xFFFFFFFF));

    //R4.00 Draw the Control Extension if enabled.
    for (int t = 0; t < 6; t++)
    {
        if (ModExt[2][t].Enabled) g.drawImageAt(img_SldExten, ModExt[2][t].x1, ModExt[2][t].y1);
    }

    butCopy.setVisible(true);
    butPaste.setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Amp(juce::Graphics& g)
{
    if (DefAmp_Update) DefAmp_UpdateList();

    g.drawImageAt(img_Panel_01_Amp, 116, 109);

    //R2.00 HEADERS
    g.setFont(12.0f);
    Text_Title(g, 120, 117, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "AMPLIFIER");
    g.setColour(juce::Colour(0xFF00FF00));
    if (!makoProcessor.InputEQ_PreEQ) g.setColour(juce::Colour(0xFF506050));
    g.drawText("Pre EQ", 508, 117, 50, 15, juce::Justification::centredLeft, 0);
    
    g.setFont(12.0f);
    g.setColour(juce::Colour(0xFFFFFFFF));
    g.drawText("Vol", 120, 140, 60, 15, juce::Justification::centred, 0);
    g.drawText("Gain", 180, 140, 60, 15, juce::Justification::centred, 0);
    g.drawText("Thump", 240, 140, 60, 15, juce::Justification::centred, 0);
    g.drawText("Air", 300, 140, 60, 15, juce::Justification::centred, 0);
    g.drawText("AirF", 360, 140, 60, 15, juce::Justification::centred, 0);
    g.drawText("Power", 420, 140, 60, 15, juce::Justification::centred, 0);

    g.drawText("Qual", 540, 140, 60, 15, juce::Justification::centred, 0);
    g.drawText("Slope", 600, 140, 60, 15, juce::Justification::centred, 0);
    g.drawText("Sag", 660, 140, 60, 15, juce::Justification::centred, 0);
    g.drawText("Clean Vol", 720, 140, 60, 15, juce::Justification::centred, 0);    

    g.drawText("Boom", 120, 230, 60, 15, juce::Justification::centred, 0);
    g.drawText("Crisp", 180, 230, 60, 15, juce::Justification::centred, 0);
    g.drawText("EQ Style", 300, 230, 60, 15, juce::Justification::centred, 0);
    g.drawText("Hi Cut", 720, 230, 60, 15, juce::Justification::centred, 0);

    //R4.00 Draw the EQ freqs.
    int t_EQmode = *makoProcessor.Setting[e_AmpEQMode];
    g.drawText(str_EQ[t_EQmode][0], 360, 230, 60, 15, juce::Justification::centred, 0);
    g.drawText(str_EQ[t_EQmode][1], 420, 230, 60, 15, juce::Justification::centred, 0);
    g.drawText(str_EQ[t_EQmode][2], 480, 230, 60, 15, juce::Justification::centred, 0);
    g.drawText(str_EQ[t_EQmode][3], 540, 230, 60, 15, juce::Justification::centred, 0);
    g.drawText(str_EQ[t_EQmode][4], 600, 230, 60, 15, juce::Justification::centred, 0);
    g.drawText(str_EQ[t_EQmode][5], 660, 230, 60, 15, juce::Justification::centred, 0);

    //R4.00 Draw section divider lines.
    g.setColour(juce::Colour(0xFFF000000));
    g.drawVerticalLine(510, 145, 220);
    g.drawVerticalLine(270, 234, 310);
    g.setColour(juce::Colour(0xFFF606060));
    g.drawVerticalLine(512, 145, 220);
    g.drawVerticalLine(272, 234, 310);

    //R5.00 Turn on Lists and buttons.
    cbAmpList.setVisible(true);
    butResetEQ.setVisible(true);
    butGetDefIR.setVisible(true);
    
    //R5.00 Turn on knobs.
    sldKnob[e_AmpEnabled].setVisible(true);
    for (int t = e_AmpQual; t < (e_AmpEQMode + 1); t++) sldKnob[t].setVisible(true);
    
    Mako_EQ_Update(true);
}

void MakoDist01AudioProcessorEditor::Paint_IR(juce::Graphics& g)
{
    juce::Path pathTrace;

    if (DefIR_Update) DefIR_UpdateList();
    cbIRLList.setVisible(true);
    cbIRRList.setVisible(true);
    butIRCalcL.setVisible(true);
    butIRCalcR.setVisible(true);
    sldKnob[e_AmpMode].setVisible(true);  //R5.00 Path 1 Mono/Stereo at Cab.
    sldKnob[e_IRQual].setVisible(true);

    //R5.00 Draw the Speaker background image.
    g.drawImageAt(img_Panel_01_SpkrSim, 116, 109);

    //R2.00 HEADERS
    g.setFont(12.0f);
    Text_Title(g, 120, 115, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "SPEAKER IMPULSE RESPONSE");
    g.setColour(juce::Colour(0xFFE0E0E0));
    g.drawText("MONO operation uses Left channel only.", 120, 305, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText("Mono", 535, 116, 80, 15, juce::Justification::centredLeft, 0);
    g.drawText("Stereo", 640, 116, 80, 15, juce::Justification::centredLeft, 0);
    g.drawText("1024", 385, 116, 80, 15, juce::Justification::centredLeft, 0);
    g.drawText("2048", 490, 116, 80, 15, juce::Justification::centredLeft, 0);


    g.setFont(10.0f);
    g.setColour(juce::Colour(0xFFFFFFFF));
    g.drawText("Left", 185, 180, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText("Right", 185, 210, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText("(L)  L     Mix     R", 185, 235, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText("(R)  L     Mix     R", 185, 265, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText("Left Shift", 375, 235, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText("Right Shift", 375, 265, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText("Left Vol", 565, 235, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText("Right Vol", 565, 265, 580, 15, juce::Justification::centredLeft, 0);
    
    
    g.drawText(std::to_string(makoProcessor.makoIRL_Len), 535, 180, 580, 15, juce::Justification::centredLeft, 0);
    g.drawText(std::to_string(makoProcessor.makoIRR_Len), 535, 210, 580, 15, juce::Justification::centredLeft, 0);

    //R4.00 Draw the first 100 points of the currently loaded IR.
    //g.setColour(juce::Colour(0xFF002640));
    //g.fillRect(615, 190, 100, 20);
    //g.fillRect(615, 220, 100, 20);
    g.setColour(juce::Colour(0xFFFFFFFF));
    g.drawRect(610, 176, 2, 20);    
    pathTrace.startNewSubPath(615, 190); for (int t = 0; t < 99; t++)  pathTrace.lineTo(615 + t, int(190 - (makoProcessor.IR_Vis_L1[t] * 10.0f))); g.strokePath(pathTrace, juce::PathStrokeType(1.0f));
    pathTrace.startNewSubPath(615, 220); for (int t = 0; t < 99; t++)  pathTrace.lineTo(615 + t, int(220 - (makoProcessor.IR_Vis_R1[t] * 10.0f))); g.strokePath(pathTrace, juce::PathStrokeType(1.0f));
    pathTrace.clear(); //R4.00 Need to clear for color change.

    g.setColour(juce::Colour(0xFFFFA040));
    g.drawRect(610, 206, 2, 20);
    pathTrace.startNewSubPath(615, 190); for (int t = 0; t < 99; t++)  pathTrace.lineTo(615 + t, int(190 - (makoProcessor.IR_Vis_L2[t] * 10.0f))); g.strokePath(pathTrace, juce::PathStrokeType(1.0f));
    pathTrace.startNewSubPath(615, 220); for (int t = 0; t < 99; t++)  pathTrace.lineTo(615 + t, int(220 - (makoProcessor.IR_Vis_R2[t] * 10.0f))); g.strokePath(pathTrace, juce::PathStrokeType(1.0f));

    sldKnob[e_IREnabled].setVisible(true);
    sldKnob[e_IRLVoice].setVisible(true);
    sldKnob[e_IRRVoice].setVisible(true);
    sldKnob[e_IRLSize].setVisible(true);
    sldKnob[e_IRRSize].setVisible(true);    
    sldKnob[e_IRLVol].setVisible(true);
    sldKnob[e_IRRVol].setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Delay(juce::Graphics& g)
{
    //R5.00 Draw the Background Image.
    g.drawImageAt(img_Panel_01_Delay, 116, 109);

    //R5.00 HEADERS
    g.setFont(12.0f);
    //Text_Title(g, 120, 125, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "DELAY");

    //g.setGradientFill(juce::ColourGradient(juce::Colour(0xFF808080), 0, 160, juce::Colour(0xFF404040), 720, 280, false));
    //g.fillRoundedRectangle(175.0f, 155.0f, 560.0f, 105.0f, 4.0f);
    //g.setGradientFill(juce::ColourGradient(juce::Colour(0xFF202020), 0, 160, juce::Colour(0xFFC0C0C0), 0, 280, false));
    //g.drawRoundedRectangle(175.0f, 155.0f, 560.0f, 105.0f, 4.0f, 1.0f);

    //R5.00 Draw the control Title and outline.    
    for (int t = e_DelTime; t < (e_DelDuck+1); t++)
    {
        g.setColour(juce::Colour(0xFF000000));
        g.drawText(sldKnob[t].getTitle(), sldKnob[t].getPosition().x + 1, sldKnob[t].getPosition().y - 14, 70, 15, juce::Justification::centred, 0);
        g.setColour(juce::Colour(0xFFFFFFFF));
        g.drawText(sldKnob[t].getTitle(), sldKnob[t].getPosition().x, sldKnob[t].getPosition().y - 15, 70, 15, juce::Justification::centred, 0);        
    }
    g.setColour(juce::Colour(0xFFFFFFFF));

    butDel_Default.setVisible(true);
    sldKnob[e_DelEnabled].setVisible(true);
    sldKnob[e_DelMix].setVisible(true);
    sldKnob[e_DelTime].setVisible(true);
    sldKnob[e_DelOffset].setVisible(true);
    sldKnob[e_DelRepeat].setVisible(true);
    sldKnob[e_DelBal].setVisible(true);
    sldKnob[e_DelTone].setVisible(true);
    sldKnob[e_DelDuck].setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Reverb(juce::Graphics& g)
{
    //R5.00 Draw the block background.
    g.drawImageAt(img_Panel_01_Verb, 116, 109);

    //R5.00 HEADERS
    g.setFont(12.0f);
    g.setColour(juce::Colour(0xFF000000));
    g.drawText("Effect Type", 300, 120, 580, 15, juce::Justification::centredLeft, 0);
        
    g.setColour(juce::Colour(0xFFFFFFFF));    
    g.drawText("Mix",       160, 173, 70, 15, juce::Justification::centred, 0);
    g.drawText("Decay",     230, 173, 70, 15, juce::Justification::centred, 0);
    g.drawText("Room Size", 300, 173, 70, 15, juce::Justification::centred, 0);
    g.drawText("PreDelay",  370, 173, 70, 15, juce::Justification::centred, 0);
    g.drawText("High Cut",  440, 173, 70, 15, juce::Justification::centred, 0);
    g.drawText("Low Cut",   510, 173, 70, 15, juce::Justification::centred, 0);    
    g.drawText("Ducking",   580, 173, 70, 15, juce::Justification::centred, 0);
    g.drawText("Balance",   650, 173, 70, 15, juce::Justification::centred, 0);
    g.drawText("Chorus",    720, 173, 70, 15, juce::Justification::centred, 0);
    
    //R5.00 Enable the controls for this block.
    cbRevMode.setVisible(true);
    butRev_Default.setVisible(true);

    sldKnob[e_RevEnabled].setVisible(true);
    sldKnob[e_RevMix].setVisible(true);
    sldKnob[e_RevTime].setVisible(true);
    sldKnob[e_RevBal].setVisible(true);
    sldKnob[e_RevChor].setVisible(true);
    sldKnob[e_RevSize].setVisible(true);
    sldKnob[e_RevLP].setVisible(true);
    sldKnob[e_RevHP].setVisible(true);
    sldKnob[e_RevPreD].setVisible(true);
    sldKnob[e_RevDuck].setVisible(true);
}

void MakoDist01AudioProcessorEditor::Paint_Mix2(juce::Graphics& g)
{
    //R5.00 Draw the background image.
    g.drawImageAt(img_Panel_01_IO, 116, 109);

    //R2.00 HEADERS
    g.setFont(14.0f);
    g.setColour(juce::Colour(0xFFFFFFFF));    
    g.drawText("PATH 1 + 2 MIXER", 120, 120, 70, 15, juce::Justification::centred, 0);

    //R5.00 Draw the control Title and outline.    
    g.setFont(12.0f);
    g.setColour(juce::Colour(0xFF000000));
    for (int t = e_Mix2P1L; t < (e_Mix2P2R + 1); t++)
    {        
        g.drawText(sldKnob[t].getTitle(), sldKnob[t].getPosition().x + 1, sldKnob[t].getPosition().y - 14, 70, 15, juce::Justification::centred, 0);     
    }
        
    //g.setColour(juce::Colour(0xFF00FF00));
    //if (sldKnob[e_Mix2P1Enabled].getValue() < .5f) g.drawText("PATH 1 OFF", 298, 154, 70, 15, juce::Justification::centred, 0);
    //if (sldKnob[e_Mix2P2Enabled].getValue() < .5f) g.drawText("PATH 2 OFF", 542, 154, 70, 15, juce::Justification::centred, 0);


    butMix2MuteP1.setVisible(true);
    butMix2MuteP2.setVisible(true);
    butMix2FullP1.setVisible(true);
    butMix2FullP2.setVisible(true);

    sldKnob[e_Mix2P1Enabled].setVisible(true);
    sldKnob[e_Mix2P2Enabled].setVisible(true);
    sldKnob[e_Mix2P1L].setVisible(true);
    sldKnob[e_Mix2P1R].setVisible(true);
    sldKnob[e_Mix2P2L].setVisible(true);
    sldKnob[e_Mix2P2R].setVisible(true);

}

void MakoDist01AudioProcessorEditor::Paint_Output(juce::Graphics& g)
{
    //R5.00 Draw the background image.
    g.drawImageAt(img_Panel_01_IO, 116, 109);

    //R2.00 HEADERS
    g.setFont(14.0f);
    g.setColour(juce::Colour(0xFFFFFFFF));    
    //g.drawText("OUTPUT", 120, 120, 70, 15, juce::Justification::centredLeft, 0);
    Text_Title(g, 120, 120, juce::Colour(0xFF000000), juce::Colour(0xFFFFFFFF), "OUTPUT");

    g.setFont(12.0f);  
    g.setColour(juce::Colour(0xFF000000));
    g.drawText("Low Cut", 220, 178, 70, 15, juce::Justification::centred, 0);
    g.drawText("High Cut", 295, 178, 70, 15, juce::Justification::centred, 0);
        
    sldKnob[e_OutHP].setVisible(true);
    sldKnob[e_OutLP].setVisible(true); 
    
    //R5.00 Draw the large OUTPUT VU meters.
    //g.fillRect(379, 199, 302, 12);
    //g.fillRect(379, 239, 302, 12);
    g.drawImageAt(img_VUOutput, 378, 197);
    g.drawText("LEFT",  380, 180, 70, 15, juce::Justification::centredLeft, 0);
    g.drawText("RIGHT", 380, 255, 70, 15, juce::Justification::centredLeft, 0);

    g.setGradientFill(juce::ColourGradient(juce::Colour(0xFF00FF00), 380, 0, juce::Colour(0xFFFF8000), 680, 0, false));
    float tdB = juce::Decibels::gainToDecibels(makoProcessor.makoClip_Output[0]);
    if (0.0f < tdB) tdB = 0.0f;
    tdB = -tdB;
    makoProcessor.makoClip_Output[0] = 0.0f;
    g.fillRect(380.0f, 200.0f, (100.0f - tdB) * 3.0f, 10.0f);
    
    tdB = juce::Decibels::gainToDecibels(makoProcessor.makoClip_Output[1]);
    if (0.0f < tdB) tdB = 0.0f;
    tdB = -tdB;
    makoProcessor.makoClip_Output[1] = 0.0f;
    g.fillRect(380.0f, 240.0f, (100.0f - tdB) * 3.0f, 10.0f);

}

//R5.00 Draw the PEDAL CONTROL GROUP panel.
void MakoDist01AudioProcessorEditor::Paint_Perform(juce::Graphics& g)
{
    int cnt = 0;

    juce::Colour Coff = juce::Colour(0xFF606060);
    juce::Colour Con = juce::Colour(0xFFFFFFFF);
    juce::Colour Soff = juce::Colour(0xFF0060A0);
    juce::Colour Son = juce::Colour(0xFF0080FF);    
    juce::Colour Poff = juce::Colour(0xFF808080);
    juce::Colour Pon = juce::Colour(0xFFFF8000);

    g.drawImageAt(img_Panel_Perform, 116, 109);
        
    //R5.00 Draw the Performance Grid.
    g.setFont(12.0f);    
    for (int y = 136; y < 300; y += 36)
    {
        //R5.00 Draw SET button colors depending on clicked or not.
        cnt++;        
        if (Scene_SetOn[cnt])
        {
            g.setColour(juce::Colour(Son));  
            g.fillRoundedRectangle(150.0f, y, 50.0f, 25.0f, 4.0f);            
        }
        else
        {
            g.setColour(juce::Colour(Soff)); 
            g.drawRoundedRectangle(150.0f, y, 50.0f, 25.0f, 4.0f, 1.0f);
        }

        if (Scene_SetOn[cnt + 5])
        {
            g.setColour(juce::Colour(Son));
            g.fillRoundedRectangle(530, y, 50, 25, 4);
        }
        else
        {
            g.setColour(juce::Colour(Soff));
            g.drawRoundedRectangle(530.0f, y, 50.0f, 25.0f, 4.0f, 1.0f);
        }

        //R5.00 Draw the Programmed button.
        if (cnt == Scene_Active)
        {
            g.setColour(juce::Colour(Pon));
            g.fillRoundedRectangle(210, y, 150, 25, 4);
        }
        else
        {
            g.setColour(juce::Colour(Poff));            
            g.drawRoundedRectangle(210.0f, y, 150.0f, 25.0f, 4.0f, 1.0f);
        }

        if ((cnt + 5) == Scene_Active)
        {
            g.setColour(juce::Colour(Pon));
            g.fillRoundedRectangle(370, y, 150, 25, 4);
        }
        else
        {
            g.setColour(juce::Colour(Poff));         
            g.drawRoundedRectangle(370.0f, y, 150.0f, 25.0f, 4.0f, 1.0f);
        }
    }

    //R5.00 Draw the Performance titles/text.
    g.setColour(juce::Colour(0xFFC0C0C0));
    g.drawText("Set 1", 150, 141, 50, 15, juce::Justification::centred, 0);
    g.drawText("Set 2", 150, 177, 50, 15, juce::Justification::centred, 0);
    g.drawText("Set 3", 150, 213, 50, 15, juce::Justification::centred, 0);
    g.drawText("Set 4", 150, 249, 50, 15, juce::Justification::centred, 0);
    g.drawText("Set 5", 150, 285, 50, 15, juce::Justification::centred, 0);

    g.drawText("Set 6", 530, 141, 50, 15, juce::Justification::centred, 0);
    g.drawText("Set 7", 530, 177, 50, 15, juce::Justification::centred, 0);
    g.drawText("Set 8", 530, 213, 50, 15, juce::Justification::centred, 0);
    g.drawText("Set 9", 530, 249, 50, 15, juce::Justification::centred, 0);
    g.drawText("Set 10", 530, 285, 50, 15, juce::Justification::centred, 0);

    g.setFont(14.0f);    
    (sldKnob[e_Scene1].getValue() < 1.0f) ? g.setColour(Coff) : g.setColour(Con); g.drawText("1 - Intro",   210, 141, 150, 15, juce::Justification::centred, 0);
    (sldKnob[e_Scene2].getValue() < 1.0f) ? g.setColour(Coff) : g.setColour(Con); g.drawText("2 - Verse A", 210, 177, 150, 15, juce::Justification::centred, 0);
    (sldKnob[e_Scene3].getValue() < 1.0f) ? g.setColour(Coff) : g.setColour(Con); g.drawText("3 - Verse B", 210, 213, 150, 15, juce::Justification::centred, 0);
    (sldKnob[e_Scene4].getValue() < 1.0f) ? g.setColour(Coff) : g.setColour(Con); g.drawText("4 - Chorus",  210, 249, 150, 15, juce::Justification::centred, 0);
    (sldKnob[e_Scene5].getValue() < 1.0f) ? g.setColour(Coff) : g.setColour(Con); g.drawText("5 - Solo A",  210, 285, 150, 15, juce::Justification::centred, 0);
    (sldKnob[e_Scene6].getValue() < 1.0f) ? g.setColour(Coff) : g.setColour(Con); g.drawText("6 - Solo B",  370, 141, 150, 15, juce::Justification::centred, 0);
    (sldKnob[e_Scene7].getValue() < 1.0f) ? g.setColour(Coff) : g.setColour(Con); g.drawText("7 - Middle",  370, 177, 150, 15, juce::Justification::centred, 0);
    (sldKnob[e_Scene8].getValue() < 1.0f) ? g.setColour(Coff) : g.setColour(Con); g.drawText("8 - FX A",    370, 214, 150, 15, juce::Justification::centred, 0);
    (sldKnob[e_Scene9].getValue() < 1.0f) ? g.setColour(Coff) : g.setColour(Con); g.drawText("9 - FX B",    370, 249, 150, 15, juce::Justification::centred, 0);
    (sldKnob[e_Scene10].getValue() < 1.0f) ? g.setColour(Coff) : g.setColour(Con); g.drawText("10 - Outro", 370, 285, 150, 15, juce::Justification::centred, 0);

}

//R5.00 Show the intro SPLASH screen.
void MakoDist01AudioProcessorEditor::Paint_Splash(juce::Graphics& g)
{
    if (Splash_Show) g.drawImageAt(img_Panel_Splash, 116, 109);    
}

//R5.00 Paint a gradient background in the pedal area.
void MakoDist01AudioProcessorEditor::Paint_Back(juce::Graphics& g, juce::Colour col)
{
    //R4.00 Draw color Background, Dark Grey to color to Dark Grey.
    juce::ColourGradient ColGrad = juce::ColourGradient(juce::Colour(0xFF202020), 0.0f, 148.0f, juce::Colour(col), 0.0f, 199.0f, false);
    g.setGradientFill(ColGrad);
    g.fillRect(4, 148, 565, 51);
    ColGrad = juce::ColourGradient(juce::Colour(col), 0.0f, 199.0f, juce::Colour(0xFF101010), 0.0f, 306.0f, false);
    g.setGradientFill(ColGrad);
    g.fillRect(4, 199, 565, 107);
}

//R5.00 Paint a gradient background in the pedal area.
void MakoDist01AudioProcessorEditor::Paint_Back2(juce::Graphics& g, juce::Colour colTop, juce::Colour colBot)
{
    //R4.00 Draw color Background gradient top to bottom.
    g.setGradientFill(juce::ColourGradient(juce::Colour(colTop), 0, 148, juce::Colour(colBot), 0, 250, false));
    g.fillRect(4, 148, 565, 102);
}

//R5.02 Recessed gradient.
void MakoDist01AudioProcessorEditor::Paint_Back3(juce::Graphics& g, juce::Colour colTop, juce::Colour colBot)
{
    //R5.02 Draw recessed header.
    g.setGradientFill(juce::ColourGradient(juce::Colour(0, 0, 0), 0, 110, juce::Colour(colTop), 0, 150, false));
    g.fillRect(116, 110, 679, 41);

    //R5.02 Draw color Background gradient top to bottom.
    g.setGradientFill(juce::ColourGradient(juce::Colour(colTop), 0, 150, juce::Colour(colBot), 0, 333, false));
    g.fillRect(116, 150, 679, 183);
}

//R5.00 Draw the FREQ SWEEP test data.
void MakoDist01AudioProcessorEditor::Paint_FreqTest(juce::Graphics& g)
{
    if (makoProcessor.makoFreqTest != e_FToff) 
    {
        //R5.00 Draw the background image.
        g.drawImageAt(imgLogGraph, 116, 109);
        g.setColour(juce::Colour(0xFF80FFFF));
    }

    if (makoProcessor.makoFreqTest == e_FTdisplay) GUI_FreqTest_Draw(g);
}

//R5.00 Draw the IR Pulse FFT data.
void MakoDist01AudioProcessorEditor::Paint_IRPulse(juce::Graphics& g)
{
    //R5.00 Draw the Log Frequency Graph.
    g.drawImageAt(imgLogGraph, 116, 109);
    
    //R5.00 Draw the preCalc FFT data stored in path TraceA.
    g.setColour(juce::Colour(0xFF0080FF));
    g.strokePath(TraceA, juce::PathStrokeType(1.0f));

    //R5.00 Show the SAVE button.
    butSave_IRPulse.setVisible(true);    
}

//R5.00 Set all control sizes and locations here.
void MakoDist01AudioProcessorEditor::resized()
{
    // This is generally where you'll want to lay out the positions of any
    // subcomponents in your editor..
          
    //R1.00 Draw all of the defined KNOBS.
    for (int t = 0; t < e_Final; t++)
    {
        sldKnob[t].setBounds(Knob_Pos[t].x, Knob_Pos[t].y, Knob_Pos[t].sizex, Knob_Pos[t].sizey);
    }

    //R5.00 LABEL layouts.
    labHelp.setBounds (115, 319, 630, 18); //R5.00 Has to be 630 or Paste button will not work due to overlap.
    labdBInL.setBounds(220, 173, 60, 15);
    labdBInR.setBounds(220, 226, 60, 15);
    labdBInLGate.setBounds(285, 173, 10, 15);
    labdBInRGate.setBounds(285, 226, 10, 15);
    labdBOutL.setBounds(420, 180, 60, 15);
    labdBOutR.setBounds(420, 255, 60, 15);
    labError.setBounds(115, 250, 678, 18);
    labValue.setBounds(385, 115, 70, 18);
    labSuffix.setBounds(457, 115, 25, 18);
    labPedInd.setBounds(485, 115, 5, 18);
    labModInd.setBounds(510, 117, 5, 18);
    labTuner.setBounds(410, 91, 75, 18);
    labSampleRate.setBounds(15, 322, 85, 12);

    //R5.00 Main Panel Buttons (left side).
    butPresetLoad.setBounds(10, 60, 95, 18); 
    butPresetSave.setBounds(10, 85, 95, 18); 
    butAmp4x.setBounds(10, 120, 95, 18);     
    butFreqSweep.setBounds(10, 145, 95, 18); 
    butTuner.setBounds(10, 180, 45, 18);     
    butUIStyle.setBounds(60, 180, 45, 18);   
    butIRPulse.setBounds(10, 205, 45, 18);   
    butVUHide.setBounds(60, 205, 45, 18); 
    
    //R5.00 MIX 2 section layout.
    butMix2MuteP1.setBounds(305, 207, 40, 18);
    butMix2FullP1.setBounds(305, 227, 40, 18);
    butMix2MuteP2.setBounds(561, 207, 40, 18);
    butMix2FullP2.setBounds(561, 227, 40, 18);

    //R4.00 AMP section buttons.
    butGetDefIR.setBounds(550, 115, 55, 18);
    butResetEQ.setBounds(610, 115, 55, 18);    
    
    //R3.10 Added AMP and IR Database.
    butDefAmps.setBounds(10, 240, 95, 18);
    butDefIRs.setBounds(10, 265, 95, 18);    
    butPageUp.setBounds(560, 160, 65, 18);
    butPageDn.setBounds(560, 180, 65, 18);
    butDBase_Load.setBounds(560, 270, 65, 18);
    butDBase_Save.setBounds(560, 290, 65, 18);

    //R5.00 PEDAL/MOD layout.
    cbPedal[1].setBounds(230, 115, 140, 18);
    cbPedal[2].setBounds(230, 115, 140, 18);
    cbPedal[3].setBounds(230, 115, 140, 18);
    cbPedal[4].setBounds(230, 115, 140, 18);
    cbPedal[5].setBounds(230, 115, 140, 18);
    cbPedal[6].setBounds(230, 115, 140, 18);
    cbPedal[7].setBounds(230, 115, 140, 18);
    cbPedal[8].setBounds(230, 115, 140, 18);
    cbMod1.setBounds(365, 117, 140, 18);
    cbMod2.setBounds(365, 117, 140, 18);
    butCopy.setBounds(750, 295, 40, 18);
    butPaste.setBounds(750, 315, 40, 18);
    butPed_Default.setBounds(645, 115, 55, 18);
    butMod_Default.setBounds(645, 117, 55, 18);
    butDel_Default.setBounds(645, 120, 55, 18);
    butRev_Default.setBounds(645, 120, 55, 18);

    //R5.00 IR Pulse Save.
    butSave_IRPulse.setBounds(727, 112, 55, 18);

    //R5.00 IR Layout.
    butIRCalcL.setBounds(565, 177, 40, 18);
    butIRCalcR.setBounds(565, 207, 40, 18);

    //R5.00 COMBO BOX / LIST layouts.
    cbAmpList.setBounds(182, 115, 320, 18);
    cbIRLList.setBounds(210, 177, 320, 18);
    cbIRRList.setBounds(210, 207, 320, 18);

    //R3.00 Synth Controls. 
    butMoMo1_Load.setBounds(525, 120, 75, 18);
    butMoMo2_Load.setBounds(525, 120, 75, 18);
    butSammy1_Load.setBounds(525, 120, 75, 18);
    butSammy2_Load.setBounds(525, 120, 75, 18);
    butHarpy1_Load.setBounds(525, 120, 75, 18);
    butHarpy2_Load.setBounds(525, 120, 75, 18);
    
    //R5.00 REVERB layout.
    cbRevMode.setBounds(360, 120, 140, 18);

    //R1.00 Input VU
    labVU_In1.setBounds(35 + 111, 99, 8, 2);
    labVU_In2.setBounds(45 + 111, 99, 8, 2);
    labVU_In3.setBounds(55 + 111, 99, 8, 2);
    labVU_In4.setBounds(65 + 111, 99, 8, 2);
    labVU_In5.setBounds(75 + 111, 99, 8, 2);
    labVU_In6.setBounds(85 + 111, 99, 8, 2);

    //R1.00 Output VU
    labVU_Out1.setBounds(470 + 225, 99, 8, 2);
    labVU_Out2.setBounds(480 + 225, 99, 8, 2);
    labVU_Out3.setBounds(490 + 225, 99, 8, 2);
    labVU_Out4.setBounds(500 + 225, 99, 8, 2);
    labVU_Out5.setBounds(510 + 225, 99, 8, 2);
    labVU_Out6.setBounds(520 + 225, 99, 8, 2);
    
}


int MakoDist01AudioProcessorEditor::Num_Normalize(float V)
{
    //R1.00 Convert float 0.0-1.0 to 0 to 100 for display on editor. 
    int tV = V * 100;
    return tV;
}

void MakoDist01AudioProcessorEditor::FILE_DBase_Load(juce::String tFile)
{
    int Frev = 0;
    bool FileValid = false;
    juce::FileInputStream Input(tFile);
    {
        Input.setPosition(0);

        //R4.00 Get the file revision.
        auto b = Input.readNextLine();
        if (b == "MD2_SAVE_400") Frev = 400;

        //R4.00 If we have a valid file, read the data.
        if (Frev != 400)
           FileValid = false;
        else
        {
            b = Input.readNextLine();    //R4.00 Do not edit this file notice.

            //R4.00 Read in the Samples used for Synths. Ignore these values.
   
            b = Input.readNextLine(); //makoProcessor.Mod1_Type = FILE_ClipInt(b.getIntValue(), 0, 100);
            b = Input.readNextLine(); //makoProcessor.Mod2_Type = FILE_ClipInt(b.getIntValue(), 0, 100);
            b = Input.readNextLine(); //Syn_MoMo1_Path = "";
            b = Input.readNextLine(); //Syn_MoMo2_Path = "";
            b = Input.readNextLine(); //Syn_Sammy1_Path = "";
            b = Input.readNextLine(); //Syn_Sammy2_Path = "";
            b = Input.readNextLine(); //Syn_Harpy1_Path = "";
            b = Input.readNextLine(); //Syn_Harpy2_Path = "";

            //R4.00 Read in the AMPLIFIER DATABASE.
            if (399 < Frev)
            {
                b = Input.readNextLine();      //R4.00 AMP header.
                for (int t = 0; t < 200; t++)
                {
                    b = Input.readNextLine();
                    if (30 < t)
                    {
                        makoProcessor.DefAmp_Path[t] = b;
                        makoProcessor.DefAmp_File[t] = makoProcessor.DefAmp_Path[t].fromLastOccurrenceOf("\\", false, true);
                    }
                    
                    b = Input.readNextLine();
                    if (30 < t) makoProcessor.DefAmp_GainSetting[t] = FILE_ClipInt(b.getFloatValue(), 0, 2);
                    
                    b = Input.readNextLine();
                    if (30 < t)
                    {
                        makoProcessor.DefAmp_PreGain[t] = false;
                        if (FILE_ClipInt(b.getFloatValue(), 0, 1)) makoProcessor.DefAmp_PreGain[t] = true;
                    }
                }
                b = Input.readNextLine();
            }

            //R4.00 Read in the IR DATABASE.
            if (399 < Frev)
            {
                b = Input.readNextLine(); //R3.00 IR header.
                for (int t = 0; t < 200; t++)
                {
                    b = Input.readNextLine();
                    if (19 < t)
                    {
                        makoProcessor.DefIR_Path[t] = b;
                        makoProcessor.DefIR_File[t] = makoProcessor.DefIR_Path[t].fromLastOccurrenceOf("\\", false, true);
                    }
                }
                b = Input.readNextLine();
            }    
        }
    }   

}

void MakoDist01AudioProcessorEditor::FILE_DBase_Save(juce::String tFile)
{

    juce::FileOutputStream output(tFile);
    {
        //R4.00 Over write any data.
        output.setPosition(0);
        output.truncate();

        //R4.00 Mako IR PATHS file, version 0.
        output.writeText("MD2_SAVE_400\r\n", false, false, nullptr);
        output.writeText("DO NOT EDIT THIS FILE - Initial IR and WAVE file data that is not stored in VST data.\r\n", false, false, nullptr);

        //R4.00 Store the Samples used if any.
        output.writeText(std::to_string(makoProcessor.Mod1_Type) + "\r\n", false, false, nullptr);
        output.writeText(std::to_string(makoProcessor.Mod2_Type) + "\r\n", false, false, nullptr);
        output.writeText(makoProcessor.Syn_MoMo1_Path + "\r\n", false, false, nullptr);
        output.writeText(makoProcessor.Syn_MoMo2_Path + "\r\n", false, false, nullptr);
        output.writeText(makoProcessor.Syn_Sammy1_Path + "\r\n", false, false, nullptr);
        output.writeText(makoProcessor.Syn_Sammy2_Path + "\r\n", false, false, nullptr);
        output.writeText(makoProcessor.Syn_Harpy1_Path + "\r\n", false, false, nullptr);
        output.writeText(makoProcessor.Syn_Harpy2_Path + "\r\n", false, false, nullptr);

        //R4.00 Store Amplifier List.
        output.writeText(std::string("AMPLIFIER DATABASE") + "\r\n", false, false, nullptr);
        for (int t = 0; t < 200; t++)
        {
            output.writeText(makoProcessor.DefAmp_Path[t] + "\r\n", false, false, nullptr);
            output.writeText(std::to_string(makoProcessor.DefAmp_GainSetting[t]) + "\r\n", false, false, nullptr);
            output.writeText(std::to_string(makoProcessor.DefAmp_PreGain[t]) + "\r\n", false, false, nullptr);
        }
        output.writeText("\r\n", false, false, nullptr);

        //R4.00 Store Amplifier List.
        output.writeText(std::string("IR DATABASE") + "\r\n", false, false, nullptr);
        for (int t = 0; t < 200; t++)
        {
            output.writeText(makoProcessor.DefIR_Path[t] + "\r\n", false, false, nullptr);
        }
        output.writeText("\r\n", false, false, nullptr);
    }
}

void MakoDist01AudioProcessorEditor::MoMo1_Update()
{
    juce::File Fail;
    Fail = juce::File(makoProcessor.Syn_MoMo1_Path);

    if (Fail.existsAsFile())
        dlgFile = std::make_unique<juce::FileChooser>("Load Waveform sample (4800 samp max)", makoProcessor.Syn_MoMo1_Path, "*.wav");
    else
        dlgFile = std::make_unique<juce::FileChooser>("Load Waveform sample (4800 samp max)", juce::File{}, "*.wav");
    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    //R2.15 Left IR file.
    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
    {
        auto file = fc.getResult();
        if (file != juce::File{})
        {
            FILE_MoMo1_Load_Wave(file.getFullPathName());
        }
    });    
}

void MakoDist01AudioProcessorEditor::FILE_MoMo1_Load_Wave(juce::String tFile)
{
    float max = 0.0f;
    int maxIdx = 0;

    if (tFile == "") return;

    labHelp.setText("Loading: Opening WAVE file.", juce::dontSendNotification);

    //R2.18 Track the filename of this sample.
    makoProcessor.Syn_MoMo1_Path = tFile;
    makoProcessor.Syn_MoMo1_File = tFile.fromLastOccurrenceOf("\\", false, true);
    repaint();

    //R2.15 Setup JUCE variables to read the WAVE file.
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::File jFile = juce::File::File(tFile);
    formatManager.registerBasicFormats();
    auto fileBuffer = juce::AudioBuffer < float >::AudioBuffer();
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(jFile));

    //R2.15 Read the WAVE file.
    if (reader.get() != nullptr)
    {
        //auto duration = (float)reader->lengthInSamples / reader->sampleRate;              
        //if (duration < 1)

        auto SampCount = (float)reader->lengthInSamples;
        if ((SampCount < 4810))
        {
            fileBuffer.setSize((int)reader->numChannels, (int)reader->lengthInSamples);
            reader->read(&fileBuffer, 0, (int)reader->lengthInSamples, 0, true, false);

            //R2.15 Get the max val in case we need to normalize the IR down to 1.0 max.
            float tV;
            float VScale = 1.0f;
            for (int t = 0; t < SampCount; t++)
            {
                tV = fileBuffer.getSample(0, t);
                if (max < abs(tV))
                {
                    max = abs(tV);
                    maxIdx = t;
                }
            }

            //R2.17 Normalize volume.
            if (1.0f < max)  VScale = 1.0f / max;

            //R2.15 Store the WAVE file data into our Temporary IR buffer.
            for (int t = 0; t < SampCount; t++) makoProcessor.SYN_MoMo1[t] = VScale * fileBuffer.getSample(0, t);
            makoProcessor.SYN_MoMo1_Len = SampCount;

            labHelp.setText("Sample Loaded successfully.", juce::dontSendNotification);
            repaint();
        }
        else
        {
            //R2.15 Handle File size issues.
            labHelp.setText("ERROR:Invalid Sample (4800 samp max).", juce::dontSendNotification);
            repaint();
        }

    }
    else
    {
        //R2.18 No data found.
        labHelp.setText("ERROR:File not found.", juce::dontSendNotification);
        repaint();
    }
}

void MakoDist01AudioProcessorEditor::MoMo2_Update()
{
    juce::File Fail;
    Fail = juce::File(makoProcessor.Syn_MoMo2_Path);

    if (Fail.existsAsFile())
        dlgFile = std::make_unique<juce::FileChooser>("Load Waveform sample (4800 samp max)", makoProcessor.Syn_MoMo2_Path, "*.wav");
    else
        dlgFile = std::make_unique<juce::FileChooser>("Load Waveform sample (4800 samp max)", juce::File{}, "*.wav");
    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    //R2.15 Left IR file.
    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{})
            {
                FILE_MoMo2_Load_Wave(file.getFullPathName());
            }
        });
}

void MakoDist01AudioProcessorEditor::FILE_MoMo2_Load_Wave(juce::String tFile)
{
    float max = 0.0f;
    int maxIdx = 0;

    if (tFile == "") return;

    labHelp.setText("Loading: Opening WAVE file.", juce::dontSendNotification);

    //R2.18 Track the filename of this sample.
    makoProcessor.Syn_MoMo2_Path = tFile;
    makoProcessor.Syn_MoMo2_File = tFile.fromLastOccurrenceOf("\\", false, true);
    repaint();    

    //R2.15 Setup JUCE variables to read the WAVE file.
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::File jFile = juce::File::File(tFile);
    formatManager.registerBasicFormats();
    auto fileBuffer = juce::AudioBuffer < float >::AudioBuffer();
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(jFile));

    //R2.15 Read the WAVE file.
    if (reader.get() != nullptr)
    {
        //auto duration = (float)reader->lengthInSamples / reader->sampleRate;              
        //if (duration < 1)

        auto SampCount = (float)reader->lengthInSamples;
        if ((SampCount < 4810))
        {
            fileBuffer.setSize((int)reader->numChannels, (int)reader->lengthInSamples);
            reader->read(&fileBuffer, 0, (int)reader->lengthInSamples, 0, true, false);

            //R2.15 Get the max val in case we need to normalize the IR down to 1.0 max.
            float tV;
            float VScale = 1.0f;
            for (int t = 0; t < SampCount; t++)
            {
                tV = fileBuffer.getSample(0, t);
                if (max < abs(tV))
                {
                    max = abs(tV);
                    maxIdx = t;
                }
            }

            //R2.17 Normalize volume.
            if (1.0f < max)  VScale = 1.0f / max;

            //R2.15 Store the WAVE file data into our Temporary IR buffer.
            for (int t = 0; t < SampCount; t++) makoProcessor.SYN_MoMo2[t] = VScale * fileBuffer.getSample(0, t);
            makoProcessor.SYN_MoMo2_Len = SampCount;

            labHelp.setText("Sample Loaded successfully.", juce::dontSendNotification);
            repaint();
        }
        else
        {
            //R2.15 Handle File size issues.
            labHelp.setText("ERROR:Invalid Sample (4800 samp max).", juce::dontSendNotification);
            repaint();
        }

    }
    else
    {
        //R2.18 No data found.
        labHelp.setText("ERROR:File not found.", juce::dontSendNotification);
        repaint();
    }
}
void MakoDist01AudioProcessorEditor::Sammy1_Update()
{
    juce::File Fail;
    Fail = juce::File(makoProcessor.Syn_Sammy1_Path);

    if (Fail.existsAsFile())
        dlgFile = std::make_unique<juce::FileChooser>("Load Wave sample (1M samp max)", makoProcessor.Syn_Sammy1_Path, "*.wav");
    else
        dlgFile = std::make_unique<juce::FileChooser>("Load Wave sample (1M samp max)", juce::File{}, "*.wav");
    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    //R2.15 Left IR file.
    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
    {
        auto file = fc.getResult();
        if (file != juce::File{}) FILE_Sammy1_Load_Wave(file.getFullPathName());
    });
}

void MakoDist01AudioProcessorEditor::FILE_Sammy1_Load_Wave(juce::String tFile)
{
    float max = 0.0f;
    int maxIdx = 0;

    if (tFile == "") return;

    labHelp.setText("Loading: Opening WAVE file.", juce::dontSendNotification);
    
    //R2.18 Track the filename of this sample.
    makoProcessor.Syn_Sammy1_Path = tFile;
    makoProcessor.Syn_Sammy1_File = tFile.fromLastOccurrenceOf("\\", false, true);
    repaint();    

    //R2.15 Setup JUCE variables to read the WAVE file.
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::File jFile = juce::File::File(tFile);
    formatManager.registerBasicFormats();
    auto fileBuffer = juce::AudioBuffer < float >::AudioBuffer();
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(jFile));

    //R2.15 Read the WAVE file.
    if (reader.get() != nullptr)
    {
        //auto duration = (float)reader->lengthInSamples / reader->sampleRate;              
        //if (duration < 1)

        auto SampCount = (float)reader->lengthInSamples;
        if ((SampCount < 1000000))
        {
            fileBuffer.setSize((int)reader->numChannels, (int)reader->lengthInSamples);
            reader->read(&fileBuffer, 0, (int)reader->lengthInSamples, 0, true, false);

            //R2.15 Get the max val in case we need to normalize the IR down to 1.0 max.
            float tV;
            float VScale = 1.0f;
            for (int t = 0; t < SampCount; t++)
            {
                tV = fileBuffer.getSample(0, t);
                if (max < abs(tV))
                {
                    max = abs(tV);
                    maxIdx = t;
                }
            }

            //R2.17 Normalize volume.
            if (1.0f < max)  VScale = 1.0f / max;

            //R2.15 Store the WAVE file data into our Temporary IR buffer.
            for (int t = 0; t < SampCount; t++) makoProcessor.SYN_Sammy1[t] = VScale * fileBuffer.getSample(0, t);
            makoProcessor.SYN_Sammy1_Len = SampCount;

            labHelp.setText("Sample Loaded successfully.", juce::dontSendNotification);
            repaint();
        }
        else
        {
            //R2.15 Handle File size issues.
            labHelp.setText("ERROR:Invalid Sample (1M samp max).", juce::dontSendNotification);
            repaint();
        }
    }
    else
    {
        //R2.18 No data found.
        labHelp.setText("ERROR:File not found.", juce::dontSendNotification);
        repaint();
    }
}

void MakoDist01AudioProcessorEditor::Sammy2_Update()
{
    juce::File Fail;
    Fail = juce::File(makoProcessor.Syn_Sammy2_Path);

    if (Fail.existsAsFile())
        dlgFile = std::make_unique<juce::FileChooser>("Load Wave sample (1M samp max)", makoProcessor.Syn_Sammy2_Path, "*.wav");
    else
        dlgFile = std::make_unique<juce::FileChooser>("Load Wave sample (1M samp max)", juce::File{}, "*.wav");
    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    //R2.15 Left IR file.
    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{})
            {
                FILE_Sammy2_Load_Wave(file.getFullPathName());
            }
        });
}

void MakoDist01AudioProcessorEditor::FILE_Sammy2_Load_Wave(juce::String tFile)
{
    float max = 0.0f;
    int maxIdx = 0;

    if (tFile == "") return;

    labHelp.setText("Loading: Opening WAVE file.", juce::dontSendNotification);
    
    //R2.18 Track the filename of this sample.
    makoProcessor.Syn_Sammy2_Path = tFile;
    makoProcessor.Syn_Sammy2_File = tFile.fromLastOccurrenceOf("\\", false, true);
    repaint();
    

    //R2.15 Setup JUCE variables to read the WAVE file.
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::File jFile = juce::File::File(tFile);
    formatManager.registerBasicFormats();
    auto fileBuffer = juce::AudioBuffer < float >::AudioBuffer();
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(jFile));

    //R2.15 Read the WAVE file.
    if (reader.get() != nullptr)
    {
        //auto duration = (float)reader->lengthInSamples / reader->sampleRate;              
        //if (duration < 1)

        auto SampCount = (float)reader->lengthInSamples;
        if ((SampCount < 1000000))
        {
            fileBuffer.setSize((int)reader->numChannels, (int)reader->lengthInSamples);
            reader->read(&fileBuffer, 0, (int)reader->lengthInSamples, 0, true, false);

            //R2.15 Get the max val in case we need to normalize the IR down to 1.0 max.
            float tV;
            float VScale = 1.0f;
            for (int t = 0; t < SampCount; t++)
            {
                tV = fileBuffer.getSample(0, t);
                if (max < abs(tV))
                {
                    max = abs(tV);
                    maxIdx = t;
                }
            }

            //R2.17 Normalize volume.
            if (1.0f < max)  VScale = 1.0f / max;

            //R2.15 Store the WAVE file data into our Temporary IR buffer.
            for (int t = 0; t < SampCount; t++) makoProcessor.SYN_Sammy2[t] = VScale * fileBuffer.getSample(0, t);
            makoProcessor.SYN_Sammy2_Len = SampCount;

            labHelp.setText("Sample Loaded successfully.", juce::dontSendNotification);
            repaint();
        }
        else
        {
            //R2.15 Handle File size issues.
            labHelp.setText("ERROR:Invalid Sample (1M samp max).", juce::dontSendNotification);
            repaint();
        }
    }
    else
    {
        //R2.18 No data found.
        labHelp.setText("ERROR:File not found.", juce::dontSendNotification);
        repaint();
    }
}

void MakoDist01AudioProcessorEditor::Harpy1_Update()
{
    juce::File Fail;
    Fail = juce::File(makoProcessor.Syn_Harpy1_Path);

    if (Fail.existsAsFile())
        dlgFile = std::make_unique<juce::FileChooser>("Load Wave sample (1M samp max)", makoProcessor.Syn_Harpy1_Path, "*.wav");
    else
        dlgFile = std::make_unique<juce::FileChooser>("Load Wave sample (1M samp max)", juce::File{}, "*.wav");

    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    //R2.18 Load file.
    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{}) FILE_Harpy1_Load_Wave(file.getFullPathName());
        });
}

void MakoDist01AudioProcessorEditor::FILE_Harpy1_Load_Wave(juce::String tFile)
{
    float max = 0.0f;
    int maxIdx = 0;

    if (tFile == "") return;
    
    labHelp.setText("Loading: Opening WAVE file.", juce::dontSendNotification);
    
    //R2.18 Track the filename of this sample.
    makoProcessor.Syn_Harpy1_Path = tFile;
    makoProcessor.Syn_Harpy1_File = tFile.fromLastOccurrenceOf("\\", false, true);
    repaint();

    //R2.15 Setup JUCE variables to read the WAVE file.
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::File jFile = juce::File::File(tFile);
    formatManager.registerBasicFormats();
    auto fileBuffer = juce::AudioBuffer < float >::AudioBuffer();
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(jFile));

    //R2.15 Read the WAVE file.
    if (reader.get() != nullptr)
    {
        //auto duration = (float)reader->lengthInSamples / reader->sampleRate;              
        //if (duration < 1)

        auto SampCount = (float)reader->lengthInSamples;
        if ((SampCount < 1000000))
        {
            fileBuffer.setSize((int)reader->numChannels, (int)reader->lengthInSamples);
            reader->read(&fileBuffer, 0, (int)reader->lengthInSamples, 0, true, false);

            //R2.15 Get the max val in case we need to normalize the IR down to 1.0 max.
            float tV;
            float VScale = 1.0f;
            for (int t = 0; t < SampCount; t++)
            {
                tV = fileBuffer.getSample(0, t);
                if (max < abs(tV))
                {
                    max = abs(tV);
                    maxIdx = t;
                }
            }

            //R2.17 Normalize volume.
            if (1.0f < max)  VScale = 1.0f / max;

            //R2.15 Store the WAVE file data into our Temporary IR buffer.
            for (int t = 0; t < SampCount; t++) makoProcessor.SYN_Harpy1[t] = VScale * fileBuffer.getSample(0, t);
            makoProcessor.SYN_Harpy1_Len = SampCount;

            labHelp.setText("Sample Loaded successfully.", juce::dontSendNotification);
            repaint();
        }
        else
        {
            //R2.15 Handle File size issues.
            labHelp.setText("ERROR:Invalid Sample (1M samp max).", juce::dontSendNotification);
            repaint();
        }
    }
    else
    {
        //R2.18 No data found.
        labHelp.setText("ERROR:File not found.", juce::dontSendNotification);
        repaint();
    }
}

void MakoDist01AudioProcessorEditor::Harpy2_Update()
{
    juce::File Fail;
    Fail = juce::File(makoProcessor.Syn_Harpy2_Path);

    if (Fail.existsAsFile())
        dlgFile = std::make_unique<juce::FileChooser>("Load Wave sample (1M samp max)", makoProcessor.Syn_Harpy2_Path, "*.wav");
    else
        dlgFile = std::make_unique<juce::FileChooser>("Load Wave sample (1M samp max)", juce::File{}, "*.wav");
    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    //R2.15 Left IR file.
    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{}) FILE_Harpy2_Load_Wave(file.getFullPathName());
        });
}

void MakoDist01AudioProcessorEditor::FILE_Harpy2_Load_Wave(juce::String tFile)
{
    float max = 0.0f;
    int maxIdx = 0;

    if (tFile == "") return;

    labHelp.setText("Loading: Opening WAVE file.", juce::dontSendNotification);

    //R2.18 Track the filename of this sample.
    makoProcessor.Syn_Harpy2_Path = tFile;
    makoProcessor.Syn_Harpy2_File = tFile.fromLastOccurrenceOf("\\", false, true);
    repaint();
    
    //R2.15 Setup JUCE variables to read the WAVE file.
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::File jFile = juce::File::File(tFile);
    formatManager.registerBasicFormats();
    auto fileBuffer = juce::AudioBuffer < float >::AudioBuffer();
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(jFile));

    //R2.15 Read the WAVE file.
    if (reader.get() != nullptr)
    {
        //auto duration = (float)reader->lengthInSamples / reader->sampleRate;              
        //if (duration < 1)

        auto SampCount = (float)reader->lengthInSamples;
        if ((SampCount < 1000000))
        {
            fileBuffer.setSize((int)reader->numChannels, (int)reader->lengthInSamples);
            reader->read(&fileBuffer, 0, (int)reader->lengthInSamples, 0, true, false);

            //R2.15 Get the max val in case we need to normalize the IR down to 1.0 max.
            float tV;
            float VScale = 1.0f;
            for (int t = 0; t < SampCount; t++)
            {
                tV = fileBuffer.getSample(0, t);
                if (max < abs(tV))
                {
                    max = abs(tV);
                    maxIdx = t;
                }
            }

            //R2.17 Normalize volume.
            if (1.0f < max)  VScale = 1.0f / max;

            //R2.15 Store the WAVE file data into our Temporary IR buffer.
            for (int t = 0; t < SampCount; t++) makoProcessor.SYN_Harpy2[t] = VScale * fileBuffer.getSample(0, t);
            makoProcessor.SYN_Harpy2_Len = SampCount;

            labHelp.setText("Sample Loaded successfully.", juce::dontSendNotification);
            repaint();
        }
        else
        {
            //R2.15 Handle File size issues.
            labHelp.setText("ERROR:Invalid Sample (1M samp max).", juce::dontSendNotification);
            repaint();
        }
    }
    else
    {
        //R2.18 No data found.
        labHelp.setText("ERROR:File not found.", juce::dontSendNotification);
        repaint();
    }
}

void MakoDist01AudioProcessorEditor::buttonStateChanged(juce::Button* butt)
{
    //***************************************************************
    //R1.00 OPTION BUTTONS
    //***************************************************************
    //R1.00 Do not execute on mouseover.
    //auto buttstate = butt->getState();
    //if (buttstate == juce::Button::buttonOver) return;
    
    return;
}

//R5.00 Handle any buttons that are pressed.
void MakoDist01AudioProcessorEditor::buttonClicked(juce::Button* butt)
{
    //R4.00 We need to update settings in processor.
    makoProcessor.makoSettingsChanged += 1;
    makoProcessor.makoSettingsClearbuffers = 1;
    
    auto buttstate = butt->getState();

    if (butt == &butFreqSweep) { btn_Test_Freq(); return; } //R5.00 Freq Sweep test.
    if (editMode == EM_FreqTest) return;

    if (butt == &butUIStyle) { btn_UI_Style(); return; }     //R5.00 Toggle UI Knob scroll method.
    if (butt == &butVUHide) { btn_VU_Toggle(); return; }     //R5.00 Toggle VU meter operation.

    if (butt == &butPresetLoad) { btn_Preset_Load(); return; } //R5.00 
    if (butt == &butPresetSave) { btn_Preset_Save(); return; } //R5.00 
    if (butt == &butDBase_Load) { btn_DBase_Load(); return; } //R5.00 
    if (butt == &butDBase_Save) { btn_DBase_Save(); return; } //R5.00 

    if (butt == &butIRPulse) { btn_Test_IRPulse(); return; }           //R5.00 Toggle IR pulse On/Off.
    if (butt == &butSave_IRPulse) { btn_Test_IRPulse_Save(); return; } //R5.00 Save the IR Pulse data.

    //R5.00 **********************************************************************
    //R4.00 Added AMP database definition.
    //R5.00 **********************************************************************
    if (butt == &butDefAmps) { btn_DBase_Amps_Editing(); return; }
    if (butt == &butDefIRs) { btn_DBase_IRs_Editing(); return; }
    if (butt == &butPageUp) { btn_DBase_Edit_PgUp(); return; }
    if (butt == &butPageDn) { btn_DBase_Edit_PgDn(); return; }
         
    //R5.00 User selected the load the DEFAULT IR for this amp button.
    if (butt == &butGetDefIR)
    {
        int idx = cbAmpList.getSelectedId();
        cbIRLList.setSelectedId(idx);
    }

    //R5.00 Set all EQ values to default (.5f).
    if (butt == &butResetEQ)
    {
        sldKnob[e_AmpEQ1].setValue(.5f); sldKnob[e_AmpEQ2].setValue(.5f); sldKnob[e_AmpEQ3].setValue(.5f);
        sldKnob[e_AmpEQ4].setValue(.5f); sldKnob[e_AmpEQ5].setValue(.5f); sldKnob[e_AmpEQ6].setValue(.5f);
    }

    //R4.20 Toggle VU meter operation.
    if (butt == &butAmp4x)
    {
        labHelp.setText("4x OVERSAMPLING: Reduce aliasing. Increases CPU usage.", juce::dontSendNotification);
        if (makoProcessor.InputEQ_4xOS == 0)
            makoProcessor.InputEQ_4xOS = 1;
        else
            makoProcessor.InputEQ_4xOS = 0;
    }

    //R5.00 Tuner
    if (butt == &butTuner) btn_Tuner_Toggle();
   
    //R5.00 Handle apply DEFAULT settings button presses.
    if (butt == &butMod_Default) Default_Apply_Mod();   
    if (butt == &butDel_Default) Default_Apply_Delay();
    if (butt == &butRev_Default) Default_Apply_Reverb();
    if (butt == &butPed_Default) Default_Apply_Pedal();
    
    //R5.00 Handle the COPY/PASTE block button presses.
    if (butt == &butCopy) { btn_Pedal_Copy(); return; }   
    if (butt == &butPaste) { btn_Pedal_Paste(); return; }
    
    //R5.00 Handle the IR ALIGNMENT calculation button presses.
    if (butt == &butIRCalcL) { btn_IR_Calc_Left(); return; }  
    if (butt == &butIRCalcR) { btn_IR_Calc_Right(); return; }     

    //R5.00 Handle the middle mixer MIX2 button presses.
    if (butt == &butMix2MuteP1) { btn_Mix2_P1_Mute(); return; }
    if (butt == &butMix2MuteP2) { btn_Mix2_P2_Mute(); return; }
    if (butt == &butMix2FullP1) { btn_Mix2_P1_Full(); return; }
    if (butt == &butMix2FullP2) { btn_Mix2_P2_Full(); return; }
   
    //R4.00 Synth Pedal buttons.
    if (butt == &butMoMo1_Load) { MoMo1_Update(); return; }
    if (butt == &butMoMo2_Load) { MoMo2_Update(); return; }
    if (butt == &butSammy1_Load) { Sammy1_Update(); return; }
    if (butt == &butSammy2_Load) { Sammy2_Update(); return; }
    if (butt == &butHarpy1_Load) { Harpy1_Update(); return; }
    if (butt == &butHarpy2_Load) { Harpy2_Update(); return; }

}

//R5.00 Set the UI Knob scroll method.
void MakoDist01AudioProcessorEditor::UIStyle_Set(int SetStyle)
{
    if (SetStyle == 0)
    {
        for (int t = 0; t < KNOBCOUNT; t++)
        {
            if (sldKnob_LargeRotary[t]) sldKnob[t].setSliderStyle(juce::Slider::SliderStyle::RotaryVerticalDrag);
        }
    }
    else
    {
        for (int t = 0; t < KNOBCOUNT; t++)
        {
            if (sldKnob_LargeRotary[t]) sldKnob[t].setSliderStyle(juce::Slider::SliderStyle::Rotary);
        }
    }
}

//R2.23 Added VU clear function.
void MakoDist01AudioProcessorEditor::VU_Off()
{
    labVU_In1_On = false;
    labVU_In2_On = false;
    labVU_In3_On = false;
    labVU_In4_On = false;
    labVU_In5_On = false;
    labVU_In6_On = false;
    labVU_In1_On_Last = false;
    labVU_In2_On_Last = false;
    labVU_In3_On_Last = false;
    labVU_In4_On_Last = false;
    labVU_In5_On_Last = false;
    labVU_In6_On_Last = false;
    labVU_Out1_On = false;
    labVU_Out2_On = false;
    labVU_Out3_On = false;
    labVU_Out4_On = false;
    labVU_Out5_On = false;
    labVU_Out6_On = false;
    labVU_Out1_On_Last = false;
    labVU_Out2_On_Last = false;
    labVU_Out3_On_Last = false;
    labVU_Out4_On_Last = false;
    labVU_Out5_On_Last = false;
    labVU_Out6_On_Last = false;

    labVU_In1.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    labVU_In2.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    labVU_In3.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    labVU_In4.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    labVU_In5.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    labVU_In6.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    labVU_Out1.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    labVU_Out2.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    labVU_Out3.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    labVU_Out4.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    labVU_Out5.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    labVU_Out6.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
}


void MakoDist01AudioProcessorEditor::timerCallback()
{       
    //***************************************************************************************
    //R1.00 VU METERS
    //R1.00 They are not really needed for VST since DAW will have them.
    //R1.00 Good for debugging code changes since you can flag where clipping occurs.
    //***************************************************************************************
    
    //R2.10 Added STANDARD TUNER.
    if (makoProcessor.makoTune) labTuner.setText(makoProcessor.Tune_Disp1, juce::dontSendNotification);

    //R5.00 Debug.
    //labTuner.setText(std::to_string(makoProcessor.makoDBG_Float), juce::dontSendNotification);

    //R5.00 Process Block Timer.
    /*Block_Average = (Block_Average * .9f) + (makoProcessor.Process_Block_Timer * .1f);
    Block_Count++;
    if (9 < Block_Count)
    {
        Block_Count = 0;
        labHelp.setText(std::to_string(makoProcessor.Process_Block_Timer), juce::dontSendNotification);
    }*/

    //R2.00 PROC has updated the VALUE TREE, update our GUI vars.
    if (makoProcessor.makoEditorNeedsUpdated == 1)
    {
        makoProcessor.makoEditorNeedsUpdated = 0;
        Mako_UpdateVals(false);
        repaint(); 
    }
    
    //R2.22 Our HELP string has changed, update screen.
    if (ctrlHelp != ctrlHelpLast)
    {
        ctrlHelpLast = ctrlHelp;
        labHelp.setText(LangStringHelp[ctrlHelp], juce::dontSendNotification);
    }

    //R5.00 Handle Errors flagged in the processor.
    if (makoProcessor.mako_Error_Level)
    {
        makoProcessor.mako_Error_Level = 0;
        labHelp.setText(makoProcessor.mako_Error_String, juce::dontSendNotification);
    }

    //R2.10 This needs to be better. Dont need to redraw 30x a second.
    if (makoProcessor.makoFreqTest == e_FTcomplete) TIMER_FreqTestComplete();
   
    //R5.00 Doing an IR Pulse test, if the data is ready, store to a wave file.
    if (makoProcessor.makoIRPulse) FFT_TestComplete();
    
    //R5.00 Added sample rate label.
    if (makoProcessor.makoSampleRate != SampleRate) TIMER_UpdateSampleRate();
    
    //R1.00 INPUT VU Meter - not needed for Distortion modes, we are always clipping. 
    if (!makoProcessor.makoVUHide) TIMER_UpdateVUMeters();

    //R5.00 Update the PEDAL indicator light if necessary.
    if ((EM_Ped1 <= editMode) && (editMode <= EM_Ped8)) TIMER_UpdatePedalLight();
    
    //R5.00 Update the Modulation clipping indicator.
    if ((EM_Mod1 <= editMode) && (editMode <= EM_Mod2)) TIMER_UpdateModLight();

    //R5.00 Post the current input dB value after the noise gate.
    if (editMode == EM_Input) TIMER_UpdateInput();
    
    //R5.00 Post the current output dB value after the noise gate.
    if (editMode == EM_Output) TIMER_UpdateOutput();
    
    //R5.00 Reduce the Scene Button Colors.
    if (editMode == EM_Perform) TIMER_UpdateSceneButtons();
    
    //R1.00 Reset our CLIP flags. 
    makoProcessor.makoClipStage = 0;

}

//R5.00 Update the VU Meters. Track states to reduce redraw.
void MakoDist01AudioProcessorEditor::TIMER_UpdateVUMeters()
{
    //R1.00 Update our VU meter variables.
    if (1 < makoProcessor.makoClip_Display2)
        labVU_In1_On = true;
    else
        labVU_In1_On = false;
    if (20 < makoProcessor.makoClip_Display2)
        labVU_In2_On = true;
    else
        labVU_In2_On = false;
    if (40 < makoProcessor.makoClip_Display2)
        labVU_In3_On = true;
    else
        labVU_In3_On = false;
    if (60 < makoProcessor.makoClip_Display2)
        labVU_In4_On = true;
    else
        labVU_In4_On = false;
    if (80 < makoProcessor.makoClip_Display2)
        labVU_In5_On = true;
    else
        labVU_In5_On = false;
    if (95 < makoProcessor.makoClip_Display2)
        labVU_In6_On = true;
    else
        labVU_In6_On = false;

    //R1.00 If a VU segment has changed, update it. 
    //R1.00 This is faster than constantly updating the screen.
    if (labVU_In1_On != labVU_In1_On_Last)
    {
        labVU_In1_On_Last = labVU_In1_On;
        if (labVU_In1_On)
            labVU_In1.setColour(juce::Label::backgroundColourId, juce::Colour(colVUon));
        else
            labVU_In1.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
    if (labVU_In2_On != labVU_In2_On_Last)
    {
        labVU_In2_On_Last = labVU_In2_On;
        if (labVU_In2_On)
            labVU_In2.setColour(juce::Label::backgroundColourId, juce::Colour(colVUon));
        else
            labVU_In2.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
    if (labVU_In3_On != labVU_In3_On_Last)
    {
        labVU_In3_On_Last = labVU_In3_On;
        if (labVU_In3_On)
            labVU_In3.setColour(juce::Label::backgroundColourId, juce::Colour(colVUon));
        else
            labVU_In3.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
    if (labVU_In4_On != labVU_In4_On_Last)
    {
        labVU_In4_On_Last = labVU_In4_On;
        if (labVU_In4_On)
           labVU_In4.setColour(juce::Label::backgroundColourId, juce::Colour(colVUon));
        else
            labVU_In4.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
    if (labVU_In5_On != labVU_In5_On_Last)
    {
        labVU_In5_On_Last = labVU_In5_On;
        if (labVU_In5_On)
            labVU_In5.setColour(juce::Label::backgroundColourId, juce::Colour(colVUon));
        else
            labVU_In5.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
    if (labVU_In6_On != labVU_In6_On_Last)
    {
        labVU_In6_On_Last = labVU_In6_On;
        if (labVU_In6_On)
            labVU_In6.setColour(juce::Label::backgroundColourId, juce::Colour(0xFFFF0000));
        else
            labVU_In6.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
    

    //R1.00 OUTPUT VU METER
    //R1.00 Update our VU meter variables. 
    if (1 < makoProcessor.makoClip_Display)
        labVU_Out1_On = true;
    else
        labVU_Out1_On = false;
    if (20 < makoProcessor.makoClip_Display)
        labVU_Out2_On = true;
    else
        labVU_Out2_On = false;
    if (40 < makoProcessor.makoClip_Display)
        labVU_Out3_On = true;
    else
        labVU_Out3_On = false;
    if (60 < makoProcessor.makoClip_Display)
        labVU_Out4_On = true;
    else
        labVU_Out4_On = false;
    if (80 < makoProcessor.makoClip_Display)
        labVU_Out5_On = true;
    else
        labVU_Out5_On = false;
    if ((95 < makoProcessor.makoClip_Display) || (0 < makoProcessor.makoClipStage))
        labVU_Out6_On = true;
    else
        labVU_Out6_On = false;

    //R1.00 If a VU segment has changed, update it.
    //R1.00 This is faster than constantly updating the screen.
    if (labVU_Out1_On != labVU_Out1_On_Last)
    {
        labVU_Out1_On_Last = labVU_Out1_On;
        if (labVU_Out1_On)
            labVU_Out1.setColour(juce::Label::backgroundColourId, juce::Colour(colVUon));
        else
            labVU_Out1.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
    if (labVU_Out2_On != labVU_Out2_On_Last)
    {
        labVU_Out2_On_Last = labVU_Out2_On;
        if (labVU_Out2_On)
            labVU_Out2.setColour(juce::Label::backgroundColourId, juce::Colour(colVUon));
        else
            labVU_Out2.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
    if (labVU_Out3_On != labVU_Out3_On_Last)
    {
        labVU_Out3_On_Last = labVU_Out3_On;
        if (labVU_Out3_On)
            labVU_Out3.setColour(juce::Label::backgroundColourId, juce::Colour(colVUon));
        else
            labVU_Out3.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
    if (labVU_Out4_On != labVU_Out4_On_Last)
    {
        labVU_Out4_On_Last = labVU_Out4_On;
        if (labVU_Out4_On)
            labVU_Out4.setColour(juce::Label::backgroundColourId, juce::Colour(colVUon));
        else
            labVU_Out4.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
    if (labVU_Out5_On != labVU_Out5_On_Last)
    {
        labVU_Out5_On_Last = labVU_Out5_On;
        if (labVU_Out5_On)
            labVU_Out5.setColour(juce::Label::backgroundColourId, juce::Colour(colVUon));
        else
            labVU_Out5.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
    if (labVU_Out6_On != labVU_Out6_On_Last)
    {
        labVU_Out6_On_Last = labVU_Out6_On;
        if ((95 < makoProcessor.makoClip_Display) || (0 < makoProcessor.makoClipStage))
        {
            switch (makoProcessor.makoClipStage)
            {
                //R1.00 No clipping. 
            case 0: labVU_Out6.setColour(juce::Label::backgroundColourId, juce::Colour(colVUon)); break;
                //R1.00 PREAMP clipping. 
            case 1: labVU_Out6.setColour(juce::Label::backgroundColourId, juce::Colour(192, 192, 0)); break;
                //R1.00 Compressor clipping. 
            case 3: labVU_Out6.setColour(juce::Label::backgroundColourId, juce::Colour(192, 0, 192)); break;
                //R1.00 MASTER clipping. 
            default: labVU_Out6.setColour(juce::Label::backgroundColourId, juce::Colour(255, 0, 0)); break;
            }
        }
        else
            labVU_Out6.setColour(juce::Label::backgroundColourId, juce::Colour(colVUoff));
    }
}

//R5.00 Update the input GATE and input VU readings.
void MakoDist01AudioProcessorEditor::TIMER_UpdateInput()
{
    int tdB = int(juce::Decibels::gainToDecibels(makoProcessor.makoClip_Input[0]));
    if (tdB != labInput_Last[0])
    {
        labInput_Last[0] = tdB;
        labdBInL.setText(std::to_string(tdB) + " dB", juce::sendNotification);
    }
    makoProcessor.makoClip_Input[0] = 0.0f;

    tdB = int(juce::Decibels::gainToDecibels(makoProcessor.makoClip_Input[1]));
    if (tdB != labInput_Last[1])
    {
        labInput_Last[1] = tdB;
        labdBInR.setText(std::to_string(tdB) + " dB", juce::sendNotification);
    }
    makoProcessor.makoClip_Input[1] = 0.0f;

    if (makoProcessor.makoClip_InputGate[0])
    {
        labdBInLGate.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF00FF00));
        makoProcessor.makoClip_InputGate[0] = false;
    }
    else
        labdBInLGate.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));

    if (makoProcessor.makoClip_InputGate[1])
    {
        labdBInRGate.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF00FF00));
        makoProcessor.makoClip_InputGate[1] = false;
    }
    else
        labdBInRGate.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));

}

//R5.00 Update the Output VU readings.
void MakoDist01AudioProcessorEditor::TIMER_UpdateOutput()
{
    bool ReDraw = false;
    int tdB = int(juce::Decibels::gainToDecibels(makoProcessor.makoClip_Output[0]));
    if (tdB != labOutput_Last[0])
    {
        labOutput_Last[0] = tdB;
        labdBOutL.setText(std::to_string(tdB) + " dB", juce::sendNotification);
        ReDraw = true;
    }

    tdB = int(juce::Decibels::gainToDecibels(makoProcessor.makoClip_Output[1]));
    if (tdB != labOutput_Last[1])
    {
        labOutput_Last[1] = tdB;
        labdBOutR.setText(std::to_string(tdB) + " dB", juce::sendNotification);
        ReDraw = true;
    }

    //R5.00 If we do not need to redraw, clear the VU readings.
    if (ReDraw)
        repaint();
    else
    {
        makoProcessor.makoClip_Output[0] = 0.0f;
        makoProcessor.makoClip_Output[1] = 0.0f;
    }

}

//R5.00 Update the Pedal indicator lamp states.
void MakoDist01AudioProcessorEditor::TIMER_UpdatePedalLight()
{
    auto i = editMode - EM_Ped1 + 1;

    ////R5.00 Try to limit redraws. Does not work.
    //if (makoProcessor.Indicator[i] != makoProcessor.IndicatorLast[i])
    //{
    //    //R5.00 Reset the indicator flag.
    //    makoProcessor.IndicatorLast[i] = makoProcessor.Indicator[i];

        //R5.00 Display the indication.
        switch (makoProcessor.Indicator[i])
        {
        case 1:  labPedInd.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF00FF00)); break; //Triggered
        case 2:  labPedInd.setColour(juce::Label::backgroundColourId, juce::Colour(0xFFFF0000)); break; //Clipping
        default: labPedInd.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000)); break; //Off
        }

        //R5.00 Reset the indicator status to off.
        makoProcessor.Indicator[i] = 0;
    //}
}

void MakoDist01AudioProcessorEditor::TIMER_UpdateModLight()
{
    int i = 1;
    if (editMode == EM_Mod2) i = 2;

    ////R5.00 Try to limit redraws. Does not work.
    //if (makoProcessor.Indicator_Mod[i] != makoProcessor.IndicatorLast_Mod[i])
    //{
    //    //R5.00 Reset the indicator flag.
    //    makoProcessor.IndicatorLast_Mod[i] = makoProcessor.Indicator_Mod[i];

        //R5.00 Display the indication.
        switch (makoProcessor.Indicator_Mod[i])
        {
        case 1:  labModInd.setColour(juce::Label::backgroundColourId, juce::Colour(0xFFFF0000)); break; //Clipping        
        default: labModInd.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000)); break; //Off
        }

        //R5.00 Reset the indicator status to off.
        makoProcessor.Indicator_Mod[i] = 0;
    //}
}

//R5.00 Show the user the Freq Sweep has ended. 
void MakoDist01AudioProcessorEditor::TIMER_FreqTestComplete()
{
    makoProcessor.makoFreqTest = e_FTdisplay;
    labHelp.setColour(juce::Label::backgroundColourId, juce::Colour(0x00000000));
    labHelp.setText("Freq Test Complete.", juce::dontSendNotification);
    repaint();
}

//R5.00 Countdown Scene set animation counters.
void MakoDist01AudioProcessorEditor::TIMER_UpdateSceneButtons()
{
    bool ReDraw = false;

    //R5.00 loop thru the SCENE SET buttons.
    for (int t = 1; t < 11; t++)
    {
        //R5.00 If the animation countdown has not zeroed, decrement.
        if (Scene_SetOn[t])
        {
            Scene_SetOn[t]--;

            //R5.00 If the button animation is done, repaint.
            if (Scene_SetOn[t] < 1) ReDraw = true;
        }
    }

    if (ReDraw) repaint();
}



void MakoDist01AudioProcessorEditor::TIMER_UpdateSampleRate()
{
    SampleRate = makoProcessor.makoSampleRate;

    juce::String tRate = "44.1 kHz";
    if (SampleRate == 48000.0f)  tRate = "48 kHz";
    if (SampleRate == 96000.0f)  tRate = "96 kHz";
    if (SampleRate == 192000.0f)  tRate = "192 kHz";
    labSampleRate.setText(tRate, juce::dontSendNotification);
    if (SampleRate < 95000.0f)
        labSampleRate.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));
    else
    {
        labSampleRate.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF800000));
        labHelp.setText("Invalid Sample Rate. Please use 48kHz for best results.", juce::dontSendNotification);
    }
}

//R5.00 Clean up the IR Pulse test data when complete.
void MakoDist01AudioProcessorEditor::FFT_TestComplete()
{
    float max = -999.0f;
    float tScale = 1.0f;

    if (makoProcessor.makoIRPulse_Count < 2059) return;

    //R5.00 Turn off the Pulse test.
    makoProcessor.makoIRPulse = 0;

    //R5.00 Find the Max value in our sample data.
    for (int t = 0; t < 2060; t++)
    {
        if (max < abs(makoProcessor.makoIRPulse_Data[t])) max = abs(makoProcessor.makoIRPulse_Data[t]);
    }

    //R5.00 Normalize the samples to 1.0f max.
    if (0.0f < max) tScale = 1.0f / max;
    for (int t = 0; t < 2060; t++) makoProcessor.makoIRPulse_Data[t] = makoProcessor.makoIRPulse_Data[t] * tScale;

    FFT_Calc(makoProcessor.makoIRPulse_Data, trcIRPulse);
    FFT_CopyToTraceA(trcIRPulse);

    editMode = EM_IRPulse;
    repaint();
}

//R5.00 Calculate an FFT of the buffer data.
void MakoDist01AudioProcessorEditor::FFT_Calc(float* buffer, float* result)
{
    int Nsamples = 2048;
    float Nsamplesf = 2048.0f;
    float PI = 3.141592654f;
    float INVLOG10 = 1.0f / 2.302585f;
    float Xscale = 2048.0f / (Nsamples / 2.0f);
    float AScale = 0.00048828125; //1.0f / Nsamples;
    float Rsum;
    float Isum;
    float PI2;
    float R;
    float I;
    float C;

    //R1.10 Reduce our 2048 time data to 1024 freq data.
    for (int F = 0; F < (Nsamples / 2); F++)
    {
        //R1.10 FFT Sumation formula.
        //R1.10 Loop thru our data looking for a specific frequency.
        Rsum = 0.0f;
        Isum = 0.0f;
        PI2 = float(F) / Nsamplesf;
        PI2 = 2.0f * PI * (PI2);
        for (int K = 0; K < Nsamples; K++)
        {
            R = buffer[K] * cosf(PI2 * K);
            I = buffer[K] * sinf(PI2 * K);
            Rsum = Rsum + R;
            Isum = Isum + I;
        }

        //R1.10 Scale the magnitude.
        C = AScale * sqrt((Rsum * Rsum) + (Isum * Isum));

        //R1.10 Convert to dB.
        if (C == 0.0f) C = 0.0000001f;
        C = 20.0f * log10f(C);

        //R1.10 save.
        result[F] = C;
    }
}

//R5.00 Scale and copy the current FFT data to Screen Trace A.
void MakoDist01AudioProcessorEditor::FFT_CopyToTraceA(float* buffer)
{
    float max = -1000.0f;
    float Xfac = 637.0f / 3.0f;  //637 pixels / 3 decades (4.3-1.3).
    float Yfac = 151.0f / 50.0f; //151 pixels / 50 dB (134px-285px)
    float Yoff = 25.0f;
    float x;
    float y;
    float FreqBin = (makoProcessor.makoSampleRate / 2.0f) / 1024.0f;
    
    //R5.00 Clear the current graphics path.
    TraceA.clear();
    
    //R5.00 Create the first point.
    y = buffer[0] + Yoff;
    if (0 < y) y = 0; 
    if (y < -50.0f) y = -50.0f;
    y = 134 - (y * Yfac);
    x = 145;
    TraceA.startNewSubPath(x, y);

    //R5.00 Scale and draw the rest of the points.
    for (int t = 1; t < 1024; t++)
    {
        y = buffer[t] + Yoff;
        if (0 < y) y = 0;
        if (y < -50.0f) y = -50.0f;
        y = 134 - (y * Yfac);       //R1.00 Amplitude 0-50 dB.
        if (y < 134) y = 134;
        
        //R5.00 145=Xstart, Log(20)=1.301, Xfac scales Freq to screen coors.
        x = 145 + int((log10f(float(t) * FreqBin) - 1.30103f) * Xfac);
        if (782.0f < x) x = 782.0f;
        
        TraceA.lineTo(x, y);
    }

}

void MakoDist01AudioProcessorEditor::btn_DBase_Amps_Editing()
{
    //R4.00 If we are 1st editing, calculate the current page of edits.
    if (DefAmp_Page == 0)
    {
        int tI = cbAmpList.getSelectedId() - 1;
        if (tI < 0) tI = 0;
        DefAmp_Page = tI / 10;
    }
    editMode = EM_DefAmps;
    DefAmp_Editing = 1;    //R4.00 Flag we are editing the database.
    
    repaint();
}

void MakoDist01AudioProcessorEditor::btn_DBase_IRs_Editing()
{
    //R4.00 If we are 1st editing, calculate the current page of edits.
    if (DefIR_Page == 0)
    {
        int tI = cbIRLList.getSelectedId() - 1;
        if (tI < 0) tI = 0;
        DefIR_Page = tI / 10;
    }
    editMode = EM_DefIRs;
    DefAmp_Editing = 1;    //R4.00 Flag we are editing the database.
    repaint();
}

void MakoDist01AudioProcessorEditor::btn_DBase_Edit_PgUp()
{
    if (editMode == EM_DefAmps)
    {
        if (0 < DefAmp_Page) DefAmp_Page--;
    }
    if (editMode == EM_DefIRs)
    {
        if (0 < DefIR_Page) DefIR_Page--;
    }
    repaint();
}

void MakoDist01AudioProcessorEditor::btn_DBase_Edit_PgDn()
{
    if (editMode == EM_DefAmps)
    {
        if (DefAmp_Page < 19)  DefAmp_Page++;
    }
    if (editMode == EM_DefIRs)
    {
        if (DefIR_Page < 19) DefIR_Page++;
    }
    repaint();
}

void MakoDist01AudioProcessorEditor::btn_DBase_Load()
{
    dlgFile = std::make_unique<juce::FileChooser>("RBOX Database Backup", juce::File{}, "*.M2B");
    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    //R4.00 Store the selected file.
    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{})
            {
                FILE_DBase_Load(file.getFullPathName());
                DefAmp_Update = true;
            }
        });
}

void MakoDist01AudioProcessorEditor::btn_DBase_Save()
{
    dlgFile = std::make_unique<juce::FileChooser>("RBOX Database Backup", juce::File{}, "*.M2B");
    auto chooserFlags = juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles;

    //R4.00 Store the selected file.
    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{}) FILE_DBase_Save(file.getFullPathName());
        });

}

void MakoDist01AudioProcessorEditor::btn_IR_Calc_Left()
{
    if (makoProcessor.makoTempIRPeakLneg != makoProcessor.makoTempIRPeakRneg) sldKnob[e_IRLVol].setValue(-abs(sldKnob[e_IRLVol].getValue()));
    if (makoProcessor.makoTempIRPeakL < makoProcessor.makoTempIRPeakR)
        sldKnob[e_IRLSize].setValue(makoProcessor.makoTempIRPeakR - makoProcessor.makoTempIRPeakL);
    else
        sldKnob[e_IRLSize].setValue(-(makoProcessor.makoTempIRPeakL - makoProcessor.makoTempIRPeakR));
}

void MakoDist01AudioProcessorEditor::btn_IR_Calc_Right()
{    
    if (makoProcessor.makoTempIRPeakL < makoProcessor.makoTempIRPeakR)
        sldKnob[e_IRRSize].setValue(makoProcessor.makoTempIRPeakR - makoProcessor.makoTempIRPeakL);
    else
        sldKnob[e_IRRSize].setValue(-(makoProcessor.makoTempIRPeakL - makoProcessor.makoTempIRPeakR));
}

void MakoDist01AudioProcessorEditor::btn_Mix2_P1_Full()
{
    sldKnob[e_Mix2P1L].setValue(1.0f);
    sldKnob[e_Mix2P1R].setValue(1.0f);
    butMix2MuteP1.setToggleState(false, false);
    repaint();
}

void MakoDist01AudioProcessorEditor::btn_Mix2_P2_Full()
{
    sldKnob[e_Mix2P2L].setValue(1.0f);
    sldKnob[e_Mix2P2R].setValue(1.0f);
    butMix2MuteP2.setToggleState(false, false);
    repaint();
}

void MakoDist01AudioProcessorEditor::btn_Mix2_P1_Mute()
{
    if (butMix2MuteP1.getToggleState())
    {
        Mix2MuteVol1[0] = sldKnob[e_Mix2P1L].getValue();
        Mix2MuteVol1[1] = sldKnob[e_Mix2P1R].getValue();
        sldKnob[e_Mix2P1L].setValue(0.0f);
        sldKnob[e_Mix2P1R].setValue(0.0f);
    }
    else
    {
        sldKnob[e_Mix2P1L].setValue(Mix2MuteVol1[0]);
        sldKnob[e_Mix2P1R].setValue(Mix2MuteVol1[1]);
    }
    repaint();
}

void MakoDist01AudioProcessorEditor::btn_Mix2_P2_Mute()
{
    if (butMix2MuteP2.getToggleState())
    {
        Mix2MuteVol2[0] = sldKnob[e_Mix2P2L].getValue();
        Mix2MuteVol2[1] = sldKnob[e_Mix2P2R].getValue();
        sldKnob[e_Mix2P2L].setValue(0.0f);
        sldKnob[e_Mix2P2R].setValue(0.0f);
    }
    else
    {
        sldKnob[e_Mix2P2L].setValue(Mix2MuteVol2[0]);
        sldKnob[e_Mix2P2R].setValue(Mix2MuteVol2[1]);
    }
    repaint();
}

void MakoDist01AudioProcessorEditor::btn_Preset_Load()
{
    editMode = EM_Load; repaint();

    dlgFile = std::make_unique<juce::FileChooser>("Load RBOX preset file", juce::File{}, "*.rxp");
    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{})
            {
                //auto* reader = formatManager.createReaderFor(file);                 
                //if (reader != nullptr)
                FILE_Mako_Load(file.getFullPathName());
            }
            editMode = EM_None; repaint();
        });
}

void MakoDist01AudioProcessorEditor::btn_Preset_Save()
{
    editMode = EM_Save; repaint();

    dlgFile = std::make_unique<juce::FileChooser>("Save RBOX preset file", SetupPath_Current, "*.rxp");
    auto chooserFlags = juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles;

    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{}) FILE_Mako_Save(file.getFullPathName());
            editMode = EM_None; repaint();
        });
}

void MakoDist01AudioProcessorEditor::btn_Test_Freq()
{
    if (butFreqSweep.getToggleState())
    {
        editMode = EM_FreqTest;
        makoProcessor.makoFreqTest = e_FTrunning;
        labHelp.setColour(juce::Label::backgroundColourId, juce::Colour(0xFFC86A14));
        labHelp.setText("Testing . . .", juce::dontSendNotification);
        butAmp4x.setEnabled(false);
        butUIStyle.setEnabled(false);
        butVUHide.setEnabled(false);
        butTuner.setEnabled(false);
        butIRPulse.setEnabled(false);
        butPresetLoad.setEnabled(false);
        butPresetSave.setEnabled(false);
        butDefAmps.setEnabled(false);
        butDefIRs.setEnabled(false);
    }
    else
    {
        editMode = EM_None;
        makoProcessor.makoFreqTest = e_FToff;
        labHelp.setColour(juce::Label::backgroundColourId, juce::Colour(0x00000000));
        labHelp.setText("Ready.", juce::dontSendNotification);
        butAmp4x.setEnabled(true);
        butUIStyle.setEnabled(true);
        butVUHide.setEnabled(true);
        butTuner.setEnabled(true);
        butIRPulse.setEnabled(true);
        butPresetLoad.setEnabled(true);
        butPresetSave.setEnabled(true);
        butDefAmps.setEnabled(true);
        butDefIRs.setEnabled(true);
    }
    repaint();
}

void MakoDist01AudioProcessorEditor::btn_Test_IRPulse()
{
    labError.setVisible(false);
    labHelp.setText("IR PULSE: Send pulse so an IR can be EQ'ed and saved as 48k 24bit Wave file.", juce::dontSendNotification);
    if (makoProcessor.makoIRPulse == 0)
    {
        makoProcessor.makoIRPulse = 1;
        makoProcessor.makoTriggerIR[0] = false;
        makoProcessor.makoTriggerIR[1] = false;
    }
    else
        makoProcessor.makoIRPulse = 0;

}

void MakoDist01AudioProcessorEditor::btn_Test_IRPulse_Save()
{
    labError.setVisible(false);

    dlgFile = std::make_unique<juce::FileChooser>("Save the IR wave file", SetupPath_Current, "*.wav");
    auto chooserFlags = juce::FileBrowserComponent::saveMode | juce::FileBrowserComponent::canSelectFiles;

    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{}) FILE_WriteWave(file.getFullPathName());
            repaint();
        });
}

void MakoDist01AudioProcessorEditor::btn_Tuner_Toggle()
{
    if (makoProcessor.makoTune == 0)
    {
        //R4.00 Turn ON the cheesy tuner. 
        makoProcessor.makoTuneTestStart = false;
        makoProcessor.makoTune = true;
        labTuner.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF204080));
    }
    else
    {
        //R2.00 Turn OFF the cheesy tuner.
        makoProcessor.makoTuneTestStart = false;
        makoProcessor.makoTune = false;
        makoProcessor.makoTuneA1[0] = 0.0f;
        makoProcessor.makoTuneA1[1] = 0.0f;
        labTuner.setText(Program_Version, juce::dontSendNotification);
        labTuner.setColour(juce::Label::backgroundColourId, juce::Colour(0x00000000));
    }
    repaint();
}

void MakoDist01AudioProcessorEditor::btn_UI_Style()
{
    labHelp.setText("UI STYLE: Toggle the way Knob dragging works. Vertical or Rotary.", juce::dontSendNotification);
    if (makoProcessor.makoUIStyle == 1)
        makoProcessor.makoUIStyle = 0;
    else
        makoProcessor.makoUIStyle = 1;

    UIStyle_Set(makoProcessor.makoUIStyle);


    //Process Block Timer.
    //Random Speed Test block.
    //tanh .5=46mS, 1.0=42mS, 1.5=103mS, 5.5=103mS, 7.5=103mS, 10.5=32mS 
    //Mako .5=63mS, 1.0=63mS, 1.5= 63mS, 5.5= 57mS, 7.5= 57mS, 10.5=58mS
    //float tSample = 7.5f; 
    //float tS = 9.9f;
    //float Ans;
    //auto start = std::chrono::steady_clock::now();
    //for (long t = 0; t < 10000000; t++)
    //{
    //    Ans = tanhf(tS);
    //    //Ans = Mako_TanH(tS);        
    //}
    //auto end = std::chrono::steady_clock::now();
    //auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    //labHelp.setText(std::to_string(duration.count()), juce::dontSendNotification);

    
}

//R5.00 Approximated Hyper Tangent function. Was slower than tanhf().
float MakoDist01AudioProcessorEditor::Mako_TanH(float tSample)
{
    float tS;

    //METHOD 1 *************************************
    //R5.00 Get Absolute val and clip to 1.0f.
    //R5.00 Our math works best if the peak is 1/4 of normal.
    tS = abs(tSample * .25f);
    if (1.0f < tS)
        tS = 1.0f;
    else
        tS = (tS * 2.0f) - (tS * tS);

    //R5.00 Get the correct sign.
    if (tSample < 0.0f) tS = -tS;
    //if (signbit(tSample)) tS = -tS;
    
    //METHOD 2 *************************************
    //tS = 1.0f - expf(-(abs(tSample)));
    //if (tSample < 0.0f) tS = -tS;

    return tS;
}


void MakoDist01AudioProcessorEditor::btn_VU_Toggle()
{
    labHelp.setText("VU METER: Dont update VU meters to Reduce CPU usage.", juce::dontSendNotification);
    VU_Off();
    if (makoProcessor.makoVUHide == 0)
        makoProcessor.makoVUHide = 1;
    else
        makoProcessor.makoVUHide = 0;
}


void MakoDist01AudioProcessorEditor::btn_Pedal_Copy()
{
    if (editMode == EM_Ped1) ClipB_Copy(e_P1Mode, 1, 1);
    if (editMode == EM_Ped2) ClipB_Copy(e_P2Mode, 1, 2);
    if (editMode == EM_Ped3) ClipB_Copy(e_P3Mode, 1, 3);
    if (editMode == EM_Ped4) ClipB_Copy(e_P4Mode, 1, 4);
    if (editMode == EM_Ped5) ClipB_Copy(e_P5Mode, 1, 5);
    if (editMode == EM_Ped6) ClipB_Copy(e_P6Mode, 1, 6);
    if (editMode == EM_Ped7) ClipB_Copy(e_P7Mode, 1, 7);
    if (editMode == EM_Ped8) ClipB_Copy(e_P8Mode, 1, 8);
    if (editMode == EM_Mod1) ClipB_Copy(e_Mod1Type, 2, 1);
    if (editMode == EM_Mod2) ClipB_Copy(e_Mod2Type, 2, 2);
}

void MakoDist01AudioProcessorEditor::btn_Pedal_Paste()
{
    if (ClipB_Type == 1)
    {
        if (editMode == EM_Ped1) ClipB_Paste(e_P1Mode, 1);
        if (editMode == EM_Ped2) ClipB_Paste(e_P2Mode, 2);
        if (editMode == EM_Ped3) ClipB_Paste(e_P3Mode, 3);
        if (editMode == EM_Ped4) ClipB_Paste(e_P4Mode, 4);
        if (editMode == EM_Ped5) ClipB_Paste(e_P5Mode, 5);
        if (editMode == EM_Ped6) ClipB_Paste(e_P6Mode, 6);
        if (editMode == EM_Ped7) ClipB_Paste(e_P7Mode, 7);
        if (editMode == EM_Ped8) ClipB_Paste(e_P8Mode, 8);
    }
    if (ClipB_Type == 2)
    {
        if (editMode == EM_Mod1) ClipB_Paste(e_Mod1Type, 1);
        if (editMode == EM_Mod2) ClipB_Paste(e_Mod2Type, 2);
    }
}

//R5.00 Write the current Pulse Test Data to a file.
void MakoDist01AudioProcessorEditor::FILE_WriteWave(juce::String tFile)
{   
    juce::File file(tFile);
    juce::WavAudioFormat format;
    std::unique_ptr<juce::AudioFormatWriter> writer;
    bool FileValid = false;
    float max = -999.0f;
    float tScale = 1.0f;

    //R5.00 Delete the file if it exists.
    if (file.exists()) file.deleteFile();

    //R5.00 Create the file Writer.
    writer.reset(format.createWriterFor(new juce::FileOutputStream(file), 48000.0, 1, 24, {}, 0));

    //R5.00 Create an audio buffer to store the audio in temporarily.
    juce::AudioBuffer<float> buffer = juce::AudioBuffer<float>::AudioBuffer(1, 2060);

    //R5.00 Write our audio data into a temp buffer so it is the right type/format.
    auto* channelData = buffer.getWritePointer(0);
    for (int t = 0; t < 2060; t++)
    {   
        channelData[t] = makoProcessor.makoIRPulse_Data[t];
        if (max < abs(channelData[t])) max = abs(channelData[t]);
    }
    //R5.00 Normalize the audio to 1.0f max.
    if (0.0f < max) tScale = 1.0f / max;
    for (int t = 0; t < 2060; t++) channelData[t] = channelData[t] * tScale;
    
    //R5.00 Write our buffer data into the file.
    if (writer != nullptr)
        FileValid = writer->writeFromAudioSampleBuffer(buffer, 0, buffer.getNumSamples());

    //R5.00 Check for a locked file. 
    if (!FileValid) 
    {
        labError.setVisible(true);
        labError.setText(std::string("ERROR: Unable to write to the selected file. File may be locked by an app or read only."), juce::dontSendNotification);
    }

    //R5.00 Close the file? This causes a Juce Assert when errors occur above. 
    writer.reset();
    //writer.release();

    return;
}


void MakoDist01AudioProcessorEditor::PedExt_CalcSize(int idx)
{
    //R4.00 Create the end points of the extension rectangle.
    for (int t = 0; t < 11; t++)
    {
        if (PedExt[idx][t].Enabled)
        {
            PedExt[idx][t].x1 += 5;
            PedExt[idx][t].x2 = PedExt[idx][t].x1 + PedExt_Width;
            PedExt[idx][t].y2 = PedExt[idx][t].y1 + PedExt_Height;
        }
    }    
}

void MakoDist01AudioProcessorEditor::ModExt_CalcSize()
{
    ModExt[1][0].SldIndex = e_Mod1Rate;
    ModExt[1][1].SldIndex = e_Mod1Depth;
    ModExt[1][2].SldIndex = e_Mod1LP;
    ModExt[1][3].SldIndex = e_Mod1Mix;
    ModExt[1][4].SldIndex = e_Mod1Bal;
    ModExt[1][5].SldIndex = e_Mod1Vol;

    ModExt[2][0].SldIndex = e_Mod2Rate;
    ModExt[2][1].SldIndex = e_Mod2Depth;
    ModExt[2][2].SldIndex = e_Mod2LP;
    ModExt[2][3].SldIndex = e_Mod2Mix;
    ModExt[2][4].SldIndex = e_Mod2Bal;
    ModExt[2][5].SldIndex = e_Mod2Vol;

    ModExt[1][0].x1 = 220; ModExt[1][0].y1 = 269;  
    ModExt[1][1].x1 = 300; ModExt[1][1].y1 = 269;
    ModExt[1][2].x1 = 380; ModExt[1][2].y1 = 269;
    ModExt[1][3].x1 = 460; ModExt[1][3].y1 = 269;
    ModExt[1][4].x1 = 540; ModExt[1][4].y1 = 269;
    ModExt[1][5].x1 = 620; ModExt[1][5].y1 = 269;

    for (int t = 0; t < 7; t++)
    {
        ModExt[1][t].x1 += 5;
        ModExt[1][t].x2 = ModExt[1][t].x1 + ModExt_Width;
        ModExt[1][t].y2 = ModExt[1][t].y1 + ModExt_Height;
    }

    ModExt[2][0].x1 = 160; ModExt[2][0].y1 = 254;
    ModExt[2][1].x1 = 240; ModExt[2][1].y1 = 254;
    ModExt[2][2].x1 = 320; ModExt[2][2].y1 = 254;
    ModExt[2][3].x1 = 400; ModExt[2][3].y1 = 254;
    ModExt[2][4].x1 = 480; ModExt[2][4].y1 = 254;
    ModExt[2][5].x1 = 560; ModExt[2][5].y1 = 254;

    for (int t = 0; t < 7; t++)
    {
        ModExt[2][t].x1 += 5;
        ModExt[2][t].x2 = ModExt[2][t].x1 + ModExt_Width;
        ModExt[2][t].y2 = ModExt[2][t].y1 + ModExt_Height;
    }
    
}

void MakoDist01AudioProcessorEditor::Mako_UpdateVals(bool FlagProcessor)
{
    //R2.18 The editor is completely destroyed and rebuilt everytime you change VST selections. 
    //R2.18 Need to pull every variable from the processor since it stays running at all times.

    //R3.10 Rebuild lists after USER requested database reload has completed.
    if (makoProcessor.DefAmp_Reload == 2)
    {
        labHelp.setText("", juce::dontSendNotification); //R3.00 Clear any previous errors.
        DefAmp_UpdateList();
        DefIR_UpdateList();
        makoProcessor.DefAmp_Reload = 0;                 //R3.00 Reset the request variable.
    }
}


void MakoDist01AudioProcessorEditor::mouseUp(const juce::MouseEvent& e)
{
    //MOUSE_Down = 0;
    //Mouse_Drag.Active = false;    
}

void MakoDist01AudioProcessorEditor::mouseDrag(const juce::MouseEvent& e)
{
    return;   
}


void MakoDist01AudioProcessorEditor::mouseMove(const juce::MouseEvent& e)
{
    return;
}


void MakoDist01AudioProcessorEditor::mouseDown(const juce::MouseEvent& e)
{
    //R2.00 This gets called twice for every click??? 
    //R2.00 NEED a fix instead of this horrible hack.
    if (MOUSEHACK_IsDown)
    {
        MOUSEHACK_IsDown = false;
        return;
    }
    MOUSEHACK_IsDown = true;
    
    if (editMode == EM_FreqTest) return;

    //std::string tMess = "";
    
    int mButton = 2; if (e.mods.isLeftButtonDown()) mButton = 1;
    if (e.mods.isMiddleButtonDown()) mButton = 3;
    int posX = e.getPosition().x;
    int posY = e.getPosition().y;
    int tMode = editMode;

    MOUSE_Down = mButton;

    //R3.10 Check valid click.
    if (e.eventComponent->getBoundsInParent().getWidth() < 600) return;

    //R5.00 Check for presses in UPPER SIGNAL PATH area.
    if ((rcInput.y1 < posY) && (posY < rcInput.y2))
    {
        DBG_Int1 = 0;
        if ((rcInput.x1 < posX) && (posX < rcInput.x2))    Mouse_Check_Input(mButton); 
        if ((rcPedal1.x1 < posX) && (posX < rcPedal1.x2))  cbPedal_UpdateSelection(mButton, 1, EM_Ped1);
        if ((rcPedal2.x1 < posX) && (posX < rcPedal2.x2))  cbPedal_UpdateSelection(mButton, 2, EM_Ped2);
        if ((rcPedal3.x1 < posX) && (posX < rcPedal3.x2))  cbPedal_UpdateSelection(mButton, 3, EM_Ped3);
        if ((rcPedal7.x1 < posX) && (posX < rcPedal7.x2))  cbPedal_UpdateSelection(mButton, 7, EM_Ped7);
        if ((rcPedal8.x1 < posX) && (posX < rcPedal8.x2))  cbPedal_UpdateSelection(mButton, 8, EM_Ped8);
        
        //R2.00 Modulation locations.
        if ((rcMod1_2.x1 < posX) && (posX < rcMod1_2.x2))  Mouse_Check_Mod1(mButton, posX, posY, 2);
        if ((rcMod2_2.x1 < posX) && (posX < rcMod2_2.x2))  Mouse_Check_Mod2(mButton, posX, posY, 2);
        
        if ((rcAmp.x1 < posX) && (posX < rcAmp.x2))        Mouse_Check(mButton, EM_Amp, e_AmpEnabled);
        if ((rcIR.x1 < posX) && (posX < rcIR.x2))          Mouse_Check(mButton, EM_IR, e_IREnabled);
        
        if ((rcMix2.x1 < posX) && (posX < rcMix2.x2))      Mouse_Check_Mix2(mButton, 1);
        
        if ((rcDelay.x1 < posX) && (posX < rcDelay.x2))    Mouse_Check(mButton, EM_Delay, e_DelEnabled);
        if ((rcReverb.x1 < posX) && (posX < rcReverb.x2))  Mouse_Check(mButton, EM_Reverb, e_RevEnabled);
        if ((rcOutput.x1 < posX) && (posX < rcOutput.x2))  Mouse_Check_Output();
        
        if ((rcMod1_3.x1 < posX) && (posX < rcMod1_3.x2))  Mouse_Check_Mod1(mButton, posX, posY, 3);
        if ((rcMod2_3.x1 < posX) && (posX < rcMod2_3.x2))  Mouse_Check_Mod2(mButton, posX, posY, 3);
    
        repaint();
    }

    //R5.00 Check for presses in LOWER SIGNAL PATH area.
    if ((rcMod1_1.y1 < posY) && (posY < rcMod1_1.y2))
    {        
        if ((rcPedal4.x1 < posX) && (posX < rcPedal4.x2)) cbPedal_UpdateSelection(mButton, 4, EM_Ped4);
        if ((rcPedal5.x1 < posX) && (posX < rcPedal5.x2)) cbPedal_UpdateSelection(mButton, 5, EM_Ped5);
        if ((rcPedal6.x1 < posX) && (posX < rcPedal6.x2)) cbPedal_UpdateSelection(mButton, 6, EM_Ped6);

        if ((rcMix3.x1 < posX) && (posX < rcMix3.x2))      Mouse_Check_Mix2(mButton, 2);

        //R2.00 Modulation locations.
        if ((rcMod1_1.x1 < posX) && (posX < rcMod1_1.x2)) Mouse_Check_Mod1(mButton, posX, posY, 1);
        if ((rcMod2_1.x1 < posX) && (posX < rcMod2_1.x2)) Mouse_Check_Mod2(mButton, posX, posY, 1);
        if ((rcMod1_4.x1 < posX) && (posX < rcMod1_4.x2)) Mouse_Check_Mod1(mButton, posX, posY, 4);
        if ((rcMod2_4.x1 < posX) && (posX < rcMod2_4.x2)) Mouse_Check_Mod2(mButton, posX, posY, 4);
       
        repaint();
    }    

    //R5.00 Check for presses in LOWER SIGNAL PATH area.    
    if ((110 < posY) && (posY < 335))
    {
        switch (editMode)
        {
        case EM_Ped1: GUI_Mouse_Check_Pedal(mButton, posX, posY, 1); break;
        case EM_Ped2: GUI_Mouse_Check_Pedal(mButton, posX, posY, 2); break;
        case EM_Ped3: GUI_Mouse_Check_Pedal(mButton, posX, posY, 3); break;
        case EM_Ped4: GUI_Mouse_Check_Pedal(mButton, posX, posY, 4); break;
        case EM_Ped5: GUI_Mouse_Check_Pedal(mButton, posX, posY, 5); break;
        case EM_Ped6: GUI_Mouse_Check_Pedal(mButton, posX, posY, 6); break;
        case EM_Ped7: GUI_Mouse_Check_Pedal(mButton, posX, posY, 7); break;
        case EM_Ped8: GUI_Mouse_Check_Pedal(mButton, posX, posY, 8); break;
        case EM_Mod1: GUI_Mouse_Check_Mod(mButton, posX, posY, 1); break;
        case EM_Mod2: GUI_Mouse_Check_Mod(mButton, posX, posY, 2); break;
        case (EM_DefAmps): GUI_Mouse_Check_DefAmp(mButton, posX, posY); break;
        case (EM_DefIRs): GUI_Mouse_Check_DefIR(mButton, posX, posY); break;
        case (EM_Perform): GUI_Mouse_Check_Perform(mButton, posX, posY); break;
        }        
    }
    
    //R5.00 Check to see if user selected PERFORMANCE MODE.
    if ((rcPerform.y1 < posY) && (posY < rcPerform.y2))
    {
        if ((rcPerform.x1 < posX) && (posX < rcPerform.x2))
        {
            editMode = EM_Perform;
            repaint();
        }
    }

    //R5.00 Stop showing Splash screen once user is working.
    if (tMode != editMode) Splash_Show = false;

    //R5.00 User selected the LOGO. Show splash screen again.
    if ((rcLogo.x1 < posX) && (posX < rcLogo.x2))
    {
        if ((rcLogo.y1 < posY) && (posY < rcLogo.y2))
        {
            editMode = 0; Splash_Show = true;
        }
    }

}


void MakoDist01AudioProcessorEditor::GUI_Mouse_Check_Pedal(int mButton, int posX, int posY, int idx)
{
    int Mode = 0;
    int ctrl;
    float Val = 0;

    //R4.00 Did we click in the Y axis of our control? 0 Must exist and be enabled!
    if ((PedExt[idx][0].y1 < posY) && (posY < PedExt[idx][0].y2))
    {
        //R4.00 loop thru our controls to see which was clicked, if any.
        for (int t = 0; t < 11; t++)
        {
            if (PedExt[idx][t].Enabled) 
            {
                if ((PedExt[idx][t].x1 < posX) && (posX < PedExt[idx][t].x2))
                {
                    //R5.00 Start with right option (+) and work left to (D).
                    Mode = 3; //+
                    if (posX < (PedExt[idx][t].x1 + 40)) Mode = 2; //-
                    if (posX < (PedExt[idx][t].x1 + 20)) Mode = 1; //D
                }
            }

            //R5.00 User clicked the extension image.
            if (Mode)
            {
                ctrl = PedExt[idx][t].SldIndex;
                switch (Mode)
                {
                case 1: sldKnob[ctrl].setValue(PedExt[idx][t].Default); break;
                case 2:
                    if (mButton == 2) Val = *makoProcessor.Setting[ctrl] - .1f;
                    if (mButton == 1) Val = *makoProcessor.Setting[ctrl] - .01f;
                    if (Val < 0.0f) Val = 0.0f;
                    sldKnob[ctrl].setValue(Val); break;
                case 3:
                    if (mButton == 2) Val = *makoProcessor.Setting[ctrl] + .1f;
                    if (mButton == 1) Val = *makoProcessor.Setting[ctrl] + .01f;
                    if (1.0f < Val) Val = 1.0f;
                    sldKnob[ctrl].setValue(Val); break;
                case 4:
                    labHelp.setText(PedExtHelp[idx][t], juce::dontSendNotification); break;
                }

                t = 20;
            }
        }
    }

}

void MakoDist01AudioProcessorEditor::GUI_Mouse_Check_Mod(int mButton, int posX, int posY, int idx)
{
    int Mode = 0;
    int ctrl;
    float Val = 0;

    //R4.00 Did we click in the Y axis of our control? 0 Must exist and be enabled!
    if ((ModExt[idx][0].y1 < posY) && (posY < ModExt[idx][0].y2))
    {
        //R4.00 loop thru our controls to see which was clicked, if any.
        for (int t = 0; t < 11; t++)
        {
            if ((ModExt[idx][t].Enabled) && (ModExt[idx][t].x1 < posX) && (posX < ModExt[idx][t].x2))
            {
                //R5.00 Start with right option (+) and work left to (D).
                Mode = 3; //+
                if (posX < (ModExt[idx][t].x1 + 40)) Mode = 2;
                if (posX < (ModExt[idx][t].x1 + 20)) Mode = 1;
            }

            //R5.00 User clicked the extension image.
            if (Mode)
            {
                ctrl = ModExt[idx][t].SldIndex;
                switch (Mode)
                {
                case 1: 
                    sldKnob[ctrl].setValue(ModExt[idx][t].Default); break;                
                case 2:
                    if (mButton == 2) Val = *makoProcessor.Setting[ctrl] - .1f;
                    if (mButton == 1) Val = *makoProcessor.Setting[ctrl] - .01f;
                    if (Val < 0.0f) Val = 0.0f;
                    sldKnob[ctrl].setValue(Val); break;
                case 3:
                    if (mButton == 2) Val = *makoProcessor.Setting[ctrl] + .1f;
                    if (mButton == 1) Val = *makoProcessor.Setting[ctrl] + .01f;
                    if (1.0f < Val) Val = 1.0f;
                    sldKnob[ctrl].setValue(Val); break;
                case 4:
                    labHelp.setText(ModExtHelp[idx][t], juce::dontSendNotification); break;
                }

                t = 20;
            }
        }
    }

}

void MakoDist01AudioProcessorEditor::GUI_Mouse_Check_Perform(int mButton, int posX, int posY)
{
    bool hit = false;

    if ((136 < posY) && (posY < 305))
    {
        int tR = 1 + ((posY - 136) / 36.0f);

        //R5.00 Check if user has SET a new Performance Scene.
        if ((150 < posX) && (posX < 200))
        {
            switch (tR)
            {
            case 1: GUI_Mouse_Check_Perform_Click(2, e_Scene1, 1); hit = true; break;
            case 2: GUI_Mouse_Check_Perform_Click(2, e_Scene2, 2); hit = true; break;
            case 3: GUI_Mouse_Check_Perform_Click(2, e_Scene3, 3); hit = true; break;
            case 4: GUI_Mouse_Check_Perform_Click(2, e_Scene4, 4); hit = true; break;
            case 5: GUI_Mouse_Check_Perform_Click(2, e_Scene5, 5); hit = true; break;
            }
        }
        if ((530 < posX) && (posX < 580))
        {
            switch (tR)
            {
            case 1:GUI_Mouse_Check_Perform_Click(2, e_Scene6, 6); hit = true; break;
            case 2:GUI_Mouse_Check_Perform_Click(2, e_Scene7, 7); hit = true; break;
            case 3:GUI_Mouse_Check_Perform_Click(2, e_Scene8, 8); hit = true; break;
            case 4:GUI_Mouse_Check_Perform_Click(2, e_Scene9, 9); hit = true; break;
            case 5:GUI_Mouse_Check_Perform_Click(2, e_Scene10, 10); hit = true; break;
            }
        }

        //R5.00 Check if user selected a PERFORMANCE SCENE.
        if ((210 < posX) && (posX < 360))
        {
            switch (tR)
            {
            case 1: GUI_Mouse_Check_Perform_Click(1, e_Scene1, 1); hit = true; Scene_Active = 1; break;
            case 2: GUI_Mouse_Check_Perform_Click(1, e_Scene2, 2); hit = true; Scene_Active = 2; break;
            case 3: GUI_Mouse_Check_Perform_Click(1, e_Scene3, 3); hit = true; Scene_Active = 3; break;
            case 4: GUI_Mouse_Check_Perform_Click(1, e_Scene4, 4); hit = true; Scene_Active = 4; break;
            case 5: GUI_Mouse_Check_Perform_Click(1, e_Scene5, 5); hit = true; Scene_Active = 5; break;
            }
        }
        if ((370 < posX) && (posX < 520))
        {
            switch (tR)
            {
            case 1: GUI_Mouse_Check_Perform_Click(1, e_Scene6, 6); hit = true; Scene_Active = 6; break;
            case 2: GUI_Mouse_Check_Perform_Click(1, e_Scene7, 7); hit = true; Scene_Active = 7; break;
            case 3: GUI_Mouse_Check_Perform_Click(1, e_Scene8, 8); hit = true; Scene_Active = 8; break;
            case 4: GUI_Mouse_Check_Perform_Click(1, e_Scene9, 9); hit = true; Scene_Active = 9; break;
            case 5: GUI_Mouse_Check_Perform_Click(1, e_Scene10, 10); hit = true; Scene_Active = 10; break;
            }
        }

        //R5.00 Give user feedback that something was clicked.
        if (hit) labHelp.setText("Scene " + std::to_string(Scene_Active) + " change selected.", juce::sendNotification);
    }
}

//R5.00 Handle PEDAL CONTROL GROUP mode clicks.
void MakoDist01AudioProcessorEditor::GUI_Mouse_Check_Perform_Click(int SceneMode, int SceneID, int idx)
{
    int BitMask = 0;

    //R5.00 User has selected a scene/pedal group.
    if (SceneMode == 1)
    {
        BitMask = sldKnob[SceneID].getValue();

        (BitMask & 0x0001) ? sldKnob[e_P1Enabled].setValue(1.0f) : sldKnob[e_P1Enabled].setValue(0.0f);
        (BitMask & 0x0002) ? sldKnob[e_P2Enabled].setValue(1.0f) : sldKnob[e_P2Enabled].setValue(0.0f);
        (BitMask & 0x0004) ? sldKnob[e_P3Enabled].setValue(1.0f) : sldKnob[e_P3Enabled].setValue(0.0f);
        (BitMask & 0x0008) ? sldKnob[e_P4Enabled].setValue(1.0f) : sldKnob[e_P4Enabled].setValue(0.0f);
        (BitMask & 0x0010) ? sldKnob[e_P5Enabled].setValue(1.0f) : sldKnob[e_P5Enabled].setValue(0.0f);
        (BitMask & 0x0020) ? sldKnob[e_P6Enabled].setValue(1.0f) : sldKnob[e_P6Enabled].setValue(0.0f);
        (BitMask & 0x0040) ? sldKnob[e_P7Enabled].setValue(1.0f) : sldKnob[e_P7Enabled].setValue(0.0f);
        (BitMask & 0x0080) ? sldKnob[e_P8Enabled].setValue(1.0f) : sldKnob[e_P8Enabled].setValue(0.0f);
        (BitMask & 0x0100) ? sldKnob[e_Mod1Enabled].setValue(1.0f) : sldKnob[e_Mod1Enabled].setValue(0.0f);
        (BitMask & 0x0200) ? sldKnob[e_Mod2Enabled].setValue(1.0f) : sldKnob[e_Mod2Enabled].setValue(0.0f);
        (BitMask & 0x0400) ? sldKnob[e_DelEnabled].setValue(1.0f) : sldKnob[e_DelEnabled].setValue(0.0f);
        (BitMask & 0x0800) ? sldKnob[e_RevEnabled].setValue(1.0f) : sldKnob[e_RevEnabled].setValue(0.0f);
        (BitMask & 0x1000) ? sldKnob[e_InEnabled].setValue(1.0f) : sldKnob[e_InEnabled].setValue(0.0f);
        (BitMask & 0x2000) ? sldKnob[e_Mix2P1Enabled].setValue(1.0f) : sldKnob[e_Mix2P1Enabled].setValue(0.0f);
        (BitMask & 0x4000) ? sldKnob[e_Mix2P2Enabled].setValue(1.0f) : sldKnob[e_Mix2P2Enabled].setValue(0.0f);
    }

    //R5.00 Program the Scene using the current Pedal States.
    if (SceneMode == 2)
    {
        if (.5f < sldKnob[e_P1Enabled].getValue()) BitMask = BitMask | 0x0001;
        if (.5f < sldKnob[e_P2Enabled].getValue()) BitMask = BitMask | 0x0002;
        if (.5f < sldKnob[e_P3Enabled].getValue()) BitMask = BitMask | 0x0004;
        if (.5f < sldKnob[e_P4Enabled].getValue()) BitMask = BitMask | 0x0008;
        if (.5f < sldKnob[e_P5Enabled].getValue()) BitMask = BitMask | 0x0010;
        if (.5f < sldKnob[e_P6Enabled].getValue()) BitMask = BitMask | 0x0020;
        if (.5f < sldKnob[e_P7Enabled].getValue()) BitMask = BitMask | 0x0040;
        if (.5f < sldKnob[e_P8Enabled].getValue()) BitMask = BitMask | 0x0080;
        if (.5f < sldKnob[e_Mod1Enabled].getValue()) BitMask = BitMask | 0x0100;
        if (.5f < sldKnob[e_Mod2Enabled].getValue()) BitMask = BitMask | 0x0200;
        if (.5f < sldKnob[e_DelEnabled].getValue()) BitMask = BitMask | 0x0400;
        if (.5f < sldKnob[e_RevEnabled].getValue()) BitMask = BitMask | 0x0800;
        if (.5f < sldKnob[e_InEnabled].getValue()) BitMask = BitMask | 0x1000;
        if (.5f < sldKnob[e_Mix2P1Enabled].getValue()) BitMask = BitMask | 0x2000;
        if (.5f < sldKnob[e_Mix2P2Enabled].getValue()) BitMask = BitMask | 0x4000;

        Scene_SetOn[idx] = 5;

        sldKnob[SceneID].setValue(BitMask);
    }

    repaint();
}

//R5.00 Handle mouse clicks when editing AMP DEFINITION database.
void MakoDist01AudioProcessorEditor::GUI_Mouse_Check_DefAmp(int mButton, int posX, int posY)
{
    //R3.00 Calc index from the 10 (0-9) rows on screen.
    int Idx = (309 - posY) / 15;
    if (Idx < 0) Idx = 0;
    if (9 < Idx) Idx = 9;

    //R3.00 Offset row selection by PAGE value.
    Idx = (9 - Idx) + (DefAmp_Page * 10);

    //R3.00 Dont edit Amp 0 - 19.
    if (Idx < 20) return;

    //R4.00 We have clicked somewhere, so flag that we need to save edits.
    if ((140 < posX) && (posX < 550))
    {
        DefAmp_CurrentIdx = Idx;
        DefAmp_Update = true;
        DefAmp_Editing = 2;       //R3.00 Flag that we have unsaved database entries.
    }

    //R3.00 Set PreEQ and Amplifier Gain Range.
    if ((140 < posX) && (posX < 170)) makoProcessor.DefAmp_PreGain[Idx] = !makoProcessor.DefAmp_PreGain[Idx];
    if ((170 < posX) && (posX < 190)) makoProcessor.DefAmp_GainSetting[Idx] = 0;
    if ((190 < posX) && (posX < 210)) makoProcessor.DefAmp_GainSetting[Idx] = 1;
    if ((210 < posX) && (posX < 235)) makoProcessor.DefAmp_GainSetting[Idx] = 2;

    if ((235 < posX) && (posX < 555))
    {        
        //R3.00 ADD a file to the database. This calls an async func, list is updated there when it completes.
        if (mButton == 1) MAKO_Amp_UpdateDef();
        
        //R3.00 Delete a file from the database.
        if (mButton == 2)
        {
            makoProcessor.DefAmp_File[Idx] = "";
            makoProcessor.DefAmp_Path[Idx] = "";
            makoProcessor.DefAmp_GainSetting[Idx] = 0;            
        }        
    }    
    repaint();
}

//R5.00 Handle mouse clicks when editing SPEAKER IR DEFINITION database.
void MakoDist01AudioProcessorEditor::GUI_Mouse_Check_DefIR(int mButton, int posX, int posY)
{
    //R3.00 Calc index from the 10 (0-9) rows on screen.
    int Idx = (309 - posY) / 15;
    if (Idx < 0) Idx = 0;
    if (9 < Idx) Idx = 9;

    //R3.00 Offset row selection by PAGE value.
    Idx = (9 - Idx) + (DefIR_Page * 10);

    //R3.00 Dont edit IR 0 - 19.
    if (Idx < 20) return;

    if ((140 < posX) && (posX < 550))
    {
        DefIR_CurrentIdx = Idx;        
        DefIR_Update = true;
        DefAmp_Editing = 2;     //R3.00 Flag that we have unsaved database entries.
        
        //R3.00 ADD a file to the database. This calls an async func, list is updated there when it completes.
        if (mButton == 1) MAKO_IR_UpdateDef();

        //R3.00 Delete a file from the database.
        if (mButton == 2)
        {
            makoProcessor.DefIR_File[Idx] = "";
            makoProcessor.DefIR_Path[Idx] = "";            
            DefIR_UpdateList();
        }        
    }
    repaint();
}


void MakoDist01AudioProcessorEditor::MAKO_Amp_UpdateDef()
{
    juce::File Fail;
    Fail = juce::File(makoProcessor.Amp_Path);

    if (Fail.existsAsFile())
        dlgFile = std::make_unique<juce::FileChooser>("Load Amp Input EQ (1024 sample)", makoProcessor.Amp_Path, "*.wav");
    else
        dlgFile = std::make_unique<juce::FileChooser>("Load Amp Input EQ (1024 sample)", juce::File{}, "*.wav");
    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    //R2.23 Amp file.
    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{})
            {
                FILE_Mako_Amp_Load_Def(file.getFullPathName());
                //DefAmp_UpdateList(); 
            }
        });
}

void MakoDist01AudioProcessorEditor::FILE_Mako_Amp_Load_Def(juce::String tFile)
{
    //R3.00 
    makoProcessor.DefAmp_Path[DefAmp_CurrentIdx] = tFile;
    makoProcessor.DefAmp_File[DefAmp_CurrentIdx] = makoProcessor.DefAmp_Path[DefAmp_CurrentIdx].fromLastOccurrenceOf("\\", false, true);
    
    //R3.00 Update the Start directory when searching IRs. 
    makoProcessor.Amp_Path = tFile;
    makoProcessor.Amp_File = makoProcessor.Amp_Path.fromLastOccurrenceOf("\\", false, true);

    repaint();
}

//R2.23 Added for AMP IR loading.
void MakoDist01AudioProcessorEditor::FILE_Mako_Amp_Load_Wave(juce::String tFile)
{
    float max = 0.0f;
    int maxIdx = 0;
    int LIS = 0;

    //R2.23 Track the filename of this IR.
    makoProcessor.Amp_Path = tFile;
    makoProcessor.Amp_File = makoProcessor.Amp_Path.fromLastOccurrenceOf("\\", false, true);
    repaint();

    //R2.23 Setup JUCE variables to read the WAVE file.
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::File jFile = juce::File::File(tFile);
    formatManager.registerBasicFormats();
    auto fileBuffer = juce::AudioBuffer < float >::AudioBuffer();
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(jFile));

    //R2.23 Read the WAVE file.
    if (reader.get() != nullptr)
    {
        auto SampCount = (float)reader->lengthInSamples;
        if ((SampCount < 3000) && (reader->sampleRate < 50000))
        {
            fileBuffer.setSize((int)reader->numChannels, (int)reader->lengthInSamples);
            reader->read(&fileBuffer, 0, (int)reader->lengthInSamples, 0, true, false);

            LIS = (int)reader->lengthInSamples;
            if (1024 < LIS) LIS = 1024;           //R2.23 Limit to 1024 samples.

            //R2.23 Load data up to our end point, fill 0s after that.
            for (int t = 0; t < LIS; t++) makoProcessor.InputEQ_FromFile[t] = fileBuffer.getSample(0, t);
            for (int t = LIS; t < 1024; t++) makoProcessor.InputEQ_FromFile[t] = 0.0f;

            float Avg = 0.0f;
            for (int t = 0; t < 1024; t++) Avg += abs(makoProcessor.InputEQ_FromFile[t]);
            labHelp.setText("Amp IR loaded (avg " + std::to_string(int(Avg)) + ").", juce::dontSendNotification);
            makoProcessor.InputEQ_VOffset = Avg;

            //R3.00 Tell proc we have a new amp.
            makoProcessor.makoSettingsChanged += 1;  //R2.23 Flag processor we need to update values
        }
        else
        {
            //R3.00 Handle File size issues.
            labHelp.setText(std::string("ERROR:Invalid Amp file (") + std::to_string(int(makoProcessor.Amp_Chan)) + std::string(") (1024 samples~22mS@48kHz)."), juce::dontSendNotification);
            repaint();
        }
    }
    else
    {
        //R3.00 Handle File errors.
        labHelp.setText(std::string("ERROR: Selected amp (") + std::to_string(int(makoProcessor.Amp_Chan)) + std::string(") file missing or invalid."), juce::dontSendNotification);
        repaint();
    }
}


void MakoDist01AudioProcessorEditor::cbMod1Changed()
{
    Mod1_UpdateControls();
    
    //R4.00 Flag processor we need to update values. 
    makoProcessor.SettingRqd[e_Mod1Type] = true;
    makoProcessor.makoSettingsChanged += 1;  

    repaint();
}

void MakoDist01AudioProcessorEditor::Mod1_UpdateControls()
{
    int Sel = cbMod1.getSelectedId();
    int MType = Sel - 1;

    //R5.00 We are tracking this parameter with a knob.
    sldKnob[e_Mod1Type].setValue(Sel, juce::sendNotification);

    butMoMo1_Load.setVisible(false);
    butSammy1_Load.setVisible(false);
    butHarpy1_Load.setVisible(false);

    if (editMode == EM_Mod1)
    {
        switch (MType)
        {
        case 13: butMoMo1_Load.setVisible(true); break;
        case 14: butSammy1_Load.setVisible(true); break;
        case 15: butHarpy1_Load.setVisible(true); break;
        }
    }

    if ((0 < (Sel - 1)) && (editMode == EM_Mod1))
    {
        sldKnob[e_Mod1LP].setVisible(true);
        sldKnob[e_Mod1Rate].setVisible(true);
        sldKnob[e_Mod1Depth].setVisible(true);
        sldKnob[e_Mod1Mix].setVisible(true);
        sldKnob[e_Mod1Bal].setVisible(true);
        sldKnob[e_Mod1Vol].setVisible(true);
    }
    else
    {
        sldKnob[e_Mod1LP].setVisible(false);
        sldKnob[e_Mod1Rate].setVisible(false);
        sldKnob[e_Mod1Depth].setVisible(false);
        sldKnob[e_Mod1Mix].setVisible(false);
        sldKnob[e_Mod1Bal].setVisible(false);
        sldKnob[e_Mod1Vol].setVisible(false);
    }

    //R4.00 Reset the Mod Extension image flags.
    if (MType)
       for (int t = 0; t < 7; t++) ModExt[1][t].Enabled = true;
    else
        for (int t = 0; t < 7; t++) ModExt[1][t].Enabled = false;

    //R4.00 modify defaults based on Mod Type.
    switch (MType)
    {
    case 0: sldKnob[e_Mod1Enabled].setValue(0.0); break; //R5.00 Nothing.
    case 1: break;  //R4.00 Chorus         
    case 2: //R4.00 TREMOLO
        sldKnob[e_Mod1LP].setVisible(false); 
        ModExt[1][2].Enabled = false;
        break;
    case 3: break;  //R4.00 ModFilter        
    case 4: break;  //R4.00 PHASER                
    case 5: break;  //R4.00 AUTOWAH
    case 6: break;  //R4.00 OctaWaver    
    case 7: break;  //R4.00 ORGANA        
    case 8: break;  //R4.0 Flange
    case 9: break;  //R4.00 Fiffy        
    case 10: break; //R5.00 UniChorus        
    case 11: break; //R4.00 WIDE LOAD                
    case 12: //R4.00 MoPho Synth
        sldKnob[e_Mod1Depth].setVisible(false); 
        ModExt[1][1].Enabled = false;
        break;
    case 13: //R4.00 MoMo Synth
        sldKnob[e_Mod1Depth].setVisible(false); 
        ModExt[1][1].Enabled = false;
        break;
    case 14: break;  //R4.00 Sammy Synth        
    case 15: //R4.00 Harpy Synth
        sldKnob[e_Mod1Rate].setVisible(false);  
        ModExt[1][0].Enabled = false;
        break;
    case 16: break;  //R4.00 Rotobox TremoFilter                
    case 17: //R5.00 Mini Echo
    case 18: //R5.00 Mini Verb
    case 19: //R5.00 Ambience A.
    case 20: //R5.00 Ambience B.
        break;
    case 21: break; //R5.00 Mod Filter B AutoWahB.                
    case 22: //R5.00 Mod Filter C AutoWahC
        sldKnob[e_Mod1Depth].setVisible(false);
        sldKnob[e_Mod1LP].setVisible(false);
        ModExt[1][1].Enabled = false;
        ModExt[1][2].Enabled = false;
        break;
    case 23: break;  //R5.00 Video Game
    case 24: break;  //R4.00 Double Chorus         

    }

    //R4.00 Dont show titles if not enabled.
    if (MType)
    {
        sldKnob[e_Mod1Rate].setTitle("Rate (1)");
        sldKnob[e_Mod1Depth].setTitle("Depth (2)");
        sldKnob[e_Mod1LP].setTitle("Tone (3)");
        sldKnob[e_Mod1Mix].setTitle("Mix (4)");
        sldKnob[e_Mod1Bal].setTitle("Bal");
        sldKnob[e_Mod1Vol].setTitle("Vol");
    }
    else
    {        
        sldKnob[e_Mod1Rate].setTitle("");
        sldKnob[e_Mod1Depth].setTitle("");
        sldKnob[e_Mod1LP].setTitle("");
        sldKnob[e_Mod1Mix].setTitle("");
        sldKnob[e_Mod1Bal].setTitle("");
        sldKnob[e_Mod1Vol].setTitle("");
    }

    switch (MType)
    {
    case 1: //Chorus
        Mod_Setup(1, .2f, .2f, 1.0f, .5f, .5f, .5f);        
        break;
    case 2: //TREMOLO
        Mod_Setup(1, .4f, .1f, .0f, .5f, .5f, .5f);
        sldKnob[e_Mod1LP].setTitle("");
        break;
    case 3: //MOD FILTER A
        Mod_Setup(1, .25f, .5f, .1f, 1.0f, .5f, .5f);
        sldKnob[e_Mod1Depth].setTitle("Range (2)");
        sldKnob[e_Mod1LP].setTitle("F Start (3)");
        break;
    case 4: //PHASER        
        Mod_Setup(1, .1f, .5f, .2f, 1.0f, .5f, .5f);
        sldKnob[e_Mod1LP].setTitle("F Start (3)");
        break;
    case 5: //AUTO WAH
        Mod_Setup(1, .1f, .6f, .5f, 1.0f, .5f, .5f);
        sldKnob[e_Mod1Rate].setTitle("Wah Q (1)");
        sldKnob[e_Mod1Depth].setTitle("Range (2)");
        sldKnob[e_Mod1LP].setTitle("F Start (3)");
        break;
    case 6: //OCTAWAVER
        Mod_Setup(1, .3f, .5f, .1f, .35f, .5f, .5f);        
        sldKnob[e_Mod1Depth].setTitle("Width (2)");
        break;
    case 7: //ORGANA
        Mod_Setup(1, .4f, 1.0f, 1.0f, .5f, .5f, .5f);
        sldKnob[e_Mod1Depth].setTitle("Width (2)");
        break;
    case 8: //FLANGER
        sldKnob[e_Mod1LP].setTitle("Regen (3)");
        Mod_Setup(1, .2f, .3f, .3f, .6f, .5f, .7f);        
        break;
    case 9: //FIFFY
        Mod_Setup(1, .3f, .5f, .1f, .35f, .5f, .5f);
        sldKnob[e_Mod1Depth].setTitle("Width (2)");        
        break;
    case 10: //R5.00 UNICHORUS
        Mod_Setup(1, .2f, .3f, 1.0f, .5f, .5f, .5f);
        break;
    case 11: //WIDE LOAD
        Mod_Setup(1, .6f, .3f, 1.0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod1Rate].setTitle("Freq Off (1)");
        sldKnob[e_Mod1Depth].setTitle("Del Off (2)");
        break;
    case 12: //MOPHO
        Mod_Setup(1, .1f, .0f, .0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod1Rate].setTitle("Gliss (1)");
        sldKnob[e_Mod1Depth].setTitle("");
        sldKnob[e_Mod1LP].setTitle("Voice (3)");        
        break;
    case 13: //MOMO
        Mod_Setup(1, .1f, .0f, .0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod1Rate].setTitle("Gliss (1)");
        sldKnob[e_Mod1Depth].setTitle("");
        break;
    case 14: //SAMMY
        Mod_Setup(1, .1f, .25f, 1.0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod1Rate].setTitle("Gliss (1)");
        sldKnob[e_Mod1Depth].setTitle("Sense (2)");
        break; 
    case 15: //HARP
        Mod_Setup(1, .1f, .0f, .0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod1Rate].setTitle("");
        sldKnob[e_Mod1Depth].setTitle("Decay (2)");
        break;
    case 16: //ROTOBOX
        Mod_Setup(1, .4f, .2f, .4f, .6f, .5f, .5f);
        sldKnob[e_Mod1LP].setTitle("Drive");
        break;
    case 17: //R5.00 MINI ECHO
        Mod_Setup(1, 1.0f, .7f, .7f, .3f, .5f, .5f);
        sldKnob[e_Mod1Rate].setTitle("Offset (1)");
        sldKnob[e_Mod1Depth].setTitle("Time (2)");
        sldKnob[e_Mod1LP].setTitle("Repeat (3)");
        break;
    case 18: //R5.00 MINI VERB 
    case 19: //R5.00 AMBIENCE A
    case 20: //R5.00 AMBIENCE B
        if (MType == 18) Mod_Setup(1, .9f, .4f, .2f, .3f, .5f, .5f);
        if (MType == 19) Mod_Setup(1, .6f, .7f, .7f, .3f, .5f, .6f);
        if (MType == 20) Mod_Setup(1, .7f, .7f, .7f, .7f, .5f, .6f);        
        sldKnob[e_Mod1Rate].setTitle("Repeat (1)");
        sldKnob[e_Mod1Depth].setTitle("Time (2)");
        sldKnob[e_Mod1LP].setTitle("Tone (3)");
        break;
    case 21: //R5.00 MOD FILTER B AutoWahB
        Mod_Setup(1, .2f, 1.0f, 1.0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod1Depth].setTitle("Depth (2)");
        sldKnob[e_Mod1LP].setTitle("Width");        
        break;
    case 22: //R5.00 MOD FILTER C AutoWahC
        Mod_Setup(1, .2f, 1.0f, 1.0f, 1.0f, .5f, .5f);           
        sldKnob[e_Mod1Depth].setTitle("");
        sldKnob[e_Mod1LP].setTitle("");        
        break;
    case 23: //R5.00 Video Game
        Mod_Setup(1, .6f, .65f, .1f, .5f, .5f, .5f);
        sldKnob[e_Mod1Depth].setTitle("Seq (2)");
        break;
    case 24: //R5.00 Double Chorus
        Mod_Setup(1, .2f, .2f, .1f, .5f, .5f, .45f);
        sldKnob[e_Mod1LP].setTitle("Rate 2 (3)");
        break;

    }

    HelpString[e_Mod1Enabled + 1] = &ModKnobHelp[MType].Help[0];
    HelpString[e_Mod1Enabled + 2] = &ModKnobHelp[MType].Help[1];
    HelpString[e_Mod1Enabled + 3] = &ModKnobHelp[MType].Help[2];
    HelpString[e_Mod1Enabled + 4] = &ModKnobHelp[MType].Help[3];
    HelpString[e_Mod1Enabled + 5] = &ModKnobHelp[MType].Help[4];
    HelpString[e_Mod1Enabled + 6] = &ModKnobHelp[MType].Help[5];
}


void MakoDist01AudioProcessorEditor::cbMod2Changed()
{
    Mod2_UpdateControls();

    //R3.10 Flag processor we need to update values. 
    makoProcessor.SettingRqd[e_Mod2Type] = true;
    makoProcessor.makoSettingsChanged += 1;     

    repaint();
}

void MakoDist01AudioProcessorEditor::Mod2_UpdateControls()
{
    int Sel = cbMod2.getSelectedId();
    int MType = Sel - 1;

    //R5.00 We are tracking this parameter with a knob.
    sldKnob[e_Mod2Type].setValue(Sel, juce::sendNotification);

    butMoMo2_Load.setVisible(false);
    butSammy2_Load.setVisible(false);
    butHarpy2_Load.setVisible(false);

    if (editMode == EM_Mod2)
    {
        switch (MType)
        {
        case 13: butMoMo2_Load.setVisible(true); break;
        case 14: butSammy2_Load.setVisible(true); break;
        case 15: butHarpy2_Load.setVisible(true); break;
        }
    }

    if (MType && (editMode == EM_Mod2))
    {
        sldKnob[e_Mod2LP].setVisible(true);
        sldKnob[e_Mod2Rate].setVisible(true);
        sldKnob[e_Mod2Depth].setVisible(true);
        sldKnob[e_Mod2Mix].setVisible(true);
        sldKnob[e_Mod2Bal].setVisible(true);
        sldKnob[e_Mod2Vol].setVisible(true);
    }
    else
    {
        sldKnob[e_Mod2LP].setVisible(false);
        sldKnob[e_Mod2Rate].setVisible(false);
        sldKnob[e_Mod2Depth].setVisible(false);
        sldKnob[e_Mod2Mix].setVisible(false);
        sldKnob[e_Mod2Bal].setVisible(false);
        sldKnob[e_Mod2Vol].setVisible(false);
    }

    if (MType)
      for (int t = 0; t < 7; t++) ModExt[2][t].Enabled = true;
    else
        for (int t = 0; t < 7; t++) ModExt[2][t].Enabled = false;

    //R4.00 modify defaults based on Mod Type.
    switch (MType)
    {
    case 0: sldKnob[e_Mod2Enabled].setValue(0.0); break; //R5.00 Nothing.
    case 1: break; //R4.00 Chorus          
    case 2: //R4.00 TREMOLO
        sldKnob[e_Mod2LP].setVisible(false);
        ModExt[2][2].Enabled = false;
        break;
    case 3: break;  //R4.00 MOD FILTER A                                                   
    case 4: break;  //R4.00 PHASER                
    case 5: break;  //R4.00 AUTOWAH                
    case 6: break;  //R4.00 OctaWaver
    case 7: break;  //R4.00 ORGANA        
    case 8: break;  //R5.00 Flange
    case 9: break;  //R4.00 Fiffy
    case 10: break; //R5.00 UniChorus        
    case 11: break; //R4.00 WIDE LOAD        
    case 12: //R4.00 MoPho Synth
        sldKnob[e_Mod2Depth].setVisible(false);
        ModExt[2][1].Enabled = false;
        break;
    case 13: //R4.00 MoMo Synth
        sldKnob[e_Mod2Depth].setVisible(false);
        ModExt[2][1].Enabled = false;
        break;
    case 14: break;  //R4.00 Sammy Synth          
    case 15:  //R4.00 Harpy Synth
        sldKnob[e_Mod2Rate].setVisible(false);
        ModExt[2][0].Enabled = false;
        break;
    case 16: break;  //R4.00 Rotobox TremoFilter        
    case 17: //R5.00 MINI ECHO
    case 18: //R5.00 MINI VERB
    case 19: //R5.00 AMBIENCE A
    case 20: //R5.00 AMBIENCE B
        break;
    case 21:  //R5.00 MOD FILTER B
        break;
    case 22: //R5.00 MOD FILTER C
        sldKnob[e_Mod2Depth].setVisible(false);
        sldKnob[e_Mod2LP].setVisible(false);
        ModExt[2][1].Enabled = false;
        ModExt[2][2].Enabled = false;
        break;
    case 23: break; //R5.00 Video Game
    case 24: break; //R5.00 Double Chorus          

    }

    //R4.00 Dont show titles if not enabled.
    if (MType)
    {
        sldKnob[e_Mod2Rate].setTitle("Rate (1)");
        sldKnob[e_Mod2Depth].setTitle("Depth (2)");
        sldKnob[e_Mod2LP].setTitle("Tone (3)");
        sldKnob[e_Mod2Mix].setTitle("Mix (4)");
        sldKnob[e_Mod2Bal].setTitle("Bal");
        sldKnob[e_Mod2Vol].setTitle("Vol");       
    }
    else
    {        
        sldKnob[e_Mod2Rate].setTitle("");
        sldKnob[e_Mod2Depth].setTitle("");
        sldKnob[e_Mod2LP].setTitle("");
        sldKnob[e_Mod2Mix].setTitle("");
        sldKnob[e_Mod2Bal].setTitle("");
        sldKnob[e_Mod2Vol].setTitle("");
    }

    switch (MType)
    {
    case 1: //Chorus
        Mod_Setup(2, .2f, .2f, 1.0f, .5f, .5f, .5f);
        break;
    case 2: //TREMOLO
        Mod_Setup(2, .4f, .1f, .0f, .5f, .5f, .5f);
        sldKnob[e_Mod2LP].setTitle("");
        break;
    case 3: //MOD FILTER
        Mod_Setup(2, .25f, .5f, .1f, 1.0f, .5f, .5f);
        sldKnob[e_Mod2Depth].setTitle("Range (2)");
        sldKnob[e_Mod2LP].setTitle("F Start (3)");
        break;
    case 4: //PHASER        
        Mod_Setup(2, .1f, .5f, .2f, 1.0f, .5f, .5f);
        sldKnob[e_Mod2LP].setTitle("F Start (3)");
        break;
    case 5: //AUTO WAH
        Mod_Setup(2, .1f, .6f, .5f, 1.0f, .5f, .5f);
        sldKnob[e_Mod2Rate].setTitle("Wah Q (1)");
        sldKnob[e_Mod2Depth].setTitle("Range (2)");
        sldKnob[e_Mod2LP].setTitle("F Start (3)");
        break;
    case 6: //OCTAWAVER        
        Mod_Setup(2, .3f, .5f, .1f, .35f, .5f, .5f);
        sldKnob[e_Mod2Depth].setTitle("Width (2)");
        break;
    case 7: //ORGANA
        Mod_Setup(2, .4f, 1.0f, 1.0f, .5f, .5f, .5f);
        sldKnob[e_Mod2Depth].setTitle("Width (2)");        
        break;
    case 8: //FLANGER
        ModExtHelp[2][2] = "REGEN: Set the amount of effected sound to regen.";
        sldKnob[e_Mod2LP].setTitle("Regen (3)");
        Mod_Setup(2, .2f, .3f, .3f, .6f, .5f, .7f);        
        break;
    case 9: //FIFFY
        Mod_Setup(2, .3f, .5f, .1f, .35f, .5f, .5f);        
        sldKnob[e_Mod2Depth].setTitle("Width (2)");
        break;
    case 10: //R5.00 UNICHORUS
        Mod_Setup(2, .2f, .3f, 1.0f, .5f, .5f, .5f);        
        break;
    case 11: //WIDE LOAD
        Mod_Setup(2, .4f, .7f, 1.0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod2Rate].setTitle("Freq Off (1)");
        sldKnob[e_Mod2Depth].setTitle("Del Off (2)");
        break;
    case 12: //MOPHO
        Mod_Setup(2, .1f, .0f, .0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod2Rate].setTitle("Gliss (1)");
        sldKnob[e_Mod2Depth].setTitle("");
        sldKnob[e_Mod2LP].setTitle("Voice (3)");
        break;
    case 13: //MOMO
        Mod_Setup(2, .1f, .0f, .0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod2Rate].setTitle("Gliss (1)");
        sldKnob[e_Mod2Depth].setTitle("");
        break;
    case 14: //SAMMY
        Mod_Setup(2, .1f, .25f, 1.0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod2Rate].setTitle("Gliss (1)");
        sldKnob[e_Mod2Depth].setTitle("Sense (2)");
        break;
    case 15: //HARP        
        Mod_Setup(2, .1f, .0f, .0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod2Rate].setTitle("");
        sldKnob[e_Mod2Depth].setTitle("Decay (2)");
        break;
    case 16: //Rotobox TremoFilter
        Mod_Setup(2, .4f, .2f, .4f, .6f, .5f, .5f);
        sldKnob[e_Mod2LP].setTitle("Drive");
        break;
    case 17: //R5.00 MINI ECHO 2
        Mod_Setup(2, 1.0f, .7f, .7f, .3f, .5f, .5f);
        sldKnob[e_Mod2Rate].setTitle("Offset (1)");
        sldKnob[e_Mod2Depth].setTitle("Time (2)");
        sldKnob[e_Mod2LP].setTitle("Repeat (3)");
        break;
    case 18: //R5.00 MINI VERB 2
    case 19: //R5.00 AMBIENCE A 2
    case 20: //R5.00 AMBIENCE B 2        
        if (MType == 18) Mod_Setup(2, .9f, .4f, .2f, .3f, .5f, .5f);
        if (MType == 19) Mod_Setup(2, .6f, .7f, .7f, .3f, .5f, .6f);
        if (MType == 20) Mod_Setup(2, .7f, .7f, .7f, .7f, .5f, .6f);
        sldKnob[e_Mod2Rate].setTitle("Repeat (1)");
        sldKnob[e_Mod2Depth].setTitle("Time (2)");
        sldKnob[e_Mod2LP].setTitle("Tone (3)");
        break;
    case 21:
        Mod_Setup(2, .2f, 1.0f, 1.0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod2Depth].setTitle("Depth (2)");
        sldKnob[e_Mod2LP].setTitle("Width");
        ModExtHelp[2][3] = "STEREO WIDTH: 0-Mono, 1-Stereo.";
        break; 
    case 22: //R5.00 MOD FILTER C
        Mod_Setup(2, .2f, 1.0f, 1.0f, 1.0f, .5f, .5f);
        sldKnob[e_Mod2Depth].setTitle("");
        sldKnob[e_Mod2LP].setTitle("");
        break;
    case 23: //R5.00 Video Game
        Mod_Setup(2, .6f, .65f, .1f, .5f, .5f, .5f);
        sldKnob[e_Mod2Depth].setTitle("Seq (2)");
        break;
    case 24: //R5.00 Double Chorus
        Mod_Setup(2, .2f, .2f, .1f, .5f, .5f, .45f);
        sldKnob[e_Mod2LP].setTitle("Rate 2 (3)");
        break;
    }

    HelpString[e_Mod2Enabled + 1] = &ModKnobHelp[MType].Help[0];
    HelpString[e_Mod2Enabled + 2] = &ModKnobHelp[MType].Help[1];
    HelpString[e_Mod2Enabled + 3] = &ModKnobHelp[MType].Help[2];
    HelpString[e_Mod2Enabled + 4] = &ModKnobHelp[MType].Help[3];
    HelpString[e_Mod2Enabled + 5] = &ModKnobHelp[MType].Help[4];
    HelpString[e_Mod2Enabled + 6] = &ModKnobHelp[MType].Help[5];

}

//R5.00 Function to make declaring Mod edit extensions easier.
void MakoDist01AudioProcessorEditor::Mod_Setup(int idx, float rate, float depth, float voice, float mix, float bal, float vol)
{
    ModExt[idx][0].Default = rate;
    ModExt[idx][1].Default = depth;
    ModExt[idx][2].Default = voice;
    ModExt[idx][3].Default = mix;
    ModExt[idx][4].Default = bal;
    ModExt[idx][5].Default = vol;
}

//R5.00 User selected a Pedl/Amp/etc block. Handle the click.
void MakoDist01AudioProcessorEditor::Mouse_Check(int button, int NewMode, int ParmIndex)
{
    if (button == 1)
    {
        editMode = NewMode;
        if (NewMode == EM_Amp) labHelp.setText(SetupName_Current, juce::dontSendNotification);
    }
    else
    {
        if (*makoProcessor.Setting[ParmIndex])
            sldKnob[ParmIndex].setValue(0.0);
        else
            sldKnob[ParmIndex].setValue(1.0);
    }
}

//R5.00 User selected MOD1 block. Handle the click.
void MakoDist01AudioProcessorEditor::Mouse_Check_Mod1(int button, int mX, int mY, int location)
{
    if (button == 1)
    {
        editMode = EM_Mod1;
        sldKnob[e_Mod1Loc].setValue(location);
    }
    else
    {
        if (int(*makoProcessor.Setting[e_Mod1Loc]) == location)
        {
            if (*makoProcessor.Setting[e_Mod1Enabled])
                sldKnob[e_Mod1Enabled].setValue(0.0);
            else
                sldKnob[e_Mod1Enabled].setValue(1.0);
        }
    }
}

//R5.00 User selected MOD2 block. Handle the click.
void MakoDist01AudioProcessorEditor::Mouse_Check_Mod2(int button, int mX, int mY, int location)
{
    if (button == 1)
    {
        editMode = EM_Mod2;
        sldKnob[e_Mod2Loc].setValue(location);
    }
    else
    {
        if (int(*makoProcessor.Setting[e_Mod2Loc]) == location)
        {
            if (*makoProcessor.Setting[e_Mod2Enabled])
                sldKnob[e_Mod2Enabled].setValue(0.0);
            else
                sldKnob[e_Mod2Enabled].setValue(1.0);            
        }
    }
}

//R5.00 Setup the INPUT display.
void MakoDist01AudioProcessorEditor::Mouse_Check_Input(int button)
{
    if (button == 1)
    {
        editMode = EM_Input;
        labdBInL.setVisible(true);
        labdBInR.setVisible(true);
        labdBInLGate.setVisible(true);
        labdBInRGate.setVisible(true);
    }
    else
    {
        if (*makoProcessor.Setting[e_InEnabled])
            sldKnob[e_InEnabled].setValue(0.0);
        else
            sldKnob[e_InEnabled].setValue(1.0);
        repaint();
    }
}

//R5.00 Set MIX2 mode or Toggle Mutes for Path 1 or Path 2.
void MakoDist01AudioProcessorEditor::Mouse_Check_Mix2(int button, int PathBox)
{
    //R5.00 If left click, set Edit Mode to Mix 2.
    if (button == 1)
        editMode = EM_Mix2;
    else
    {
        ////R5.00 If right click, toggle the appropriate MUTE button.
        //if (PathBox == 1)
        //    butMix2MuteP1.setToggleState(!butMix2MuteP1.getToggleState(), true);
        //else
        //    butMix2MuteP2.setToggleState(!butMix2MuteP2.getToggleState(), true);
            
        if (PathBox == 1)
        {
            if (sldKnob[e_Mix2P1Enabled].getValue() < .5f)
                sldKnob[e_Mix2P1Enabled].setValue(1.0f, juce::sendNotification);
            else
                sldKnob[e_Mix2P1Enabled].setValue(0.0f, juce::sendNotification);
        }
        else
        {
            if (sldKnob[e_Mix2P2Enabled].getValue() < .5f)
                sldKnob[e_Mix2P2Enabled].setValue(1.0f, juce::sendNotification);
            else
                sldKnob[e_Mix2P2Enabled].setValue(0.0f, juce::sendNotification);
        }   

        repaint();
    }

}

void MakoDist01AudioProcessorEditor::Mouse_Check_Output()
{
    editMode = EM_Output;
    labdBOutL.setVisible(true);
    labdBOutR.setVisible(true);
}



void MakoDist01AudioProcessorEditor::DefAmp_UpdateList()
{
    //R3.00 Clear and reload fresh data to the AMP selection list box.
    std::string d = "";

    int Idx = cbAmpList.getSelectedId();

    cbAmpList.clear();

    for (int t = 0; t < 200; t++)
    {
        d = std::to_string(t) + " - " + makoProcessor.DefAmp_File[t].toStdString();
        cbAmpList.addItem(d, t + 1);
    }    

    cbAmpList.setSelectedId(Idx);

    DefAmp_Update = false;

}

void MakoDist01AudioProcessorEditor::cbAmpListChanged()
{
    int Idx = cbAmpList.getSelectedId() - 1;
    
    //*makoProcessor.Setting[e_AmpChan] = Idx;
    //R5.00 We are tracking this parameter with a knob.
    sldKnob[e_AmpChan].setValue(Idx, juce::sendNotification);
    
    //R3.00 Amp is not built-In (0-19), so check for external amp from database.
    if (19 < Idx)
    {
        if (makoProcessor.DefAmp_Path[Idx] == "")
        {
            //R3.00 no amplifier defined for this position so set to clean full range amp.
            makoProcessor.InputEQ_GainRange = 10; makoProcessor.InputEQ_IRGain = .8f;
            for (int t = 0; t < 1024; t++) makoProcessor.InputEQ_FromFile[t] = 0.0f;
            makoProcessor.InputEQ_FromFile[0] = 1.0f;
        }
        else
        {
            labHelp.setText("", juce::dontSendNotification); //R3.00 Clear any previous errors.

            //R3.00 Valid external database Amplifier selected.
            FILE_Mako_Amp_Load_Wave(makoProcessor.DefAmp_Path[Idx]);

            makoProcessor.InputEQ_PreEQ = makoProcessor.DefAmp_PreGain[Idx];
            if (makoProcessor.InputEQ_PreEQ)
            {
                switch (int(makoProcessor.DefAmp_GainSetting[Idx]))
                {
                case 0: makoProcessor.InputEQ_GainRange = 200; makoProcessor.InputEQ_IRGain = .7f; break;
                case 1: makoProcessor.InputEQ_GainRange = 50000; makoProcessor.InputEQ_IRGain = .03f; break;
                case 2: makoProcessor.InputEQ_GainRange = 500000; makoProcessor.InputEQ_IRGain = .03f; break;
                }
                makoProcessor.InputEQ_IRGain = makoProcessor.InputEQ_IRGain * (1.0f - (makoProcessor.InputEQ_VOffset * .01f));
            }
            else
            {
                switch (int(makoProcessor.DefAmp_GainSetting[Idx]))
                {
                case 0: makoProcessor.InputEQ_GainRange = 20; makoProcessor.InputEQ_IRGain = .7f; break;
                case 1: makoProcessor.InputEQ_GainRange = 500; makoProcessor.InputEQ_IRGain = .3f; break;
                case 2: makoProcessor.InputEQ_GainRange = 5000; makoProcessor.InputEQ_IRGain = .3f; break;
                }
            }

            //R3.00 FORCE amp update in processor.
            makoProcessor.Setting_Last[e_AmpChan] = 0.0f;
        }
    }    

    //R3.00 Flag processor we need to update values
    makoProcessor.SettingRqd[e_AmpChan] = true;
    makoProcessor.makoSettingsChanged += 1;      
}


void MakoDist01AudioProcessorEditor::DefAmp_Draw(juce::Graphics& g)
{
    int tY;
    int P = DefAmp_Page * 10;
    int idx;

    butPageUp.setVisible(true);
    butPageDn.setVisible(true);
    butDBase_Load.setVisible(true);
    butDBase_Save.setVisible(true);

    Paint_Back3(g, juce::Colour(0xFF303030), juce::Colour(0xFF000000));
    
    g.setColour(juce::Colour(0xFFFFFFFF));
    g.setFont(14.0f);
    g.drawText("AMPLIFIER DATABASE EDITOR", 120, 130, 200, 15, juce::Justification::topLeft, 0);
    
    g.setFont(10.0f);
    g.drawText("Left Click cell to update.", 630, 160, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("Right Click cell to delete.", 630, 175, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("(Number, EQ stage, Gain, Amp File)", 630, 190, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("* Amps are fixed", 630, 205, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("It is recommended to periodically", 630, 270, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("backup the Amp/IR database.", 630, 285, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("Backup Defs does all Amp and IRs.", 630, 300, 200, 15, juce::Justification::topLeft, 0);

    for (int t = 0; t < 10; t++)
    {
        tY = t * 15;
        idx = P + t;

        g.setColour(juce::Colour(0xFFFF8000));
        g.fillRect(120, 160 + tY, 20, 13);

        g.setColour(juce::Colour(0xFF404040));
        g.fillRect(142, 160 + tY, 25, 13);
        g.fillRect(169, 160 + tY, 20, 13);
        g.fillRect(191, 160 + tY, 20, 13);
        g.fillRect(213, 160 + tY, 20, 13);
        g.fillRect(235, 160 + tY, 320, 13);//320

        //R4.00 Number
        g.setColour(juce::Colour(0xFFFFFFFF));
        g.drawText(std::to_string(idx), 122, 162 + tY, 16, 15, juce::Justification::topRight, 0);

        if (makoProcessor.DefAmp_PreGain[idx])
        {
            g.setColour(juce::Colour(0xFFFFFFFF));
        }
        else
        {
            g.setColour(juce::Colour(0xFF808080));
        }
        g.drawText("PreQ", 142, 160 + tY, 25, 15, juce::Justification::centred, 0);

        //R4.00 GAIN
        if (makoProcessor.DefAmp_GainSetting[idx] == 0)
        {
            g.setColour(juce::Colour(0xFFFFFFFF));            
        }
        else
        {
            g.setColour(juce::Colour(0xFF808080));            
        }
        g.drawText("Lo", 169, 160 + tY, 20, 15, juce::Justification::centred, 0);

        if (makoProcessor.DefAmp_GainSetting[idx] == 1)
        {
            g.setColour(juce::Colour(0xFFFFFFFF));
        }
        else
        {
             g.setColour(juce::Colour(0xFF808080));             
        }        
        g.drawText("Med", 191, 160 + tY, 20, 15, juce::Justification::centred, 0);

        if (makoProcessor.DefAmp_GainSetting[idx] == 2)
        {
            g.setColour(juce::Colour(0xFFFFFFFF));
        }
        else
        {
            g.setColour(juce::Colour(0xFF808080));            
        }        
        g.drawText("Hi", 213, 160 + tY, 20, 15, juce::Justification::centred, 0);
                

        //R4.00 IR FILE
        g.setColour(juce::Colour(0xFFFFFFFF));
        g.drawText(makoProcessor.DefAmp_File[idx], 235, 162 + tY, 311, 15, juce::Justification::topLeft, 0);

    }
}


void MakoDist01AudioProcessorEditor::DefIR_Draw(juce::Graphics& g)
{
    int tY;
    int P = DefIR_Page * 10;

    butPageUp.setVisible(true);
    butPageDn.setVisible(true);
    butDBase_Load.setVisible(true);
    butDBase_Save.setVisible(true);

    Paint_Back3(g, juce::Colour(0xFF303030), juce::Colour(0xFF000000));

    g.setColour(juce::Colour(0xFFFFFFFF));
    g.setFont(14.0f);
    g.drawText("IR/SPEAKER DATABASE EDITOR", 120, 130, 200, 15, juce::Justification::topLeft, 0);
        
    g.setFont(10.0f);
    g.drawText("Left Click cell to update.", 630, 160, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("Right Click cell to delete.", 630, 175, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("(Number, IR File)", 630, 190, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("* IRs are fixed", 630, 205, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("It is recommended to periodically", 630, 270, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("backup the Amp/IR database.", 630, 285, 200, 15, juce::Justification::topLeft, 0);
    g.drawText("Backup Defs does all Amp and IRs.", 630, 300, 200, 15, juce::Justification::topLeft, 0);

    for (int t = 0; t < 10; t++)
    {
        tY = t * 15;

        g.setColour(juce::Colour(0xFFFF8000));
        g.fillRect(120, 160 + tY, 20, 13);

        g.setColour(juce::Colour(0xFF404040));
        g.fillRect(142, 160 + tY, 413, 13);

        g.setColour(juce::Colour(0xFFFFFFFF));

        //R4.00 Number
        g.drawText(std::to_string(P + t), 122, 162 + tY, 16, 15, juce::Justification::topRight, 0);

        //R4.00 IR FILE
        g.drawText(makoProcessor.DefIR_File[P + t], 144, 162 + tY, 405, 15, juce::Justification::topLeft, 0);
    }

}

void MakoDist01AudioProcessorEditor::DefIR_UpdateList()
{
    std::string d = " ";
    
    cbIRLList.clear();
    for (int t = 0; t < 200; t++)
    {
        d = std::to_string(t) + " - " + makoProcessor.DefIR_File[t].toStdString();
        cbIRLList.addItem(d, t + 1);
    }
    cbIRLList.setSelectedId(makoProcessor.makoIRL + 1);

    cbIRRList.clear();
    for (int t = 0; t < 200; t++)
    {
        d = std::to_string(t) + " - " + makoProcessor.DefIR_File[t].toStdString();
        cbIRRList.addItem(d, t + 1);
    }
    cbIRRList.setSelectedId(makoProcessor.makoIRR + 1);

    DefIR_Update = false;
}

void MakoDist01AudioProcessorEditor::cbIRLListChanged()
{
    //R3.00 Handle user selections from IR LEFT dropdown list.
    int Idx = cbIRLList.getSelectedId() - 1;
    
    //R5.00 We are tracking this parameter with a knob.
    sldKnob[e_IRL].setValue(Idx, juce::dontSendNotification);
    
    labHelp.setText("IR LEFT: Select the IR to use for this channel.", juce::dontSendNotification); //R3.00 Clear any previous errors.

    //R3.00 Is this a built-in amp or an external amp.
    if (19 < Idx)
    {
        if (makoProcessor.DefIR_Path[Idx] == "")
        {
            labHelp.setText("No IR defined for this slot.", juce::dontSendNotification); //R3.00 Clear any previous errors.

            //R4.00 No IR defined for this position so set to clean full range amp.
            for (int t = 0; t < 2048; t++) makoProcessor.TIRFile_L[t] = 0.0f;
            makoProcessor.TIRFile_L[0] = 1.0f;
        }
        else
        {
            //R3.00 Valid external database IR File selected.
            //Mako_IRL_Load_Wave(makoProcessor.DefIR_Path[Idx]);
        }

        //sldKnob[e_IRLVoice].setValue(.0f);
        //sldKnob[e_IRLSize].setValue(.0f);
        //sldKnob[e_IRLVol].setValue(1.0f);
    }
    else
    {
        //R3.00 Force default IR Voice when coming from back from a file.
        if ((Idx < 20) && (19 < makoProcessor.Setting_Last[e_IRL]))
        {            
            //sldKnob[e_IRLVoice].setValue(.5f);
            //sldKnob[e_IRLSize].setValue(.0f);
            //sldKnob[e_IRLVol].setValue(1.0f);
        }       
    }

    //R3.00 Flag processor we need to update values
    makoProcessor.SettingRqd[e_IRL] = true;
    makoProcessor.makoSettingsChanged += 1;
}

void MakoDist01AudioProcessorEditor::cbIRRListChanged()
{
    //R3.00 Handle user selections from IR RIGHT dropdown list.
    int Idx = cbIRRList.getSelectedId() - 1;

    //R5.00 We are tracking this parameter with a knob.
    sldKnob[e_IRR].setValue(Idx, juce::dontSendNotification);
    
    labHelp.setText("IR RIGHT: Select the IR to use for this channel.", juce::dontSendNotification); //R3.00 Clear any previous errors.

    //R3.00 Is this a built-in amp or an external amp.
    if (19 < Idx)
    {
        if (makoProcessor.DefIR_Path[Idx] == "")
        {
            labHelp.setText("No IR defined for this slot.", juce::dontSendNotification); //R3.00 Clear any previous errors.

            //R3.00 no amplifier defined for this position so set to clean full range amp.
            for (int t = 0; t < 2048; t++) makoProcessor.TIRFile_R[t] = 0.0f;
            makoProcessor.TIRFile_R[0] = 1.0f;
        }
        else
        {
            //R3.00 Valid external database IR File selected.
            //Mako_IRR_Load_Wave(makoProcessor.DefIR_Path[Idx]);
        }

        //sldKnob[e_IRRVoice].setValue(.0f);
        //sldKnob[e_IRRSize].setValue(.0f);
        //sldKnob[e_IRRVol].setValue(1.0f);
    }
    else
    {
        //R3.00 Force default IR Voice when coming from back from a file.
        if ((makoProcessor.makoIRR < 20) && (19 < makoProcessor.makoIRR_Last))
        {
            //sldKnob[e_IRRVoice].setValue(.5f);
            //sldKnob[e_IRRSize].setValue(.0f);
            //sldKnob[e_IRRVol].setValue(1.0f);
        }
    }

    //R3.00 Flag processor we need to update values
    makoProcessor.SettingRqd[e_IRR] = true;
    makoProcessor.makoSettingsChanged += 1;
}

void MakoDist01AudioProcessorEditor::cbRevModeChanged()
{
    int Sel = cbRevMode.getSelectedId();

    //*makoProcessor.Setting[e_RevMode] = Sel;
    sldKnob[e_RevMode].setValue(Sel, juce::sendNotification);

    //R3.10 Flag processor we need to update values
    makoProcessor.SettingRqd[e_RevMode] = true;
    makoProcessor.makoSettingsChanged += 1;
}

//R5.00 Draw the signal Path PEDAL images.
void MakoDist01AudioProcessorEditor::Draw_Signal_Pedals(juce::Graphics& g)
{
    int Idx;
    
    //R5.00 Draw all 8 pedal images.
    if ((0 < PLook[1].Style) && (PLook[1].Style < PLookMax))
    {
        Idx = PLook[1].Style - 1; 
        
        if (0.5f < *makoProcessor.Setting[e_P1Enabled])
            g.drawImageAt(img_pedal_on[Idx], rcPedal1.x1, rcPedal1.y1);
        else
            g.drawImageAt(img_pedal_on2[Idx], rcPedal1.x1, rcPedal1.y1);
        
        if (editMode == EM_Ped1)
        {
            g.setColour(juce::Colour(0xFF00FF00));
            g.drawLine(rcPedal1.x1 + 6, rcPedal1.y2 + 2, rcPedal1.x2 - 3, rcPedal1.y2 + 2);
        }
        
    }
    if ((0 < PLook[2].Style) && (PLook[2].Style < PLookMax))
    {
        Idx = PLook[2].Style - 1;        

        if (0.5f < *makoProcessor.Setting[e_P2Enabled])
            g.drawImageAt(img_pedal_on[Idx], rcPedal2.x1, rcPedal2.y1);
        else
            g.drawImageAt(img_pedal_on2[Idx], rcPedal2.x1, rcPedal2.y1);
        
        if (editMode == EM_Ped2)
        {
            g.setColour(juce::Colour(0xFF00FF00));
            g.drawLine(rcPedal2.x1 + 6, rcPedal2.y2 + 2, rcPedal2.x2 - 3, rcPedal2.y2 + 2);
        }
    }
    if ((0 < PLook[3].Style) && (PLook[3].Style < PLookMax))
    {
        Idx = PLook[3].Style - 1;
        
        if (0.5f < *makoProcessor.Setting[e_P3Enabled])
            g.drawImageAt(img_pedal_on[Idx], rcPedal3.x1, rcPedal3.y1);
        else
            g.drawImageAt(img_pedal_on2[Idx], rcPedal3.x1, rcPedal3.y1);

        if (editMode == EM_Ped3)
        {
            g.setColour(juce::Colour(0xFF00FF00));
            g.drawLine(rcPedal3.x1 + 6, rcPedal3.y2 + 2, rcPedal3.x2 - 3, rcPedal3.y2 + 2);
        }
    }
    if ((0 < PLook[4].Style) && (PLook[4].Style < PLookMax))
    {
        Idx = PLook[4].Style - 1;
        
        if (0.5f < *makoProcessor.Setting[e_P4Enabled])
            g.drawImageAt(img_pedal_on[Idx], rcPedal4.x1, rcPedal4.y1);
        else
            g.drawImageAt(img_pedal_on2[Idx], rcPedal4.x1, rcPedal4.y1);

        if (editMode == EM_Ped4)
        {
            g.setColour(juce::Colour(0xFF00FF00));
            g.drawLine(rcPedal4.x1 + 6, rcPedal4.y2 + 2, rcPedal4.x2 - 3, rcPedal4.y2 + 2);
        }
    }
    if ((0 < PLook[5].Style) && (PLook[5].Style < PLookMax))
    {
        Idx = PLook[5].Style - 1;        

        if (0.5f < *makoProcessor.Setting[e_P5Enabled])
            g.drawImageAt(img_pedal_on[Idx], rcPedal5.x1, rcPedal5.y1);
        else
            g.drawImageAt(img_pedal_on2[Idx], rcPedal5.x1, rcPedal5.y1);

        if (editMode == EM_Ped5)
        {
            g.setColour(juce::Colour(0xFF00FF00));
            g.drawLine(rcPedal5.x1 + 6, rcPedal5.y2 + 2, rcPedal5.x2 - 3, rcPedal5.y2 + 2);
        }
    }
    if ((0 < PLook[6].Style) && (PLook[6].Style < PLookMax))
    {  
        Idx = PLook[6].Style - 1;        

        if (0.5f < *makoProcessor.Setting[e_P6Enabled])
            g.drawImageAt(img_pedal_on[Idx], rcPedal6.x1, rcPedal6.y1);
        else
            g.drawImageAt(img_pedal_on2[Idx], rcPedal6.x1, rcPedal6.y1);

        if (editMode == EM_Ped6)
        {
            g.setColour(juce::Colour(0xFF00FF00));
            g.drawLine(rcPedal6.x1 + 6, rcPedal6.y2 + 2, rcPedal6.x2 - 3, rcPedal6.y2 + 2);
        }
    }
    if ((0 < PLook[7].Style) && (PLook[7].Style < PLookMax))
    {
        Idx = PLook[7].Style - 1;        

        if (0.5f < *makoProcessor.Setting[e_P7Enabled])
            g.drawImageAt(img_pedal_on[Idx], rcPedal7.x1, rcPedal7.y1);
        else
            g.drawImageAt(img_pedal_on2[Idx], rcPedal7.x1, rcPedal7.y1);

        if (editMode == EM_Ped7)
        {
            g.setColour(juce::Colour(0xFF00FF00));
            g.drawLine(rcPedal7.x1 + 6, rcPedal7.y2 + 2, rcPedal7.x2 - 3, rcPedal7.y2 + 2);
        }
    }
    if ((0 < PLook[8].Style) && (PLook[8].Style < PLookMax))
    {
        Idx = PLook[8].Style - 1;
        if (Idx < 0) Idx = 0; if (PLookMax < Idx) Idx = 0;

        if (0.5f < *makoProcessor.Setting[e_P8Enabled])
            g.drawImageAt(img_pedal_on[Idx], rcPedal8.x1, rcPedal8.y1);
        else
            g.drawImageAt(img_pedal_on2[Idx], rcPedal8.x1, rcPedal8.y1);

        if (editMode == EM_Ped8)
        {
            g.setColour(juce::Colour(0xFF00FF00));
            g.drawLine(rcPedal8.x1 + 6, rcPedal8.y2 + 2, rcPedal8.x2 - 3, rcPedal8.y2 + 2);
        }
    }

}


void MakoDist01AudioProcessorEditor::cbPedalChanged(int idx)
{
    int Sel = cbPedal[idx].getSelectedId(); //R3.10 Get Selection index.
    int PType = Sel - 1;
    int id = e_P1Mode + ((idx - 1) * 20);   //R3.10 Calc starting index into Setting/Knob array.
    
    //R5.00 We are tracking this parameter with a slider control.
    sldKnob[id].setValue(Sel, juce::sendNotification);

    //R3.10 Have we selected a NEW pedal type/mode.
    if (Sel != makoProcessor.Setting_Last[id])
    {
        makoProcessor.Setting_Last[id] = Sel;
        
        //R3.10 Turn OFF all knobs for this pedal.
        for (int t = 1; t < 21; t++)
        {
            sldKnob[id + t].setVisible(false);
            sldKnob[id + t].setBounds(0, 0, 70, 70);
        }

        //R4.00 Turn off all Slider Extensions for this pedal.
        for (int t = 0; t < 11; t++)
        {
            PedExt[idx][t].Enabled = false;
        }

        PLook[idx].Style = 0;

        //PEDAL UPDATE
        switch (PType)
        { 
        case 0: sldKnob[id + 1].setValue(0.0f); break;
        case 1: PedalKnob_01_Init(idx); break;   //R2.00 Mako OD.
        case 2: PedalKnob_02_Init(idx); break;   //R2.00 Distorty.
        case 3: PedalKnob_03_Init(idx); break;   //R2.00 Space Fuzz.
        case 4: PedalKnob_04_Init(idx); break;   //R2.00 Chimera
        case 5: PedalKnob_05_Init(idx); break;   //R2.00 Mako Comp
        case 6: PedalKnob_06_Init(idx); break;   //R5.00 The Zone
        case 7: PedalKnob_07_Init(idx); break;   //R2.00 SynthDrive
        case 8: PedalKnob_08_Init(idx); break;   //R5.00 Basic Fuzz
        case 9: PedalKnob_09_Init(idx); break;   //R2.00 Dist EQ 1
        case 10: PedalKnob_10_Init(idx); break;  //R2.00 Overdrive EQ 1
        case 11: PedalKnob_11_Init(idx); break;  //R2.00 Bright Comp.
        case 12: PedalKnob_12_Init(idx); break;  //R2.00 Dist+EnvFilter
        case 13: PedalKnob_13_Init(idx); break;  //R2.00 MD2 OG AMP - Distorty2.
        case 14: PedalKnob_14_Init(idx); break;  //R2.00 Dist EQ 3.
        case 15: PedalKnob_15_Init(idx); break;  //R5.00 Amp Enhancer.
        case 16: PedalKnob_16_Init(idx); break;  //R2.10 Simple OD.
        case 17: PedalKnob_17_Init(idx); break;  //R2.16 70s Crunch.
        case 18: PedalKnob_18_Init(idx); break;  //R5.00 Bass Bronzer.
        case 19: PedalKnob_19_Init(idx); break;  //R2.16 90s Metal.
        case 20: PedalKnob_20_Init(idx); break;  //R2.21 Chimera+
        case 21: PedalKnob_21_Init(idx); break;  //R4.00 Fangorn
        case 22: PedalKnob_22_Init(idx); break;  //R4.00 Speaker Sim
        case 23: PedalKnob_23_Init(idx); break;  //R4.00 Amp Sim
        case 24: PedalKnob_24_Init(idx); break;  //R4.00 6 band EQ
        case 25: PedalKnob_25_Init(idx); break;  //R4.00 5 band EQ
        case 26: PedalKnob_26_Init(idx); break;  //R4.00 Stereo EQ
        case 27: PedalKnob_27_Init(idx); break;  //R4.00 Para EQ
        case 28: PedalKnob_28_Init(idx); break;  //R4.00 Treble Boost
        case 29: PedalKnob_29_Init(idx); break;  //R4.00 Noise Gate
        case 30: PedalKnob_30_Init(idx); break;  //R5.00 Bronzer.
        case 31: PedalKnob_31_Init(idx); break;  //R5.00 Swell Attack.
        case 32: PedalKnob_32_Init(idx); break;  //R5.00 Overdrive EQ 2.
        case 33: PedalKnob_33_Init(idx); break;  //R5.00 Lame Duck.
        case 34: PedalKnob_34_Init(idx); break;  //R5.00 Shelf EQ.
        case 35: PedalKnob_35_Init(idx); break;  //R5.00 Tilted Amp.
        case 36: PedalKnob_36_Init(idx); break;  //R5.00 Stereo Enhancer.
        }

        //R4.00 We have pasted a pedal, update the knobs here (after the INIT) or they will be set to defaults.
        if (ClipB_UpdateThisPedal == idx)
        {
            for (int t = 1; t < e_PedalVarCnt; t++) sldKnob[id + t].setValue(ClipB_Setting[t]);
            ClipB_UpdateThisPedal = 0;
        }

        //R4.00 Tell processor we have updates.
        if (0 < PType)
        {
            makoProcessor.SettingPed[idx] = true;

            for (int t = 0; t < 21; t++)
            {
                makoProcessor.SettingRqd[id + t] = true;
                makoProcessor.makoSettingsChanged += 1;
            }
        }

        repaint();
    }
    
}

//R5.00 Define the additional graphic for this pedal.
void MakoDist01AudioProcessorEditor::PLook_Set(int idx, int style, int gfx_extra, juce::Colour colText1, juce::Colour colText2, juce::Colour colBack1, juce::Colour colBack2, float x, float y, float width, float height, float radius)
{
    PLook[idx].Style = style;
    PLook[idx].Gfx_Extra = gfx_extra;
    PLook[idx].ColText1 = colText1;
    PLook[idx].ColText2 = colText2;
    PLook[idx].ColBack1 = colBack1;
    PLook[idx].ColBack2 = colBack2;
    PLook[idx].x = x;
    PLook[idx].y = y;
    PLook[idx].width = width;
    PLook[idx].height = height;
    PLook[idx].radius = radius;

}

void MakoDist01AudioProcessorEditor::ClipB_Copy(int Idx, int Type, int Position)
{
    ClipB_Index = Idx;
    ClipB_Type = Type;
    ClipB_Position = Position;

    //R5.00 Pedals
    if (ClipB_Type == 1)
    {
        for (int t = 0; t < e_PedalVarCnt; t++)
            ClipB_Setting[t] = *makoProcessor.Setting[Idx + t];
    }
    
    //R5.00 Mods
    if (ClipB_Type == 2)
    {
        for (int t = 0; t < e_ModVarCnt; t++)
            ClipB_Setting[t] = *makoProcessor.Setting[Idx + t];
    }

}

void MakoDist01AudioProcessorEditor::ClipB_Paste(int Idx, int Position)
{
    if (ClipB_Type == 1) 
    {
        //R4.00 Force PEDAL type update. Then fill in the rest of the settings.        
        cbPedal[Position].setSelectedId(ClipB_Setting[0],juce::sendNotification);
        ClipB_UpdateThisPedal = Position;                                          //R4.00 Force cbPedalChanged to update after INIT calls.
        for (int t = 1; t < e_PedalVarCnt; t++) sldKnob[Idx + t].setValue(ClipB_Setting[t]);  //R4.00 Force on, cbPedalChanged is not called if pasting the same pedal type.
    }

    if (ClipB_Type == 2)
    {
        //R5.00 Force MOD type update. Then fill in the rest of the settings.  
        //R5.00 Skip index 1 - location.      
        if (Position == 1)
        {
            cbMod1.setSelectedId(ClipB_Setting[0] + 1, juce::sendNotification);
            cbMod1Changed();
            Mod1_UpdateControls();
            for (int t = 2; t < e_ModVarCnt; t++) sldKnob[Idx + t].setValue(ClipB_Setting[t], juce::sendNotification);
        }
        if (Position == 2)
        {
            cbMod2.setSelectedId(ClipB_Setting[0] + 1, juce::sendNotification);
            cbMod2Changed();
            Mod2_UpdateControls();
            for (int t = 2; t < e_ModVarCnt; t++) sldKnob[Idx + t].setValue(ClipB_Setting[t], juce::sendNotification);
        }
        
        repaint();
    }

}


void MakoDist01AudioProcessorEditor::Draw_Signal_IO(juce::Graphics& g)
{
    if (editMode == EM_Input)
    {
        g.setColour(juce::Colour(0xFF00FF00));
        g.drawLine(124.0f, 39.0f, 149.0f, 39.0f);
    }
    if (editMode == EM_Output)
    {
        g.setColour(juce::Colour(0xFF00FF00));
        g.drawLine(758.0f, 39.0f, 783.0f, 39.0f);
    }

    if (editMode == EM_Mix2)
    {
        g.setColour(juce::Colour(0xFF00FF00));
        g.drawLine(487.0f, 39.0f, 504.0f, 39.0f);
        g.drawLine(487.0f, 81.0f, 504.0f, 81.0f);
    }
}



//R5.00 Added.
void MakoDist01AudioProcessorEditor::Draw_Signal_Amp(juce::Graphics& g)
{
    if (*makoProcessor.Setting[e_AmpEnabled])
    {
        g.setColour(juce::Colour(0xFF00FF00));
        g.fillRect(390, 23, 17, 4);
    }

    if (editMode == EM_Amp)
    {
        g.setColour(juce::Colour(0xFF00FF00));
        g.drawLine(361, 39, 430, 39);
    }
}

//R5.00 Added.
void MakoDist01AudioProcessorEditor::Draw_Signal_IR(juce::Graphics& g)
{
    //R5.00 If in STEREO mode, draw extra path lines from speaker to mixer 2.
    if (0.0f < sldKnob[e_AmpMode].getValue())
    {
        g.setColour(juce::Colour(0xFFFF8000));
        g.drawLine(476.0f, 29.0f, 487.0f, 29.0f, 2.0f);
        g.drawLine(505.0f, 29.0f, 512.0f, 29.0f, 2.0f);
    }

    if (*makoProcessor.Setting[e_IREnabled])
    {
        g.setColour(juce::Colour(0xFF00FF00));
        g.fillEllipse(449, 23, 9, 9);
    }

    if (editMode == EM_IR)
    {
        g.setColour(juce::Colour(0xFF00FF00));
        g.drawLine(444, 40, 475, 40);
    }

}

//R5.00 Added.
void MakoDist01AudioProcessorEditor::Draw_Signal_Delay(juce::Graphics& g)
{
    if (*makoProcessor.Setting[e_DelEnabled])
        g.drawImageAt(imgDel_On, rcDelay.x1, rcDelay.y1);
    //else
       //g.drawImageAt(imgDel_Off, rcDelay.x1, rcDelay.y1);    

    if (editMode == EM_Delay)
    {
        g.setColour(juce::Colour(0xFF00FF00));
        g.drawLine(675, 38, 706, 38);
    }
}

//R5.00 Draw the signal path Reverb Icon and Focus.
void MakoDist01AudioProcessorEditor::Draw_Signal_Reverb(juce::Graphics& g)
{
    if (*makoProcessor.Setting[e_RevEnabled]) g.drawImageAt(imgRev_On, rcReverb.x1, rcReverb.y1);
    
    if (editMode == EM_Reverb)
    {
        g.setColour(juce::Colour(0xFF00FF00));
        g.drawLine(715, 38, 746, 38);
    }
}



void MakoDist01AudioProcessorEditor::Draw_Signal_Mod(juce::Graphics& g)
{
    g.setColour(juce::Colour(0xFF00FF00));

    //R4.00 Update MODULATION 1 location if moved. 
    makoProcessor.Setting_Last[e_Mod1Loc] = *makoProcessor.Setting[e_Mod1Loc];  //NEED looked at. 
    switch (int(*makoProcessor.Setting[e_Mod1Loc]))
    {
    case 1:
        if (editMode == EM_Mod1) g.drawLine(rcMod1_1.x1, rcMod1_1.y2 + 3, rcMod1_1.x2, rcMod1_1.y2 + 3);
        if (*makoProcessor.Setting[e_Mod1Enabled])
            g.drawImageAt(imgMod1_On, rcMod1_1.x1, rcMod1_1.y1);
        else
            g.drawImageAt(imgMod1_On2, rcMod1_1.x1, rcMod1_1.y1);
        break;
    case 2:
        if (editMode == EM_Mod1) g.drawLine(rcMod1_2.x1, rcMod1_2.y2 + 3, rcMod1_2.x2, rcMod1_2.y2 + 3);
        if (*makoProcessor.Setting[e_Mod1Enabled])
            g.drawImageAt(imgMod1_On, rcMod1_2.x1, rcMod1_2.y1);
        else
            g.drawImageAt(imgMod1_On2, rcMod1_2.x1, rcMod1_2.y1);
        break;
    case 3:
        if (editMode == EM_Mod1) g.drawLine(rcMod1_3.x1, rcMod1_3.y2 + 3, rcMod1_3.x2, rcMod1_3.y2 + 3);
        if (*makoProcessor.Setting[e_Mod1Enabled])
            g.drawImageAt(imgMod1_On, rcMod1_3.x1, rcMod1_3.y1);
        else
            g.drawImageAt(imgMod1_On2, rcMod1_3.x1, rcMod1_3.y1);
        break;
    case 4:
        if (editMode == EM_Mod1) g.drawLine(rcMod1_4.x1, rcMod1_4.y2 + 3, rcMod1_4.x2, rcMod1_4.y2 + 3);
        if (*makoProcessor.Setting[e_Mod1Enabled])
            g.drawImageAt(imgMod1_On, rcMod1_4.x1, rcMod1_4.y1);
        else
            g.drawImageAt(imgMod1_On2, rcMod1_4.x1, rcMod1_4.y1);
        break;
    }

    
    

    //R4.00 Update MODULATION 2 location if moved. 
    makoProcessor.Setting_Last[e_Mod2Loc] = *makoProcessor.Setting[e_Mod2Loc];  //NEED looked at. 
    switch (int(*makoProcessor.Setting[e_Mod2Loc]))
    {
    case 1:
        if (editMode == EM_Mod2) g.drawLine(rcMod2_1.x1, rcMod2_1.y2 + 3, rcMod2_1.x2, rcMod2_1.y2 + 3);
        if (*makoProcessor.Setting[e_Mod2Enabled])
            g.drawImageAt(imgMod2_On, rcMod2_1.x1, rcMod2_1.y1);
        else
            g.drawImageAt(imgMod2_On2, rcMod2_1.x1, rcMod2_1.y1);
        break;
    case 2:
        if (editMode == EM_Mod2) g.drawLine(rcMod2_2.x1, rcMod2_2.y2 + 3, rcMod2_2.x2, rcMod2_2.y2 + 3);
        if (*makoProcessor.Setting[e_Mod2Enabled])
            g.drawImageAt(imgMod2_On, rcMod2_2.x1, rcMod2_2.y1);
        else
            g.drawImageAt(imgMod2_On2, rcMod2_2.x1, rcMod2_2.y1);
        break;
    case 3:
        if (editMode == EM_Mod2) g.drawLine(rcMod2_3.x1, rcMod2_3.y2 + 3, rcMod2_3.x2, rcMod2_3.y2 + 3);
        if (*makoProcessor.Setting[e_Mod2Enabled])
            g.drawImageAt(imgMod2_On, rcMod2_3.x1, rcMod2_3.y1);
        else
            g.drawImageAt(imgMod2_On2, rcMod2_3.x1, rcMod2_3.y1);
        break;
    case 4:
        if (editMode == EM_Mod2) g.drawLine(rcMod2_4.x1, rcMod2_4.y2 + 3, rcMod2_4.x2, rcMod2_4.y2 + 3);
        if (*makoProcessor.Setting[e_Mod2Enabled])
            g.drawImageAt(imgMod2_On, rcMod2_4.x1, rcMod2_4.y1);
        else
            g.drawImageAt(imgMod2_On2, rcMod2_4.x1, rcMod2_4.y1);
        break;
    }
}

//R5.00 Draw GREEN indicator lights if the INPUT/MIXERS are ON.
//R5.00 Adjust Mixer brightness based on volume.
void MakoDist01AudioProcessorEditor::Draw_Signal_Mix2(juce::Graphics& g)
{
    int Level = 255;

    //R5.00 Input Pedal.
    if (sldKnob[e_InEnabled].getValue() < 1.0f)
        g.setColour(juce::Colour(0xFF000000));
    else
        g.setColour(juce::Colour(0xFF00FF00));
    g.fillRect(129, 29, 15, 4);

    //R5.00 Mix 1 Pedal.
    if (sldKnob[e_Mix2P1Enabled].getValue() < 1.0f)
        g.setColour(juce::Colour(0xFF000000));
    else
    {
        Level = 100 + ((sldKnob[e_Mix2P1L].getValue() + sldKnob[e_Mix2P1R].getValue()) * 77);
        g.setColour(juce::Colour(0, Level, 0));
    }
    g.fillRect(491, 30, 10, 4);

    //R5.00 Mix 2 Pedal.
    if (sldKnob[e_Mix2P2Enabled].getValue() < 1.0f)
        g.setColour(juce::Colour(0xFF000000));
    else
    {
        Level = 100 + ((sldKnob[e_Mix2P2L].getValue() + sldKnob[e_Mix2P2R].getValue()) * 77);
        g.setColour(juce::Colour(0, Level, 0));
    }
    g.fillRect(491, 72, 10, 4);
}


void MakoDist01AudioProcessorEditor::cbPedalChanged1()
{
    makoProcessor.Setting_Last[e_P1Mode] = -1;
    cbPedalChanged(1);
}
void MakoDist01AudioProcessorEditor::cbPedalChanged2()
{
    makoProcessor.Setting_Last[e_P2Mode] = -1;
    cbPedalChanged(2);
}
void MakoDist01AudioProcessorEditor::cbPedalChanged3()
{
    makoProcessor.Setting_Last[e_P3Mode] = -1;
    cbPedalChanged(3);
}
void MakoDist01AudioProcessorEditor::cbPedalChanged4()
{
    makoProcessor.Setting_Last[e_P4Mode] = -1;
    cbPedalChanged(4);
}
void MakoDist01AudioProcessorEditor::cbPedalChanged5()
{
    makoProcessor.Setting_Last[e_P5Mode] = -1;
    cbPedalChanged(5);
}
void MakoDist01AudioProcessorEditor::cbPedalChanged6()
{
    makoProcessor.Setting_Last[e_P6Mode] = -1;
    cbPedalChanged(6);
}
void MakoDist01AudioProcessorEditor::cbPedalChanged7()
{
    makoProcessor.Setting_Last[e_P7Mode] = -1;
    cbPedalChanged(7);
}
void MakoDist01AudioProcessorEditor::cbPedalChanged8()
{
    makoProcessor.Setting_Last[e_P8Mode] = -1;
    cbPedalChanged(8);
}

//R5.00 Handle PEDAL mouse clicks in the signal path area.
void MakoDist01AudioProcessorEditor::cbPedal_UpdateSelection(int button, int idx, int editmode)
{
    //R4.00 Calc starting index into Setting/Knob array.
    int id = e_P1Mode + ((idx - 1) * 20);     
    int tMode = *makoProcessor.Setting[id];
    if ((tMode < 1) || (PedalsMax < tMode)) tMode = 1;
        
    if (button == 1)
    {
        editMode = editmode;
    
        //R5.00 Reset the Pedal indicator LED.
        labPedInd.setColour(juce::Label::backgroundColourId, juce::Colour(0xFF000000));        

        //R5.00 Set all pedals to invisible and reset the Indicator flag.
        for (int t = 1; t < e_PedalCnt; t++)
        {
            cbPedal[t].setVisible(false);
            makoProcessor.IndicatorLast[t] = 0;
        }
        switch (editMode)
        {
        case EM_Ped1:cbPedal[1].setVisible(true); break;
        case EM_Ped2:cbPedal[2].setVisible(true); break;
        case EM_Ped3:cbPedal[3].setVisible(true); break;
        case EM_Ped4:cbPedal[4].setVisible(true); break;
        case EM_Ped5:cbPedal[5].setVisible(true); break;
        case EM_Ped6:cbPedal[6].setVisible(true); break;
        case EM_Ped7:cbPedal[7].setVisible(true); break;
        case EM_Ped8:cbPedal[8].setVisible(true); break;
        }
    }

    //R5.00 Check for ON/OFF toggle - Right Click.
    if ((tMode != 1) && (button == 2))
    {                
        float tF = sldKnob[id + 1].getValue();

        if (.5f < tF)
            sldKnob[id + 1].setValue(0.0);
        else
            sldKnob[id + 1].setValue(1.0);

        tF = sldKnob[id + 1].getValue();
    }

    repaint();
}

//R5.00 Draw the pedal backgrounds and overlay GFX.
void MakoDist01AudioProcessorEditor::PedalKnob_Draw(juce::Graphics& g, int idx)
{
    if (!PLook[idx].Style) return;

    int Y;
    int id = e_P1Mode + ((idx - 1) * 20);
    juce::ColourGradient ColGrad;
    juce::Colour ColG;
    bool DoBack = true;

    //R4.00 Draw a color indicator to help user see which pedal is being edited.
    if (PLook[idx].Style)
    {
        switch (PLook[idx].Style)
        {
        case 1: ColG = juce::Colour(0xFFF3690D); g.drawImageAt(img_Panel_01_Orange, 116, 109); DoBack = false; break;  //R5.00 ORANGE - Distortions
        case 2: ColG = juce::Colour(0xFF838A36); g.drawImageAt(img_Panel_01_Green, 116, 109); DoBack = false; break;   //R5.00 GREEN - ODs
        case 3: ColG = juce::Colour(0xFFC13F70); g.drawImageAt(img_Panel_01_Pink, 116, 109); DoBack = false; break;    //R5.00 PINK - Compressors
        case 4: ColG = juce::Colour(0xFFAA9A82); g.drawImageAt(img_Panel_01_AmpSim, 116, 109); DoBack = false; break;  //R5.00 Amplifier
        case 5: ColG = juce::Colour(0xFFA0A0A0); g.drawImageAt(img_Panel_01_SpkrSim, 116, 109); DoBack = false; break; //R5.00 Speaker.
        case 6: ColG = juce::Colour(0xFFE1AD1F); g.drawImageAt(img_Panel_01_Yellow, 116, 109); DoBack = false; break;  //R5.00 YELLOW - EQ and Dists
        case 7: ColG = juce::Colour(0xFF8972B2); g.drawImageAt(img_Panel_01_Purple, 116, 109); DoBack = false; break;  //R5.00 PURPLEW - Fuzz and Bronzer.
        case 8: ColG = juce::Colour(0xFFC0C0C0); g.drawImageAt(img_Panel_01_White, 116, 109); DoBack = false; break;   //R5.00 WHITE - Gate.
        case 9: ColG = juce::Colour(0xFFC0C0C0); g.drawImageAt(img_Panel_01_Grey, 116, 109); DoBack = false; break;    //R5.00 GREY - Dist.
        case 10: ColG = juce::Colour(0xFFC0C0C0); g.drawImageAt(img_Panel_01_Azure, 116, 109); DoBack = false; break;  //R5.00 Azure - Swell Attack.
        case 11: ColG = juce::Colour(0xFFC0C0C0); g.drawImageAt(img_Panel_01_Red, 116, 109); DoBack = false; break;    //R5.00 Red - .
        }        
        
        if (DoBack) Paint_Back3(g, ColG, juce::Colour(0xFF000000));            
    }

    switch (PLook[idx].Gfx_Extra)
    {
    case 1: //R5.00 Vertical Gradient Rect.
        g.setGradientFill(juce::ColourGradient(PLook[idx].ColBack1, 0.0f, PLook[idx].y, PLook[idx].ColBack2, 0.0f, PLook[idx].y + PLook[idx].height, false));
        g.fillRoundedRectangle(PLook[idx].x, PLook[idx].y, PLook[idx].width, PLook[idx].height, PLook[idx].radius);
        break;
    case 2: //R5.00 Horizontal Gradient Rect.
        g.setGradientFill(juce::ColourGradient(PLook[idx].ColBack1, PLook[idx].x, 0.0f, PLook[idx].ColBack2, PLook[idx].x + PLook[idx].width, 0.0f, false));
        g.fillRoundedRectangle(PLook[idx].x, PLook[idx].y, PLook[idx].width, PLook[idx].height, PLook[idx].radius);
        break;
    case 3: //R5.00 Diagonal Gradient Rect.
        g.setGradientFill(juce::ColourGradient(PLook[idx].ColBack1, PLook[idx].x, PLook[idx].y, PLook[idx].ColBack2, PLook[idx].x + PLook[idx].width, PLook[idx].y + PLook[idx].height, false));
        g.fillRoundedRectangle(PLook[idx].x, PLook[idx].y, PLook[idx].width, PLook[idx].height, PLook[idx].radius);
        break;
    case 4: //R5.00 Diagonal Gradient Rect Line.
        g.setColour(PLook[idx].ColBack1);
        g.drawRoundedRectangle(PLook[idx].x, PLook[idx].y, PLook[idx].width, PLook[idx].height, PLook[idx].radius, 2.0f);
        break;
    }
   
    //R4.00 Loop thru all DEFINED knobs and draw them.
    g.setFont(12.0f);
    for (int t = 1; t < e_PedalVarCnt; t++)
    {
        //R4.00 Knob Y position is used for Active or not.
        Y = sldKnob[id + t].getPosition().y;
        if (0 < Y)
        {
            g.setColour(PLook[idx].ColText2);
            g.drawText(sldKnob[id + t].getTitle(), sldKnob[id + t].getPosition().x + 1, sldKnob[id + t].getPosition().y - 14, 70, 15, juce::Justification::centred, 0);
            g.setColour(PLook[idx].ColText1);
            g.drawText(sldKnob[id + t].getTitle(), sldKnob[id + t].getPosition().x, sldKnob[id + t].getPosition().y - 15, 70, 15, juce::Justification::centred, 0);
            sldKnob[id + t].setVisible(true);
        }
    }

    //R4.00 Draw the D,+,-,? extension buttons.
    for (int t = 0; t < 11; t++)
    {
        if (PedExt[idx][t].Enabled) g.drawImageAt(img_SldExten, PedExt[idx][t].x1, PedExt[idx][t].y1);
    }
}

//R5.00 Mako OD OverDrive
void MakoDist01AudioProcessorEditor::PedalKnob_01_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);
   
    PLook_Set(idx, 2, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 240.0f, 175.0f, 430.0f, 16.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 240, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010));
    KNOB_DefinePosition(id + 4, 310, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010));
    KNOB_DefinePosition(id + 7, 380, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); 
    KNOB_DefinePosition(id + 5, 450, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010));
    KNOB_DefinePosition(id + 6, 520, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010));
    KNOB_DefinePosition(id + 2, 590, 190, 70, 75, "", true); sldKnob[id + 2].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010));
        
    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Low(4)");
    sldKnob[id + 7].setTitle("Mid");
    sldKnob[id + 5].setTitle("High(5)");
    sldKnob[id + 6].setTitle("Drive(6)");
    sldKnob[id + 2].setTitle("Mix");
        
    PedVal_Fill(id + 3, 0.0f, 1.0f,   0, false);
    PedVal_Fill(id + 4, 0.0f, 1.0f,   0, false);
    PedVal_Fill(id + 7, 0.0f, 1.0f,   0, false);
    PedVal_Fill(id + 5, 0.0f, 1.0f,   0, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f,   0, false);
    PedVal_Fill(id + 2, 0.0f, 100.0f, 2, true);
    
    PED_Extension_Set(idx, 0, id + 3, 266, .4f);
    PED_Extension_Set(idx, 1, id + 4, 266, .5f);
    PED_Extension_Set(idx, 2, id + 7, 266, .5f);
    PED_Extension_Set(idx, 3, id + 5, 266, .5f);
    PED_Extension_Set(idx, 4, id + 6, 266, .25f);
    PED_Extension_Set(idx, 5, id + 2, 266, .0f);
        
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[1].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[1].Help[4];
    HelpString[id + 7] = &PedalKnobHelp[1].Help[7];
    HelpString[id + 5] = &PedalKnobHelp[1].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[1].Help[6];
    HelpString[id + 2] = &PedalKnobHelp[1].Help[2];

}

//R5.00 DISTORTY
void MakoDist01AudioProcessorEditor::PedalKnob_02_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 11, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF202020), 200.0f, 175.0f, 500.0f, 110.0f, 8.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 215, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); //Vol
    KNOB_DefinePosition(id + 4, 295, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); //Mid F
    KNOB_DefinePosition(id + 5, 375, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); //Mid
    KNOB_DefinePosition(id + 6, 455, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); //Mid Q
    KNOB_DefinePosition(id + 7, 535, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); //Hi Cut
    KNOB_DefinePosition(id + 8, 615, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); //Drive

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Mid F (4)");
    sldKnob[id + 5].setTitle("Mid (5)");
    sldKnob[id + 6].setTitle("Mid Q (6)");     
    sldKnob[id + 7].setTitle("Hi Cut (7)");
    sldKnob[id + 8].setTitle("Drive 1 (8)");
    
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 400.0f, 1000.0f, 1, true);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 0.1f, 2.9f, 0, false);
    PedVal_Fill(id + 7, 2000.0f, 5000.0f, 1, true);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .4f);
    PED_Extension_Set(idx, 1, id + 4, 266, .4f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .3f);
    PED_Extension_Set(idx, 4, id + 7, 266, .3f);
    PED_Extension_Set(idx, 5, id + 8, 266, .2f);    

    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[2].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[2].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[2].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[2].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[2].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[2].Help[8];
}

//R5.00 SPACE FUZZ
void MakoDist01AudioProcessorEditor::PedalKnob_03_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 7, 0, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 195.0f, 175.0f, 525.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true); //On/Off
    KNOB_DefinePosition(id + 3, 195, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Gain 
    KNOB_DefinePosition(id + 4, 270, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Bass
    KNOB_DefinePosition(id + 5, 345, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Hi Cut
    KNOB_DefinePosition(id + 6, 420, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Drive
    KNOB_DefinePosition(id + 2, 495, 190, 70, 75, "", true); sldKnob[id + 2].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Fizz Mix    
    KNOB_DefinePosition(id + 9, 570, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Fizz Ducking
    KNOB_DefinePosition(id + 8, 645, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Clean Mix

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Bass (4)");
    sldKnob[id + 5].setTitle("Hi Cut (5)");
    sldKnob[id + 6].setTitle("Drive (6)");
    sldKnob[id + 2].setTitle("Fizz Mix");    
    sldKnob[id + 9].setTitle("Fizz Duck (9)");
    sldKnob[id + 8].setTitle("Clean Mix (8)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 80.0f, 400.0f, 1, true);    
    PedVal_Fill(id + 5, 2000.0f, 5000.0f, 1, true);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 2, 0.0f, 100.0f, 2, true);     //%
    PedVal_Fill(id + 9, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 100.0f, 2, true);     //%

    PED_Extension_Set(idx, 0, id + 3, 266, .4f);
    PED_Extension_Set(idx, 1, id + 4, 266, .4f);
    PED_Extension_Set(idx, 2, id + 5, 266, .08f);
    PED_Extension_Set(idx, 3, id + 6, 266, .2f);
    PED_Extension_Set(idx, 4, id + 2, 266, .7f);
    PED_Extension_Set(idx, 5, id + 9, 266, .6f);
    PED_Extension_Set(idx, 6, id + 8, 266, .0f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 2] = &PedalKnobHelp[3].Help[2];
    HelpString[id + 3] = &PedalKnobHelp[3].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[3].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[3].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[3].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[3].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[3].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[3].Help[9];
}

//R5.00 Chimera
void MakoDist01AudioProcessorEditor::PedalKnob_04_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 2, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 215.0f, 175.0f, 485.0f, 110.0f, 12.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true); //on/off
    KNOB_DefinePosition(id + 3, 230, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Vol
    KNOB_DefinePosition(id + 4, 315, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Low
    KNOB_DefinePosition(id + 5, 385, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Drive
    KNOB_DefinePosition(id + 6, 460, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Hi
    KNOB_DefinePosition(id + 7, 530, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Drive 2
    KNOB_DefinePosition(id + 8, 615, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Mix

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Low (4)");
    sldKnob[id + 5].setTitle("Lo Drv (5)");
    sldKnob[id + 6].setTitle("High (6)");
    sldKnob[id + 7].setTitle("Hi Drv (7)");
    sldKnob[id + 8].setTitle("Mix (8)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 100.0f, 500.0f, 1, true);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 500.0f, 2000.0f, 1, true);    
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);
    
    PED_Extension_Set(idx, 0, id + 3, 266, .4f);
    PED_Extension_Set(idx, 1, id + 4, 266, .1f);
    PED_Extension_Set(idx, 2, id + 5, 266, .15f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .3f);
    PED_Extension_Set(idx, 5, id + 8, 266, .0f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 2] = &PedalKnobHelp[4].Help[2];
    HelpString[id + 3] = &PedalKnobHelp[4].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[4].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[4].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[4].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[4].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[4].Help[8];
    
}

//R5.00 MAKO COMPRESSOR
void MakoDist01AudioProcessorEditor::PedalKnob_05_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 3, 0, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 195.0f, 175.0f, 525.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 140, 180, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F)); //Vol D 
    KNOB_DefinePosition(id + 5, 210, 180, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F)); //Attack
    KNOB_DefinePosition(id + 6, 280, 180, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F)); //Release
    KNOB_DefinePosition(id + 7, 350, 180, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F)); //Comp
    KNOB_DefinePosition(id + 8, 420, 180, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F)); //Ratio
    KNOB_DefinePosition(id + 4, 490, 180, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F)); //Drive
    KNOB_DefinePosition(id + 9, 560, 180, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F)); //LP 
    KNOB_DefinePosition(id + 10, 630, 180, 70, 75, "", true); sldKnob[id + 10].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F));//HP
    KNOB_DefinePosition(id + 11, 700, 180, 70, 75, "", true); sldKnob[id + 11].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F));//Mix
    
    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 5].setTitle("Attack (5)");
    sldKnob[id + 6].setTitle("Release (6)");
    sldKnob[id + 7].setTitle("Comp (7)");
    sldKnob[id + 8].setTitle("Ratio (8)");
    sldKnob[id + 4].setTitle("Drive (4)");
    sldKnob[id + 9].setTitle("Lo Pass (9)");
    sldKnob[id + 10].setTitle("Hi Pass (10)");
    sldKnob[id + 11].setTitle("Mix(11)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 9, 50.0f, 2000.0f, 1, true);
    PedVal_Fill(id + 10, 50.0f, 5000.0f, 1, true);
    PedVal_Fill(id + 11, 0.0f, 1.0f, .01f, false);

    PED_Extension_Set(idx, 0, id + 3, 256, .25f);
    PED_Extension_Set(idx, 1, id + 5, 256, .5f);
    PED_Extension_Set(idx, 2, id + 6, 256, .2f);
    PED_Extension_Set(idx, 3, id + 7, 256, .3f);
    PED_Extension_Set(idx, 4, id + 8, 256, .3f);
    PED_Extension_Set(idx, 5, id + 4, 256, .0f);
    PED_Extension_Set(idx, 6, id + 9, 256, 1.0f);
    PED_Extension_Set(idx, 7, id + 10, 256, .0f);
    PED_Extension_Set(idx, 8, id + 11, 256, .0f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[5].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[5].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[5].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[5].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[5].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[5].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[5].Help[9];
    HelpString[id + 10] = &PedalKnobHelp[5].Help[10];
    HelpString[id + 11] = &PedalKnobHelp[5].Help[11];
}

//R5.00 THE ZONE
void MakoDist01AudioProcessorEditor::PedalKnob_06_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 9, 0, juce::Colour(0xFFFF8000), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 182.0f, 175.0f, 545.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 195, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Vol 
    KNOB_DefinePosition(id + 4, 270, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Low
    KNOB_DefinePosition(id + 5, 345, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Mid
    KNOB_DefinePosition(id + 6, 420, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Mid Freq
    KNOB_DefinePosition(id + 7, 495, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //High
    KNOB_DefinePosition(id + 8, 570, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Drive
    KNOB_DefinePosition(id + 2, 645, 190, 70, 75, "", true); sldKnob[id + 2].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Mix
    
    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Low (4)");
    sldKnob[id + 5].setTitle("Mid (5)");
    sldKnob[id + 6].setTitle("Mid Freq (6)");
    sldKnob[id + 7].setTitle("High (7)");
    sldKnob[id + 8].setTitle("Drive (8)");
    sldKnob[id + 2].setTitle("Mix");
    
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 300.0f, 1000.0f, 1, true);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 2, 0.0f, 100.0f, 2, true);

    PED_Extension_Set(idx, 0, id + 3, 266, .35f);
    PED_Extension_Set(idx, 1, id + 4, 266, .6f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .4f);
    PED_Extension_Set(idx, 4, id + 7, 266, .5f);
    PED_Extension_Set(idx, 5, id + 8, 266, .2f);
    PED_Extension_Set(idx, 6, id + 2, 266, .2f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 2] = &PedalKnobHelp[6].Help[2];
    HelpString[id + 3] = &PedalKnobHelp[6].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[6].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[6].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[6].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[6].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[6].Help[8];

}

//R5.00 Synth Drive
void MakoDist01AudioProcessorEditor::PedalKnob_07_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 7, 0, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 195.0f, 175.0f, 525.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 220, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Gain 
    KNOB_DefinePosition(id + 4, 300, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Low
    KNOB_DefinePosition(id + 5, 380, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Hi
    KNOB_DefinePosition(id + 6, 460, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Drive 1
    KNOB_DefinePosition(id + 7, 540, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Effect sense
    KNOB_DefinePosition(id + 8, 620, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Mix

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Low (4)");
    sldKnob[id + 5].setTitle("High (5)");
    sldKnob[id + 6].setTitle("Drive (6)");
    sldKnob[id + 7].setTitle("Eff Sense (7)");
    sldKnob[id + 8].setTitle("Mix (8)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, -6.0f, 12.0f, 3, false);
    PedVal_Fill(id + 5, -6.0f, 12.0f, 3, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .5f);
    PED_Extension_Set(idx, 1, id + 4, 266, .5f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .5f);
    PED_Extension_Set(idx, 5, id + 8, 266, .0f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[7].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[7].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[7].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[7].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[7].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[7].Help[8];
    
}

//R5.00 BASIC FUZZ
void MakoDist01AudioProcessorEditor::PedalKnob_08_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);
    
    PLook_Set(idx, 7, 2, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0x40D0D0D0), juce::Colour(0x90404040), 230.0f, 170.0f, 450.0f, 120.0f, 8.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 240, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010));  //Vol 
    KNOB_DefinePosition(id + 4, 330, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010));  //Low
    KNOB_DefinePosition(id + 5, 420, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010));  //Drive 1
    KNOB_DefinePosition(id + 6, 510, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010));  //Hi
    KNOB_DefinePosition(id + 7, 600, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010));  //Drive 2

    sldKnob[id + 3].setTitle("Vol");      
    sldKnob[id + 4].setTitle("Bass (4)");   
    sldKnob[id + 5].setTitle("Fuzz (5)");
    sldKnob[id + 6].setTitle("Clean (6)");   
    sldKnob[id + 7].setTitle("Hi Cut (7)");
    
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .4f);
    PED_Extension_Set(idx, 1, id + 4, 266, .1f);
    PED_Extension_Set(idx, 2, id + 5, 266, .15f);
    PED_Extension_Set(idx, 3, id + 6, 266, .0f);
    PED_Extension_Set(idx, 4, id + 7, 266, .3f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[8].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[8].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[8].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[8].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[8].Help[7];
        
}

//R5.00 09 - Dist EQ 1
void MakoDist01AudioProcessorEditor::PedalKnob_09_Init(int idx)
{   
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 1, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF001030), juce::Colour(0xFF003090), 185.0f, 175.0f, 540.0f, 110.0f, 12.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true); //On/Off
    KNOB_DefinePosition(id + 3, 195, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000003)); //Vol 
    KNOB_DefinePosition(id + 4, 270, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000003)); //Low
    KNOB_DefinePosition(id + 5, 345, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000003)); //Low Mid
    KNOB_DefinePosition(id + 6, 420, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000003)); //High Mid
    KNOB_DefinePosition(id + 7, 495, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000003)); //High
    KNOB_DefinePosition(id + 8, 570, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000003)); //High cut
    KNOB_DefinePosition(id + 9, 645, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000003)); //Drive

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Low (4)");
    sldKnob[id + 5].setTitle("Low Mid (5)");
    sldKnob[id + 6].setTitle("High Mid (6)");
    sldKnob[id + 7].setTitle("High (7)");
    sldKnob[id + 8].setTitle("Hi Cut (8)");
    sldKnob[id + 9].setTitle("Drive (9)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 2000.0f, 10000.0f, 1, true);
    PedVal_Fill(id + 9, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .35f);
    PED_Extension_Set(idx, 1, id + 4, 266, .35f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .5f);
    PED_Extension_Set(idx, 5, id + 8, 266, 1.0f);
    PED_Extension_Set(idx, 6, id + 9, 266, .2f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[9].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[9].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[9].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[9].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[9].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[9].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[9].Help[9];
    
}

//R5.00 10 - OVERDRIVE EQ 1
void MakoDist01AudioProcessorEditor::PedalKnob_10_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);
    
    PLook_Set(idx, 2, 3, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF608060), juce::Colour(0xFF204020), 190.0f, 175.0f, 535.0f, 112.0f, 6.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true); //On/Off
    KNOB_DefinePosition(id + 3, 195, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Vol 
    KNOB_DefinePosition(id + 4, 260, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Low
    KNOB_DefinePosition(id + 5, 325, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Low Mid
    KNOB_DefinePosition(id + 6, 390, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //High Mid
    KNOB_DefinePosition(id + 7, 455, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //High
    KNOB_DefinePosition(id + 8, 520, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //High Cut
    KNOB_DefinePosition(id + 9, 585, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Drive
    KNOB_DefinePosition(id + 2, 650, 190, 70, 75, "", true); sldKnob[id + 2].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Mix

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("150 (4)");
    sldKnob[id + 5].setTitle("400 (5)"); 
    sldKnob[id + 6].setTitle("800 (6)");
    sldKnob[id + 7].setTitle("1200 (7)");
    sldKnob[id + 8].setTitle("5000 (8)");
    sldKnob[id + 9].setTitle("Drive (9)");
    sldKnob[id + 2].setTitle("Mix");      
      
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 5, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 6, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 7, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 8, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 9, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 2, 0.0f, 100.0f, 2, true);

    PED_Extension_Set(idx, 0, id + 3, 266, .7f);
    PED_Extension_Set(idx, 1, id + 4, 266, .5f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .5f);
    PED_Extension_Set(idx, 5, id + 8, 266, .5f);
    PED_Extension_Set(idx, 6, id + 9, 266, .1f);
    PED_Extension_Set(idx, 7, id + 2, 266, .0f);

    PedExt_CalcSize(idx);

    HelpString[id + 2] = &PedalKnobHelp[10].Help[2];
    HelpString[id + 3] = &PedalKnobHelp[10].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[10].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[10].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[10].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[10].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[10].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[10].Help[9];
}

//R5.00 11 BRIGHT COMP
void MakoDist01AudioProcessorEditor::PedalKnob_11_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 3, 0, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 195.0f, 175.0f, 525.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 285, 180, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000001)); //Vol D 
    KNOB_DefinePosition(id + 7, 375, 180, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000001)); //Comp
    KNOB_DefinePosition(id + 8, 465, 180, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000001)); //Ratio
    KNOB_DefinePosition(id + 11, 555, 180, 70, 75, "", true); sldKnob[id + 11].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000001));//Mix

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 7].setTitle("Comp (7)");
    sldKnob[id + 8].setTitle("Bright (8)");
    sldKnob[id + 11].setTitle("Mix(11)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 11, 0.0f, 1.0f, .01f, false);

    PED_Extension_Set(idx, 0, id + 3, 256, .25f);
    PED_Extension_Set(idx, 3, id + 7, 256, .3f);
    PED_Extension_Set(idx, 4, id + 8, 256, .3f);
    PED_Extension_Set(idx, 8, id + 11, 256, .0f);

    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[11].Help[3];
    HelpString[id + 7] = &PedalKnobHelp[11].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[11].Help[8];
    HelpString[id + 11] = &PedalKnobHelp[11].Help[11];
    
}

//R5.00 Howler
void MakoDist01AudioProcessorEditor::PedalKnob_12_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 8, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF802000), juce::Colour(0xFF401000), 230.0f, 175.0f, 455.0f, 110.0f, 12.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 235, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005));  //Vol 
    KNOB_DefinePosition(id + 4, 310, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005));  //Mid
    KNOB_DefinePosition(id + 5, 385, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005));  //Drive 2
    KNOB_DefinePosition(id + 6, 460, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005));  //Hi Cut
    KNOB_DefinePosition(id + 7, 535, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005));  //Drive 1
    KNOB_DefinePosition(id + 8, 610, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005));  //Voice

    sldKnob[id + 3].setTitle("Vol");         
    sldKnob[id + 4].setTitle("Mid (4)");     
    sldKnob[id + 5].setTitle("Mid Drive (5)"); 
    sldKnob[id + 6].setTitle("Hi Cut (6)");  
    sldKnob[id + 7].setTitle("Drive (7)"); 
    sldKnob[id + 8].setTitle("Voice (8)");   

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 500.0f, 1000.0f, 1, true);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 2000.0f, 10000.0f, 1, true);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);    

    PED_Extension_Set(idx, 0, id + 3, 266, .4f);
    PED_Extension_Set(idx, 1, id + 4, 266, .3f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, 1.0f);
    PED_Extension_Set(idx, 4, id + 7, 266, .4f);
    PED_Extension_Set(idx, 5, id + 8, 266, .4f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[12].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[12].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[12].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[12].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[12].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[12].Help[8];
    
}

//R5.00 MD2 OG AMP - Distorty2
void MakoDist01AudioProcessorEditor::PedalKnob_13_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);
        
    PLook_Set(idx, 4, 0, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF606060), juce::Colour(0xFF202020), 215.0f, 175.0f, 472.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 215, 165, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));
    KNOB_DefinePosition(id + 4, 295, 165, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));
    KNOB_DefinePosition(id + 5, 375, 165, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));
    KNOB_DefinePosition(id + 6, 455, 165, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));
    KNOB_DefinePosition(id + 7, 535, 165, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));
    KNOB_DefinePosition(id + 8, 615, 165, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));
    
    sldKnob[id + 3].setTitle("Vol");         
    sldKnob[id + 4].setTitle("Lo Cut (4)");  
    sldKnob[id + 5].setTitle("Mid F (5)");    
    sldKnob[id + 6].setTitle("Mid (6)");      
    sldKnob[id + 7].setTitle("Hi Cut (7)");  
    sldKnob[id + 8].setTitle("Drive (8)");   
    
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 20.0f, 500.0f, 1, true);
    PedVal_Fill(id + 5, 500.0f, 1000.0f, 1, true);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 2000.0f, 5000.0f, 1, true);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 241, .5f);
    PED_Extension_Set(idx, 1, id + 4, 241, .26f);
    PED_Extension_Set(idx, 2, id + 5, 241, .4f);
    PED_Extension_Set(idx, 3, id + 6, 241, .7f);
    PED_Extension_Set(idx, 4, id + 7, 241, .4f);
    PED_Extension_Set(idx, 5, id + 8, 241, .3f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[13].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[13].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[13].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[13].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[13].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[13].Help[8];

}

//R2.22 DIST EQ 3
void MakoDist01AudioProcessorEditor::PedalKnob_14_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    //PLook_Set(idx, 11, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF909090), juce::Colour(0xFF606060), 190.0f, 175.0f, 535.0f, 110.0f, 8.0f);
    PLook_Set(idx, 11, 4, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF909090), juce::Colour(0xFF606060), 193.0f, 173.0f, 527.0f, 113.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 197, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x000000B)); //Gain 
    KNOB_DefinePosition(id + 4, 272, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x000000B)); //Lo Cut
    KNOB_DefinePosition(id + 5, 347, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x000000B)); //Mid
    KNOB_DefinePosition(id + 6, 422, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x000000B)); //High
    KNOB_DefinePosition(id + 7, 497, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x000000B)); //Hi Cut
    KNOB_DefinePosition(id + 8, 572, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x000000B)); //Drive 1
    KNOB_DefinePosition(id + 2, 647, 190, 70, 75, "", true); sldKnob[id + 2].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x000000B)); //Mix

    sldKnob[id + 3].setTitle("Vol");      
    sldKnob[id + 4].setTitle("Lo Cut (4)");
    sldKnob[id + 5].setTitle("Mid (5)");    
    sldKnob[id + 6].setTitle("High (6)");   
    sldKnob[id + 7].setTitle("Hi Cut (7)"); 
    sldKnob[id + 8].setTitle("Drive (8)"); 
    sldKnob[id + 2].setTitle("Mix (2)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 20.0f, 500.0f, 1, true);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 2000.0f, 10000.0f, 1, true);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);    
    PedVal_Fill(id + 2, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .2f);
    PED_Extension_Set(idx, 1, id + 4, 266, .12f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .25f);
    PED_Extension_Set(idx, 5, id + 8, 266, .25f);
    PED_Extension_Set(idx, 6, id + 2, 266, .0f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[14].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[14].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[14].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[14].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[14].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[14].Help[8];

}

//R5.00 AMP ENHANCER - Thump, Air and Power.
void MakoDist01AudioProcessorEditor::PedalKnob_15_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 9, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF808080), juce::Colour(0xFF404040), 225.0f, 175.0f, 470.0f, 110.0f, 12.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 235, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //11 Gain 
    KNOB_DefinePosition(id + 4, 315, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //Freq 1 - Lo
    KNOB_DefinePosition(id + 5, 385, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //Drive 1
    KNOB_DefinePosition(id + 6, 465, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //Freq 2 - Hi
    KNOB_DefinePosition(id + 7, 535, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //Drive 2
    KNOB_DefinePosition(id + 8, 615, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //Power
    
    sldKnob[id + 3].setTitle("Vol");       
    sldKnob[id + 4].setTitle("Low (4)");    
    sldKnob[id + 5].setTitle("Low Drv (5)");
    sldKnob[id + 6].setTitle("High (6)");   
    sldKnob[id + 7].setTitle("High Drv (7)");
    sldKnob[id + 8].setTitle("Power (8)");
    
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 50.0f, 250.0f, 1, true);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 500.0f, 2500.0f, 1, true);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .35f);
    PED_Extension_Set(idx, 1, id + 4, 266, .4f);
    PED_Extension_Set(idx, 2, id + 5, 266, .1f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .15f);
    PED_Extension_Set(idx, 5, id + 8, 266, .15f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[15].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[15].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[15].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[15].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[15].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[15].Help[8];
    
}

//R2.10 SIMPLE OD
void MakoDist01AudioProcessorEditor::PedalKnob_16_Init(int idx)
{   
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 2, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF600060), juce::Colour(0xFF403040), juce::Colour(0xFF805080), 240.0f, 175.0f, 430.0f, 110.0f, 8.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 245, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Vol 
    KNOB_DefinePosition(id + 4, 315, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Mid
    KNOB_DefinePosition(id + 5, 385, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Voice
    KNOB_DefinePosition(id + 6, 455, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Drive
    KNOB_DefinePosition(id + 7, 525, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Sing
    KNOB_DefinePosition(id + 8, 595, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Boom

    sldKnob[id + 3].setTitle("Vol");        
    sldKnob[id + 4].setTitle("Voice (4)");    
    sldKnob[id + 5].setTitle("Wah (5)");  
    sldKnob[id + 6].setTitle("Drive (6)");  
    sldKnob[id + 7].setTitle("Sing (7)");  
    sldKnob[id + 8].setTitle("Boom (8)");
    
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 100.0f, 2900.0f, 1, true);
    PedVal_Fill(id + 5, 0.1f, 1.25f, 0, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .4f);
    PED_Extension_Set(idx, 1, id + 4, 266, .28f);
    PED_Extension_Set(idx, 2, id + 5, 266, .19f);
    PED_Extension_Set(idx, 3, id + 6, 266, .2f);
    PED_Extension_Set(idx, 4, id + 7, 266, .0f);    
    PED_Extension_Set(idx, 5, id + 8, 266, .0f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[16].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[16].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[16].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[16].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[16].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[16].Help[8];

}

//R2.15 70s CRUNCH
void MakoDist01AudioProcessorEditor::PedalKnob_17_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 11, 0, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFFC0C0C0), juce::Colour(0xFF606060), 195.0f, 175.0f, 525.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 175, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011)); //Vol 
    KNOB_DefinePosition(id + 4, 245, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011)); //Low
    KNOB_DefinePosition(id + 5, 315, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011)); //Mid
    KNOB_DefinePosition(id + 6, 385, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011)); //Mid
    KNOB_DefinePosition(id + 7, 455, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011)); //High
    KNOB_DefinePosition(id + 8, 525, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011)); //Drive 1
    KNOB_DefinePosition(id + 2, 595, 190, 70, 75, "", true); sldKnob[id + 2].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011)); //Mix
    KNOB_DefinePosition(id + 9, 665, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011)); //Hi Cut

    sldKnob[id + 3].setTitle("Vol");        
    sldKnob[id + 4].setTitle("Low (4)");       
    sldKnob[id + 5].setTitle("Lo Mid (5)");  
    sldKnob[id + 6].setTitle("Hi Mid (6)");  
    sldKnob[id + 7].setTitle("Hi (7)");      
    sldKnob[id + 8].setTitle("Drive (8)");     
    sldKnob[id + 2].setTitle("Mix");          
    sldKnob[id + 9].setTitle("Hi Cut (9)");   

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 2, 0.0f, 100.0f, 2, true);
    PedVal_Fill(id + 9, 2000.0f, 10000.0f, 1, true);

    PED_Extension_Set(idx, 0, id + 3, 266, .35f);
    PED_Extension_Set(idx, 1, id + 4, 266, .7f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .5f);
    PED_Extension_Set(idx, 5, id + 8, 266, .1f);
    PED_Extension_Set(idx, 6, id + 2, 266, .6f);
    PED_Extension_Set(idx, 7, id + 9, 266, 1.0f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 2] = &PedalKnobHelp[17].Help[2];
    HelpString[id + 3] = &PedalKnobHelp[17].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[17].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[17].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[17].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[17].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[17].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[17].Help[9];

}

//R5.00 BASS BRONZER
void MakoDist01AudioProcessorEditor::PedalKnob_18_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 7, 4, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFFDD893E), juce::Colour(0xFF8B502B), 205.0f, 173.0f, 503.0f, 113.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 208, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //Gain 
    KNOB_DefinePosition(id + 4, 298, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //Low F
    KNOB_DefinePosition(id + 5, 373, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //Low
    KNOB_DefinePosition(id + 6, 468, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //High F
    KNOB_DefinePosition(id + 7, 543, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //High
    KNOB_DefinePosition(id + 2, 633, 190, 70, 75, "", true); sldKnob[id + 2].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //Mix

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Low F (4)"); 
    sldKnob[id + 5].setTitle("Low (5)");
    sldKnob[id + 6].setTitle("High F (6)"); 
    sldKnob[id + 7].setTitle("High (7)");
    sldKnob[id + 2].setTitle("Mix"); 

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 50.0f, 450.0f, 1, true);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 500.0f, 3500.0f, 1, true);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);    
    PedVal_Fill(id + 2, 0.0f, 100.0f, 2, true);    

    PED_Extension_Set(idx, 0, id + 3, 266, .4f);
    PED_Extension_Set(idx, 1, id + 4, 266, .1f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .2f);
    PED_Extension_Set(idx, 4, id + 7, 266, .3f);
    PED_Extension_Set(idx, 5, id + 2, 266, .25f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 2] = &PedalKnobHelp[18].Help[2];
    HelpString[id + 3] = &PedalKnobHelp[18].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[18].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[18].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[18].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[18].Help[7];

}

//R4.00 Thrasher.
void MakoDist01AudioProcessorEditor::PedalKnob_19_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 1, 2, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF604020), juce::Colour(0xFF201000), 187.0f, 175.0f, 535.0f, 110.0f, 12.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 192, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Gain 
    KNOB_DefinePosition(id + 4, 257, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Low
    KNOB_DefinePosition(id + 5, 322, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Mid
    KNOB_DefinePosition(id + 6, 387, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Voice
    KNOB_DefinePosition(id + 7, 452, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //High
    KNOB_DefinePosition(id + 8, 517, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //High Cut
    KNOB_DefinePosition(id + 9, 582, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Drive 1
    KNOB_DefinePosition(id + 2, 647, 190, 70, 75, "", true); sldKnob[id + 2].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //MIX
    
    sldKnob[id + 3].setTitle("Vol");  
    sldKnob[id + 4].setTitle("Low (4)");
    sldKnob[id + 5].setTitle("Mid (5)"); 
    sldKnob[id + 6].setTitle("Voice (6)");
    sldKnob[id + 7].setTitle("High (7)"); 
    sldKnob[id + 8].setTitle("Hi Cut (8)");  
    sldKnob[id + 9].setTitle("Drive (9)");   
    sldKnob[id + 2].setTitle("Mix");      
     
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 5, 200.0f, 2000.0f, 1, true);
    PedVal_Fill(id + 6, 0.1f, 1.3f, 0, false);
    PedVal_Fill(id + 7, 800.0f, 1000.0f, 1, true);
    PedVal_Fill(id + 8, 2000.0f, 5000.0f, 1, true);
    PedVal_Fill(id + 9, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 2, 0.0f, 100.0f, 2, true);

    PED_Extension_Set(idx, 0, id + 3, 266, .4f);
    PED_Extension_Set(idx, 1, id + 4, 266, .7f);
    PED_Extension_Set(idx, 2, id + 5, 266, .3f);
    PED_Extension_Set(idx, 3, id + 6, 266, .3f);
    PED_Extension_Set(idx, 4, id + 7, 266, .5f);
    PED_Extension_Set(idx, 5, id + 8, 266, .25f);
    PED_Extension_Set(idx, 6, id + 9, 266, .3f);
    PED_Extension_Set(idx, 7, id + 2, 266, .0f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 2] = &PedalKnobHelp[19].Help[2];
    HelpString[id + 3] = &PedalKnobHelp[19].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[19].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[19].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[19].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[19].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[19].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[19].Help[9];

}

//R2.21 Chimera+
void MakoDist01AudioProcessorEditor::PedalKnob_20_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 2, 3, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF504840), juce::Colour(0xFF201814), 215.0f, 175.0f, 485.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 220, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Gain 
    KNOB_DefinePosition(id + 4, 305, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Low 1
    KNOB_DefinePosition(id + 5, 365, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Drive 1
    KNOB_DefinePosition(id + 6, 435, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Mid 2
    KNOB_DefinePosition(id + 7, 495, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Drive 2
    KNOB_DefinePosition(id + 8, 565, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //High
    KNOB_DefinePosition(id + 9, 625, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Drive 3
    
    sldKnob[id + 3].setTitle("Vol");    
    sldKnob[id + 4].setTitle("Low (4)"); 
    sldKnob[id + 5].setTitle("Low Drive (5)");
    sldKnob[id + 6].setTitle("Mid (6)");    
    sldKnob[id + 7].setTitle("Mid Drv (7)");
    sldKnob[id + 8].setTitle("High (8)");   
    sldKnob[id + 9].setTitle("High Drv (9)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 100.0f, 500.0f, 1, true);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 200.0f, 1000.0f, 1, true);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 500.0f, 2000.0f, 1, true);
    PedVal_Fill(id + 9, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .4f);
    PED_Extension_Set(idx, 1, id + 4, 266, .1f);
    PED_Extension_Set(idx, 2, id + 5, 266, .15f);
    PED_Extension_Set(idx, 3, id + 6, 266, .7f);
    PED_Extension_Set(idx, 4, id + 7, 266, .9f);
    PED_Extension_Set(idx, 5, id + 8, 266, .5f);
    PED_Extension_Set(idx, 6, id + 9, 266, .3f);    
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[20].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[20].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[20].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[20].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[20].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[20].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[20].Help[9];

}

//R4.00 FANGORN
void MakoDist01AudioProcessorEditor::PedalKnob_21_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 1, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF002000), juce::Colour(0xFF005000), 202.0f, 175.0f, 505.0f, 110.0f, 16.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 210, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Vol
    KNOB_DefinePosition(id + 4, 280, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Lo
    KNOB_DefinePosition(id + 5, 350, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Bass 
    KNOB_DefinePosition(id + 6, 420, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Mid
    KNOB_DefinePosition(id + 7, 490, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Mid Boost 
    KNOB_DefinePosition(id + 8, 560, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Treble
    KNOB_DefinePosition(id + 9, 630, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012)); //Drive

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Lo Cut (4)");
    sldKnob[id + 5].setTitle("Bass (5)");
    sldKnob[id + 6].setTitle("Mid F (6)");
    sldKnob[id + 7].setTitle("Mid (7)");    
    sldKnob[id + 8].setTitle("Treble (8)");
    sldKnob[id + 9].setTitle("Drive (9)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 20.0f, 500.0f, 1, true);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 400.0f, 1000.0f, 1, true);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 9, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .3f);
    PED_Extension_Set(idx, 1, id + 4, 266, .26f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .5f);
    PED_Extension_Set(idx, 5, id + 8, 266, .5f);
    PED_Extension_Set(idx, 6, id + 9, 266, .5f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[21].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[21].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[21].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[21].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[21].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[21].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[21].Help[9];

}

//R5.00 Speaker Simulator.
void MakoDist01AudioProcessorEditor::PedalKnob_22_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 5, 0, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 182.0f, 175.0f, 545.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 177, 180, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000002));//B
    KNOB_DefinePosition(id + 4, 247, 180, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000002));
    KNOB_DefinePosition(id + 5, 317, 180, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000002));
    KNOB_DefinePosition(id + 6, 387, 180, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000002));
    KNOB_DefinePosition(id + 7, 457, 180, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000002));
    KNOB_DefinePosition(id + 8, 527, 180, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000002));
    KNOB_DefinePosition(id + 9, 597, 180, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000002));
    KNOB_DefinePosition(id + 10, 667, 180, 70, 75, "", true); sldKnob[id + 10].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000002)); 

    sldKnob[id + 3].setTitle("Vol"); 
    sldKnob[id + 4].setTitle("Lo Cut (4)"); 
    sldKnob[id + 5].setTitle("Bass (5)"); 
    sldKnob[id + 6].setTitle("Mid Freq (6)");
    sldKnob[id + 7].setTitle("Mid (7)");
    sldKnob[id + 8].setTitle("High (8)"); 
    sldKnob[id + 9].setTitle("High Cut (9)");
    sldKnob[id + 10].setTitle("Drive (10)");
    
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 20.0f, 200.0f, 1, true);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 200.0f, 1500.0f, 1, true);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 9, 2000.0f, 10000.0f, 1, true);
    PedVal_Fill(id + 10, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 256, .6f);
    PED_Extension_Set(idx, 1, id + 4, 256, .0f);
    PED_Extension_Set(idx, 2, id + 5, 256, .5f);
    PED_Extension_Set(idx, 3, id + 6, 256, .24f);
    PED_Extension_Set(idx, 4, id + 7, 256, .2f);
    PED_Extension_Set(idx, 5, id + 8, 256, .5f);
    PED_Extension_Set(idx, 6, id + 9, 256, .15f);
    PED_Extension_Set(idx, 7, id + 10, 256, .1f);

    PedExt[idx][0].Enabled = true; PedExt[idx][0].x1 = Knob_Pos[id + 3].x; PedExt[idx][0].y1 = 256; PedExt[idx][0].SldIndex = id + 3; PedExt[idx][0].Default = .6f;
    PedExt[idx][1].Enabled = true; PedExt[idx][1].x1 = Knob_Pos[id + 4].x; PedExt[idx][1].y1 = 256; PedExt[idx][1].SldIndex = id + 4; PedExt[idx][1].Default = .0f;
    PedExt[idx][2].Enabled = true; PedExt[idx][2].x1 = Knob_Pos[id + 5].x; PedExt[idx][2].y1 = 256; PedExt[idx][2].SldIndex = id + 5; PedExt[idx][2].Default = .50f;
    PedExt[idx][3].Enabled = true; PedExt[idx][3].x1 = Knob_Pos[id + 6].x; PedExt[idx][3].y1 = 256; PedExt[idx][3].SldIndex = id + 6; PedExt[idx][3].Default = .24f;
    PedExt[idx][4].Enabled = true; PedExt[idx][4].x1 = Knob_Pos[id + 7].x; PedExt[idx][4].y1 = 256; PedExt[idx][4].SldIndex = id + 7; PedExt[idx][4].Default = .2f;
    PedExt[idx][5].Enabled = true; PedExt[idx][5].x1 = Knob_Pos[id + 8].x; PedExt[idx][5].y1 = 256; PedExt[idx][5].SldIndex = id + 8; PedExt[idx][5].Default = .50f;
    PedExt[idx][6].Enabled = true; PedExt[idx][6].x1 = Knob_Pos[id + 9].x; PedExt[idx][6].y1 = 256; PedExt[idx][6].SldIndex = id + 9; PedExt[idx][6].Default = .15f;
    PedExt[idx][7].Enabled = true; PedExt[idx][7].x1 = Knob_Pos[id + 10].x; PedExt[idx][7].y1 = 256; PedExt[idx][7].SldIndex = id + 10; PedExt[idx][7].Default = .1f;
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[22].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[22].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[22].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[22].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[22].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[22].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[22].Help[9];
    HelpString[id + 10] = &PedalKnobHelp[22].Help[10];
}

//R4.00 Amplifier Simulator. Amp Sim.
void MakoDist01AudioProcessorEditor::PedalKnob_23_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);
        
    PLook_Set(idx, 4, 0, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 182.0f, 175.0f, 545.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 4, 172, 165, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); //D
    KNOB_DefinePosition(id + 3, 242, 165, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D));
    KNOB_DefinePosition(id + 5, 312, 165, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); 
    KNOB_DefinePosition(id + 6, 382, 165, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); 
    KNOB_DefinePosition(id + 7, 452, 165, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); 
    KNOB_DefinePosition(id + 8, 522, 165, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); 
    KNOB_DefinePosition(id + 9, 592, 165, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D)); 
    KNOB_DefinePosition(id + 10, 662, 165, 70, 75, "", true); sldKnob[id + 10].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000D));

    sldKnob[id + 4].setTitle("Voice (4)");
    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 5].setTitle("Lo Cut (5)");
    sldKnob[id + 6].setTitle("Bass (6)");
    sldKnob[id + 7].setTitle("Mid Freq (7)");
    sldKnob[id + 8].setTitle("Mid Gain (8)");
    sldKnob[id + 9].setTitle("High (9)");
    sldKnob[id + 10].setTitle("Drive (10)");

    PedVal_Fill(id + 4, 0.0f, 10.0f, 0, true);
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 9, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 10, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 4, 240, .5f);
    PED_Extension_Set(idx, 1, id + 3, 240, .1f);
    PED_Extension_Set(idx, 2, id + 5, 240, .5f);
    PED_Extension_Set(idx, 3, id + 6, 240, .5f);
    PED_Extension_Set(idx, 4, id + 7, 240, .5f);
    PED_Extension_Set(idx, 5, id + 8, 240, .5f);
    PED_Extension_Set(idx, 6, id + 9, 240, .5f);
    PED_Extension_Set(idx, 7, id + 10, 240, .2f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[23].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[23].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[23].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[23].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[23].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[23].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[23].Help[9];
    HelpString[id + 10] = &PedalKnobHelp[23].Help[10];

}

//R4.00 6 Band EQ
void MakoDist01AudioProcessorEditor::PedalKnob_24_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 6, 3, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 195.0f, 175.0f, 525.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);    
    KNOB_DefinePosition(id + 3, 210, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000013));//3
    KNOB_DefinePosition(id + 4, 285, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000013));
    KNOB_DefinePosition(id + 5, 355, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000013));
    KNOB_DefinePosition(id + 6, 425, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000013));
    KNOB_DefinePosition(id + 7, 495, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000013));
    KNOB_DefinePosition(id + 8, 565, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000013));
    KNOB_DefinePosition(id + 9, 635, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000013));

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("100 Hz (4)");
    sldKnob[id + 5].setTitle("400 Hz (5)");
    sldKnob[id + 6].setTitle("700 Hz (6)");
    sldKnob[id + 7].setTitle("1200 Hz (7)");
    sldKnob[id + 8].setTitle("1800 Hz (8)");
    sldKnob[id + 9].setTitle("3600 Hz (9)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 5, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 6, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 7, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 8, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 9, -12.0f, 24.0f, 3, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .7f);
    PED_Extension_Set(idx, 1, id + 4, 266, .5f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .5f);
    PED_Extension_Set(idx, 5, id + 8, 266, .5f);
    PED_Extension_Set(idx, 6, id + 9, 266, .5f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[24].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[24].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[24].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[24].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[24].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[24].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[24].Help[9];
}

//R4.00 5 Band EQ
void MakoDist01AudioProcessorEditor::PedalKnob_25_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 6, 4, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 215.0f, 172.0f, 485.0f, 116.0f, 12.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 235, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012));
    KNOB_DefinePosition(id + 4, 310, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012));
    KNOB_DefinePosition(id + 5, 385, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012));
    KNOB_DefinePosition(id + 6, 460, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012));
    KNOB_DefinePosition(id + 7, 535, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012));
    KNOB_DefinePosition(id + 8, 610, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000012));
   
    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("150 Hz (4)");
    sldKnob[id + 5].setTitle("500 Hz (5)");
    sldKnob[id + 6].setTitle("1000 Hz (6)");
    sldKnob[id + 7].setTitle("2000 Hz (7)");
    sldKnob[id + 8].setTitle("4000 Hz (8)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 5, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 6, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 7, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 8, -12.0f, 24.0f, 3, false);    
    
    PED_Extension_Set(idx, 0, id + 3, 266, .7f);
    PED_Extension_Set(idx, 1, id + 4, 266, .5f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .5f);
    PED_Extension_Set(idx, 5, id + 8, 266, .5f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[25].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[25].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[25].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[25].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[25].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[25].Help[8];

}

//R4.00 Stereo EQ
void MakoDist01AudioProcessorEditor::PedalKnob_26_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 6, 0, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF600000), juce::Colour(0xFF300000), 195.0f, 175.0f, 525.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 175, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000E));
    KNOB_DefinePosition(id + 4, 245, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));  //Bass
    KNOB_DefinePosition(id + 5, 315, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));  //Mid
    KNOB_DefinePosition(id + 6, 385, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));  //Treb 
    KNOB_DefinePosition(id + 7, 455, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));  //Bass 
    KNOB_DefinePosition(id + 8, 525, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));  //Mid
    KNOB_DefinePosition(id + 9, 595, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));  //Treb 
    KNOB_DefinePosition(id + 10, 665, 190, 70, 75, "", true); sldKnob[id + 10].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000E));//Bal

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("L Bass (4)");
    sldKnob[id + 5].setTitle("L Mid (5)");
    sldKnob[id + 6].setTitle("L Treble (6)");
    sldKnob[id + 7].setTitle("R Bass (7)");
    sldKnob[id + 8].setTitle("R Mid (8)");
    sldKnob[id + 9].setTitle("R Treble (9)");
    sldKnob[id + 10].setTitle("Bal (10)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 5, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 6, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 7, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 8, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 9, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 10, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .8f);
    PED_Extension_Set(idx, 1, id + 4, 266, .5f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .5f);
    PED_Extension_Set(idx, 5, id + 8, 266, .5f);
    PED_Extension_Set(idx, 6, id + 9, 266, .5f);
    PED_Extension_Set(idx, 7, id + 10, 266, .5f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[26].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[26].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[26].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[26].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[26].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[26].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[26].Help[9];
    HelpString[id + 10] = &PedalKnobHelp[26].Help[10];

}

//R5.00 PARAMETRIC EQ
void MakoDist01AudioProcessorEditor::PedalKnob_27_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 6, 0, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF600000), juce::Colour(0xFF300000), 195.0f, 175.0f, 525.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 175, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000E));  //Vol
    KNOB_DefinePosition(id + 4, 245, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));  //Low
    KNOB_DefinePosition(id + 5, 315, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));  //Mid
    KNOB_DefinePosition(id + 6, 385, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));  //Mid F 
    KNOB_DefinePosition(id + 7, 455, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));  //Mid Q 
    KNOB_DefinePosition(id + 8, 525, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));  //High
    KNOB_DefinePosition(id + 9, 595, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));  //High F 
    KNOB_DefinePosition(id + 10, 665, 190, 70, 75, "", true); sldKnob[id + 10].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));//High Q

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Low (4)");
    sldKnob[id + 5].setTitle("Mid (5)");
    sldKnob[id + 6].setTitle("Mid F (6)");
    sldKnob[id + 7].setTitle("Mid Q (7)");
    sldKnob[id + 8].setTitle("High (8)");
    sldKnob[id + 9].setTitle("High F (9)");
    sldKnob[id + 10].setTitle("High Q (10)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 5, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 6, 200.0f, 2000.0f, 1, true);
    PedVal_Fill(id + 7, 0.1f, 1.9f, 0, false);
    PedVal_Fill(id + 8, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 9, 1000.0f, 5000.0f, 1, true);
    PedVal_Fill(id + 10, 0.1f, 1.9f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .8f);
    PED_Extension_Set(idx, 1, id + 4, 266, .5f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .1f);
    PED_Extension_Set(idx, 5, id + 8, 266, .5f);
    PED_Extension_Set(idx, 6, id + 9, 266, .5f);
    PED_Extension_Set(idx, 7, id + 10, 266, .1f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[27].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[27].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[27].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[27].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[27].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[27].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[27].Help[9];
    HelpString[id + 10] = &PedalKnobHelp[27].Help[10];

}

//R4.00 TREBLE BOOST
void MakoDist01AudioProcessorEditor::PedalKnob_28_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 2, 1, juce::Colour(0xFF404040), juce::Colour(0xFF000000), juce::Colour(0xFFE0E0E0), juce::Colour(0xFFB0B0B0), 240.0f, 175.0f, 430.0f, 16.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 285, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000003));//9
    KNOB_DefinePosition(id + 4, 375, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000003));
    KNOB_DefinePosition(id + 5, 455, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000003));
    KNOB_DefinePosition(id + 6, 540, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000003));
    
    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Boost (4)");
    sldKnob[id + 5].setTitle("Boost F (5)");
    sldKnob[id + 6].setTitle("Drive (6)");
    
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 0.0f, 24.0f, 3, false);
    PedVal_Fill(id + 5, 500.0f, 10000.0f, 1, true);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .42f);
    PED_Extension_Set(idx, 1, id + 4, 266, .4f);
    PED_Extension_Set(idx, 2, id + 5, 266, .2f);
    PED_Extension_Set(idx, 3, id + 6, 266, .1f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[28].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[28].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[28].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[28].Help[6];

}

//R4.00 Gates of Hell
void MakoDist01AudioProcessorEditor::PedalKnob_29_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 8, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFFC08000), juce::Colour(0xFF800000), 300.0f, 173.0f, 310.0f, 115.0f, 12.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 4, 330, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F));
    KNOB_DefinePosition(id + 5, 420, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F));
    KNOB_DefinePosition(id + 6, 510, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000F));

    sldKnob[id + 4].setTitle("Exp Gate (4)");
    sldKnob[id + 5].setTitle("Avg Gate (5)");
    sldKnob[id + 6].setTitle("Freq Gate (6)");

    PedVal_Fill(id + 4, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 4, 266, .0f);
    PED_Extension_Set(idx, 1, id + 5, 266, .0f);
    PED_Extension_Set(idx, 2, id + 6, 266, .0f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 4] = &PedalKnobHelp[29].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[29].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[29].Help[6];

}

//R5.00 BRONZER
void MakoDist01AudioProcessorEditor::PedalKnob_30_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 7, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFFDD893E), juce::Colour(0xFF8B502B), 205.0f, 173.0f, 503.0f, 113.0f, 12.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 208, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //Gain 
    KNOB_DefinePosition(id + 4, 298, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //Low F
    KNOB_DefinePosition(id + 5, 373, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //Low
    KNOB_DefinePosition(id + 6, 468, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //High F
    KNOB_DefinePosition(id + 7, 543, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //High
    KNOB_DefinePosition(id + 2, 633, 190, 70, 75, "", true); sldKnob[id + 2].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //Mix

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Low F (4)");
    sldKnob[id + 5].setTitle("Low (5)");
    sldKnob[id + 6].setTitle("High F (6)");
    sldKnob[id + 7].setTitle("High (7)");
    sldKnob[id + 2].setTitle("Mix");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 50.0f, 450.0f, 1, true);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 500.0f, 3500.0f, 1, true);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 2, 0.0f, 100.0f, 2, true);

    PED_Extension_Set(idx, 0, id + 3, 266, .35f);
    PED_Extension_Set(idx, 1, id + 4, 266, .29f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .2f);
    PED_Extension_Set(idx, 4, id + 7, 266, .3f);
    PED_Extension_Set(idx, 5, id + 2, 266, .4f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 2] = &PedalKnobHelp[30].Help[2];
    HelpString[id + 3] = &PedalKnobHelp[30].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[30].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[30].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[30].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[30].Help[7];

}

//R5.00 SWELL ATTACK
void MakoDist01AudioProcessorEditor::PedalKnob_31_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);
    
    PLook_Set(idx, 10, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF002040), 370.0f, 175.0f, 170.0f, 16.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 381, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //Volume
    KNOB_DefinePosition(id + 4, 461, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000B)); //Attack Time 
    
    sldKnob[id + 3].setTitle("Volume");
    sldKnob[id + 4].setTitle("Attack Time");
    
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .5f);
    PED_Extension_Set(idx, 1, id + 4, 266, .75f);
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[31].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[31].Help[4];

}

//R5.00 OVERDRIVE EQ 2
void MakoDist01AudioProcessorEditor::PedalKnob_32_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 2, 3, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF606080), juce::Colour(0xFF202040), 190.0f, 175.0f, 535.0f, 112.0f, 6.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true); //On/Off
    KNOB_DefinePosition(id + 3, 195, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Vol 
    KNOB_DefinePosition(id + 4, 260, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Low
    KNOB_DefinePosition(id + 5, 325, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Low Mid
    KNOB_DefinePosition(id + 6, 390, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //High Mid
    KNOB_DefinePosition(id + 7, 455, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //High
    KNOB_DefinePosition(id + 8, 520, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //High Cut
    KNOB_DefinePosition(id + 9, 585, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Drive
    KNOB_DefinePosition(id + 2, 650, 190, 70, 75, "", true); sldKnob[id + 2].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000014)); //Mix

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("80 (4)");
    sldKnob[id + 5].setTitle("200 (5)");
    sldKnob[id + 6].setTitle("400 (6)");
    sldKnob[id + 7].setTitle("800 (7)");
    sldKnob[id + 8].setTitle("2400 (8)");
    sldKnob[id + 9].setTitle("Drive (9)");
    sldKnob[id + 2].setTitle("Mix");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 5, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 6, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 7, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 8, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 9, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 2, 0.0f, 100.0f, 2, true);

    PED_Extension_Set(idx, 0, id + 3, 266, .7f);
    PED_Extension_Set(idx, 1, id + 4, 266, .5f);
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .5f);
    PED_Extension_Set(idx, 5, id + 8, 266, .5f);
    PED_Extension_Set(idx, 6, id + 9, 266, .1f);
    PED_Extension_Set(idx, 7, id + 2, 266, .0f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 2] = &PedalKnobHelp[32].Help[2];
    HelpString[id + 3] = &PedalKnobHelp[32].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[32].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[32].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[32].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[32].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[32].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[32].Help[9];

}

//R5.00 LAME DUCK
void MakoDist01AudioProcessorEditor::PedalKnob_33_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 9, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF0080A0), juce::Colour(0xFF004000), 225.0f, 175.0f, 470.0f, 110.0f, 12.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 245, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Vol 
    KNOB_DefinePosition(id + 4, 315, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Drive
    KNOB_DefinePosition(id + 5, 385, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Duck
    KNOB_DefinePosition(id + 6, 455, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Duck Vol
    KNOB_DefinePosition(id + 7, 525, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Duck F1
    KNOB_DefinePosition(id + 8, 595, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000005)); //Duck F2
    
    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Drive");
    sldKnob[id + 5].setTitle("Duck");
    sldKnob[id + 6].setTitle("Duck Vol");
    sldKnob[id + 7].setTitle("D Freq 1");
    sldKnob[id + 8].setTitle("D Freq 2");
    
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 50.0f, 500.0f, 1, true);
    PedVal_Fill(id + 8, 700.0f, 1000.0f, 1, true);
        
    PED_Extension_Set(idx, 0, id + 3, 266, .9f);
    PED_Extension_Set(idx, 1, id + 4, 266, .2f);
    //R5.00 After Amp will need less Ducking.
    if ((idx == 7) || (idx == 8))
        PED_Extension_Set(idx, 2, id + 5, 266, .2f);
    else
        PED_Extension_Set(idx, 2, id + 5, 266, .4f);
    PED_Extension_Set(idx, 3, id + 6, 266, .13f);
    PED_Extension_Set(idx, 4, id + 7, 266, .34f);
    PED_Extension_Set(idx, 5, id + 8, 266, .18f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[33].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[33].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[33].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[33].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[33].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[33].Help[8];

}

//R5.00 SHELF EQ
void MakoDist01AudioProcessorEditor::PedalKnob_34_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 6, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF404040), juce::Colour(0xFF000000), 205.0f, 172.0f, 500.0f, 116.0f, 12.0f);
    //PLook_Set(idx, 6, 0, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFF600000), juce::Colour(0xFF300000), 195.0f, 175.0f, 525.0f, 110.0f, 4.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 210, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000E));  //Vol
    KNOB_DefinePosition(id + 4, 280, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));  //Low
    KNOB_DefinePosition(id + 5, 350, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));  //Low F
    KNOB_DefinePosition(id + 6, 420, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));  //Mid 
    KNOB_DefinePosition(id + 7, 490, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000009));  //Mid F 
    KNOB_DefinePosition(id + 8, 560, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));  //High
    KNOB_DefinePosition(id + 9, 630, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x0000000A));  //High F 
    
    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Low (4)");
    sldKnob[id + 5].setTitle("Low F (5)");
    sldKnob[id + 6].setTitle("Mid (6)");
    sldKnob[id + 7].setTitle("Mid F (7)");
    sldKnob[id + 8].setTitle("High (8)");
    sldKnob[id + 9].setTitle("High F (9)");
    
    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);    
    PedVal_Fill(id + 4, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 5, 20.0f, 500.0f, 1, true);
    PedVal_Fill(id + 6, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 7, 200.0f, 2000.0f, 1, true);
    PedVal_Fill(id + 8, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 9, 500.0f, 5000.0f, 1, true);    

    PED_Extension_Set(idx, 0, id + 3, 266, .65f);
    PED_Extension_Set(idx, 1, id + 4, 266, .5f);
    PED_Extension_Set(idx, 2, id + 5, 266, .26f);
    PED_Extension_Set(idx, 3, id + 6, 266, .5f);
    PED_Extension_Set(idx, 4, id + 7, 266, .18f);
    PED_Extension_Set(idx, 5, id + 8, 266, .5f);
    PED_Extension_Set(idx, 6, id + 9, 266, .2f);
    
    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[34].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[34].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[34].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[34].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[34].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[34].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[34].Help[9];

}

//R5.00 TILTED AMP
void MakoDist01AudioProcessorEditor::PedalKnob_35_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 9, 1, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFFA05000), juce::Colour(0xFF402000), 205.0f, 172.0f, 500.0f, 116.0f, 12.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 210, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));  //Vol
    KNOB_DefinePosition(id + 4, 280, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));  //Tilt
    KNOB_DefinePosition(id + 5, 350, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));  //Mid 
    KNOB_DefinePosition(id + 6, 420, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));  //Mid F 
    KNOB_DefinePosition(id + 7, 490, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));  //High F 
    KNOB_DefinePosition(id + 8, 560, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));  //Drive 
    KNOB_DefinePosition(id + 9, 630, 190, 70, 75, "", true); sldKnob[id + 9].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000011));  //HP

    sldKnob[id + 3].setTitle("Vol");
    sldKnob[id + 4].setTitle("Tilt (4)");    
    sldKnob[id + 5].setTitle("Mid (5)");
    sldKnob[id + 6].setTitle("Mid F (6)");
    sldKnob[id + 7].setTitle("High Cut (8)");
    sldKnob[id + 8].setTitle("Drive (9)");
    sldKnob[id + 9].setTitle("Low Cut (10)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, .0f, 40.0f, 3, false);
    PedVal_Fill(id + 5, -12.0f, 24.0f, 3, false);
    PedVal_Fill(id + 6, 400.0f, 1000.0f, 1, true);
    PedVal_Fill(id + 7, 500.0f, 10000.0f, 1, true);
    PedVal_Fill(id + 8, .0f, 1.0f, 0, false);
    PedVal_Fill(id + 9, 20.0f, 280.0f, 1, true);

    PED_Extension_Set(idx, 0, id + 3, 266, .65f);
    PED_Extension_Set(idx, 1, id + 4, 266, .5f);    
    PED_Extension_Set(idx, 2, id + 5, 266, .5f);
    PED_Extension_Set(idx, 3, id + 6, 266, .10f);    
    PED_Extension_Set(idx, 4, id + 7, 266, 1.0f);
    PED_Extension_Set(idx, 5, id + 8, 266, .2f);
    PED_Extension_Set(idx, 6, id + 9, 266, .0f);

    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[35].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[35].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[35].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[35].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[35].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[35].Help[8];
    HelpString[id + 9] = &PedalKnobHelp[35].Help[9];

}

//R5.00 STEREO ENHANCER
void MakoDist01AudioProcessorEditor::PedalKnob_36_Init(int idx)
{
    int id = e_P1Mode + ((idx - 1) * 20);

    PLook_Set(idx, 9, 2, juce::Colour(0xFFFFFFFF), juce::Colour(0xFF000000), juce::Colour(0xFFA08000), juce::Colour(0xFF0080A0), 225.0f, 175.0f, 470.0f, 110.0f, 12.0f);
    KNOB_DefinePosition(id + 1, 705, 113, 100, 20, "", true);
    KNOB_DefinePosition(id + 3, 235, 190, 70, 75, "", true); sldKnob[id + 3].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //Vol1 
    KNOB_DefinePosition(id + 4, 305, 190, 70, 75, "", true); sldKnob[id + 4].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //Air1
    KNOB_DefinePosition(id + 5, 375, 190, 70, 75, "", true); sldKnob[id + 5].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //Pow1
    KNOB_DefinePosition(id + 6, 475, 190, 70, 75, "", true); sldKnob[id + 6].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //Vol2
    KNOB_DefinePosition(id + 7, 545, 190, 70, 75, "", true); sldKnob[id + 7].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //Air2
    KNOB_DefinePosition(id + 8, 615, 190, 70, 75, "", true); sldKnob[id + 8].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000010)); //Pow2

    sldKnob[id + 3].setTitle("Vol L (3)");
    sldKnob[id + 4].setTitle("Air L (4)");
    sldKnob[id + 5].setTitle("Power L (5)");
    sldKnob[id + 6].setTitle("Vol R (6)");
    sldKnob[id + 7].setTitle("Air R (7)");
    sldKnob[id + 8].setTitle("Power R (8)");

    PedVal_Fill(id + 3, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 4, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 5, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 6, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 7, 0.0f, 1.0f, 0, false);
    PedVal_Fill(id + 8, 0.0f, 1.0f, 0, false);

    PED_Extension_Set(idx, 0, id + 3, 266, .8f);
    PED_Extension_Set(idx, 1, id + 4, 266, .2f);
    PED_Extension_Set(idx, 2, id + 5, 266, .0f);
    PED_Extension_Set(idx, 3, id + 6, 266, .9f);
    PED_Extension_Set(idx, 4, id + 7, 266, .0f);
    PED_Extension_Set(idx, 5, id + 8, 266, .2f);

    PedExt_CalcSize(idx);

    HelpString[id + 3] = &PedalKnobHelp[36].Help[3];
    HelpString[id + 4] = &PedalKnobHelp[36].Help[4];
    HelpString[id + 5] = &PedalKnobHelp[36].Help[5];
    HelpString[id + 6] = &PedalKnobHelp[36].Help[6];
    HelpString[id + 7] = &PedalKnobHelp[36].Help[7];
    HelpString[id + 8] = &PedalKnobHelp[36].Help[8];

}


//R5.00 Initialize the Pedal Extension position and default value.
void MakoDist01AudioProcessorEditor::PED_Extension_Set(int PedIdx, int ExtIdx, int KnobIdx, int y, float DefValue)
{
    PedExt[PedIdx][ExtIdx].Enabled = true; 
    PedExt[PedIdx][ExtIdx].x1 = Knob_Pos[KnobIdx].x;
    PedExt[PedIdx][ExtIdx].y1 = y;
    PedExt[PedIdx][ExtIdx].SldIndex = KnobIdx;
    PedExt[PedIdx][ExtIdx].Default = DefValue;
}


//R5.00 AMP SIM
void MakoDist01AudioProcessorEditor::Pedal_AmpSim_Default(int idx)
{    
    int Mode = 0;

    Mode = int(*makoProcessor.Setting[idx + 4] * 10.0f);

    //R4.00 Apply the PRESET values for this MODE.
    switch (Mode)
    {
    default: //R4.00 Black Face
        sldKnob[idx + 5].setValue(.0f);   //low Cut
        sldKnob[idx + 6].setValue(.6f);   //Bass        
        sldKnob[idx + 7].setValue(.5f);   //Mid Freq
        sldKnob[idx + 8].setValue(.5f);   //Mid Gain
        sldKnob[idx + 9].setValue(.6f);   //High
        sldKnob[idx + 10].setValue(.5f);  //Drive
        break;
    case 1: //R4.00 Mako Special
        sldKnob[idx + 5].setValue(.15f);  //low Cut
        sldKnob[idx + 6].setValue(.5f);   //Bass
        sldKnob[idx + 7].setValue(.8f);   //Mid Freq
        sldKnob[idx + 8].setValue(.7f);   //Mid Gain
        sldKnob[idx + 9].setValue(.6f);   //High
        sldKnob[idx + 10].setValue(.6f);  //Drive
        break;
    case 2: //R4.00 Div 13
        sldKnob[idx + 5].setValue(.0f);   //low Cut
        sldKnob[idx + 6].setValue(.5f);   //Bass
        sldKnob[idx + 7].setValue(.2f);   //Mid Freq
        sldKnob[idx + 8].setValue(.6f);   //Mid Gain
        sldKnob[idx + 9].setValue(.5f);   //High
        sldKnob[idx + 10].setValue(.7f);  //Drive
        break;
    case 3: //R4.00 Dumb Ole 2
        sldKnob[idx + 5].setValue(.15f);  //low Cut
        sldKnob[idx + 6].setValue(.6f);   //Bass
        sldKnob[idx + 7].setValue(.5f);   //Mid Freq
        sldKnob[idx + 8].setValue(.6f);   //Mid Gain
        sldKnob[idx + 9].setValue(.7f);   //High
        sldKnob[idx + 10].setValue(.4f);   //Drive
        break;
    case 4: //R4.00 Rev Green
        sldKnob[idx + 5].setValue(.2f);   //low Cut
        sldKnob[idx + 6].setValue(.6f);   //Bass
        sldKnob[idx + 7].setValue(.4f);   //Mid Freq
        sldKnob[idx + 8].setValue(.7f);   //Mid Gain
        sldKnob[idx + 9].setValue(.5f);   //High
        sldKnob[idx + 10].setValue(.3f);  //Drive
        break;
    case 5: //R4.00 Solo 100
        sldKnob[idx + 5].setValue(.3f);   //low Cut
        sldKnob[idx + 6].setValue(.8f);   //Bass
        sldKnob[idx + 7].setValue(.6f);   //Mid Freq
        sldKnob[idx + 8].setValue(.7f);   //Mid Gain
        sldKnob[idx + 9].setValue(.8f);   //High
        sldKnob[idx + 10].setValue(.3f);  //Drive
        break;
    case 6: //R4.00 Carve Legal
        sldKnob[idx + 5].setValue(.2f);   //low Cut
        sldKnob[idx + 6].setValue(.5f);   //Bass
        sldKnob[idx + 7].setValue(.5f);   //Mid Freq
        sldKnob[idx + 8].setValue(.8f);   //Mid Gain
        sldKnob[idx + 9].setValue(.7f);   //High
        sldKnob[idx + 10].setValue(.6f);  //Drive
        break;
    case 7: //R4.00 Bogo Sheba
        sldKnob[idx + 5].setValue(.2f);   //low Cut
        sldKnob[idx + 6].setValue(.7f);   //Bass
        sldKnob[idx + 7].setValue(.4f);   //Mid Freq
        sldKnob[idx + 8].setValue(.6f);   //Mid Gain        
        sldKnob[idx + 9].setValue(.7f);   //High
        sldKnob[idx + 10].setValue(.4f);  //Drive
        break;
    case 8: //R4.00 Crank Me
        sldKnob[idx + 5].setValue(.20f);   //low Cut
        sldKnob[idx + 6].setValue(.6f);   //Bass
        sldKnob[idx + 7].setValue(.7f);   //Mid Freq
        sldKnob[idx + 8].setValue(.3f);   //Mid Gain
        sldKnob[idx + 9].setValue(.7f);   //High
        sldKnob[idx + 10].setValue(.3f);  //Drive
        break;
    case 9: //R4.00 EVH Blue
        sldKnob[idx + 5].setValue(.15f);  //low Cut
        sldKnob[idx + 6].setValue(.6f);   //Bass
        sldKnob[idx + 7].setValue(.5f);   //Mid Freq
        sldKnob[idx + 8].setValue(.7f);   //Mid Gain        
        sldKnob[idx + 9].setValue(.4f);   //High
        sldKnob[idx + 10].setValue(.4f);  //Drive
        break;
    }

}

//R4.00 Apply default values for the selected pedal.
void MakoDist01AudioProcessorEditor::Default_Apply_Pedal()
{
    int idx = Pedal_GetEnumFromEditMode();
    int pd = 1 + ((idx - e_P1Mode) / 20.0f);

    if (int(*makoProcessor.Setting[idx]) == 24)
    {   
        //R4.00 AMP SIM has its own DEFAULT function.
        Pedal_AmpSim_Default(idx);
    }
    else
    {
        //4.00 Loop thru all EXTENSIONS to get default vals for this pedal control.
        for (int t = 0; t < 12; t++)
        {
            if (PedExt[pd][t].Enabled) sldKnob[PedExt[pd][t].SldIndex].setValue(PedExt[pd][t].Default);
        }
    }
}

//R5.00 Get the PEDAL number from the edit mode.
int MakoDist01AudioProcessorEditor::Pedal_GetEnumFromEditMode()
{
    int idx = 0;
   
    //R4.00 Which PEDAL and MODE (0.0f-1.0f converted to integer 0-10) are we working with?
    switch (editMode)
    {
    case EM_Ped1: idx = e_P1Mode; break;
    case EM_Ped2: idx = e_P2Mode; break;
    case EM_Ped3: idx = e_P3Mode; break;
    case EM_Ped4: idx = e_P4Mode; break;
    case EM_Ped5: idx = e_P5Mode; break;
    case EM_Ped6: idx = e_P6Mode; break;
    case EM_Ped7: idx = e_P7Mode; break;
    case EM_Ped8: idx = e_P8Mode; break;
    }

    return idx;
}

//R5.00 Set the slider controls to the ModExt default values.
void MakoDist01AudioProcessorEditor::Default_Apply_Mod()
{
    if (editMode == EM_Mod1)
    {
        sldKnob[e_Mod1Rate].setValue(ModExt[1][0].Default);
        sldKnob[e_Mod1Depth].setValue(ModExt[1][1].Default);
        sldKnob[e_Mod1LP].setValue(ModExt[1][2].Default);
        sldKnob[e_Mod1Mix].setValue(ModExt[1][3].Default);
        sldKnob[e_Mod1Bal].setValue(ModExt[1][4].Default);
        sldKnob[e_Mod1Vol].setValue(ModExt[1][5].Default);
    }

    if (editMode == EM_Mod2)
    {
        sldKnob[e_Mod2Rate].setValue(ModExt[2][0].Default);
        sldKnob[e_Mod2Depth].setValue(ModExt[2][1].Default);
        sldKnob[e_Mod2LP].setValue(ModExt[2][2].Default);
        sldKnob[e_Mod2Mix].setValue(ModExt[2][3].Default);
        sldKnob[e_Mod2Bal].setValue(ModExt[2][4].Default);
        sldKnob[e_Mod2Vol].setValue(ModExt[2][5].Default);
    }
}

void MakoDist01AudioProcessorEditor::Default_Apply_Delay()
{
    sldKnob[e_DelMix].setValue(.1f);
    sldKnob[e_DelTime].setValue(.3f);
    sldKnob[e_DelOffset].setValue(1.0f);
    sldKnob[e_DelRepeat].setValue(.75f);
    sldKnob[e_DelBal].setValue(.5f);
    sldKnob[e_DelTone].setValue(1.0f);
    sldKnob[e_DelDuck].setValue(0.0f);    
}

//R5.00 Function to set the reverb knobs to the current selected modes default.
void MakoDist01AudioProcessorEditor::Default_Apply_Reverb()
{
    int Sel = cbRevMode.getSelectedId() - 1;
    
    switch (Sel)
    {
    case 0: //R5.00 Basic
        Reverb_SetKnobs(.1f, .8f, .6f, 0.0f, 2500.0f, 50.0f, 0.0f, .5f,.5f);
        break;
    case 1: //R5.00 Slap Smear
        Reverb_SetKnobs(.2f, .4f, .3f, 200.0f, 2500.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 2: //R5.00 Haunted
        Reverb_SetKnobs(.2f, .75f, .35f, 100.0f, 3500.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 3: //R5.00 Stereo
        Reverb_SetKnobs(.2f, .75f, .5f, 0.0f, 3500.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 4:  //R5.0 Springy
        Reverb_SetKnobs(.3f, .8f, .25f, 0.0f, 2400.0f, 50.0f, 0.0f, .5f, .0f);
        break;
    case 5: //R5.00 FlangeVerb
        Reverb_SetKnobs(.3f, .75f, .6f, 0.0f, 4000.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 6: //R5.00 Medium Room
        Reverb_SetKnobs(.2f, .7f, .2f, 0.0f, 1000.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 7: //R5.00 Small Room
        Reverb_SetKnobs(.2f, .8f, .1f, 0.0f, 4000.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 8: //R5.00 Box
        Reverb_SetKnobs(.3f, .5f, .05f, 0.0f, 1500.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 9: //R5.00 Nature
        Reverb_SetKnobs(.3f, .75f, .4f, 0.0f, 2000.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 10: //R5.00 Fields
        Reverb_SetKnobs(.4f, .75f, .4f, 0.0f, 2500.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 11: //R5.00 Garage
        Reverb_SetKnobs(.2f, .5f, .1f, 0.0f, 2200.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 12: //R5.00 TremVerb
        Reverb_SetKnobs(.4f, .9f, .4f, 0.0f, 1500.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 13: //R5.00 FlangeVerb 2
        Reverb_SetKnobs(.3f, .8f, .3f, 0.0f, 2500.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 14: //R5.00 Stereo 2
        Reverb_SetKnobs(.2f, .75f, .6f, 200.0f, 5000.0f, 250.0f, 0.0f, .5f, .5f);
        break;
    case 15: //R5.00 Garage 2
        Reverb_SetKnobs(.35f, .6f, .15f, 0.0f, 5500.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 16: //R5.00 Inverted
        Reverb_SetKnobs(.3f, .75f, .4f, 0.0f, 4000.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 17: //R5.00 Hangar
        Reverb_SetKnobs(.2f, .75f, .5f, 200.0f, 5500.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 18: //R5.00 Inverted 2
        Reverb_SetKnobs(.2f, .75f, .4f, 0.0f, 5500.0f, 50.0f, 0.0f, .5f, .5f);
        break;
    case 19: //R5.00 Regent
        Reverb_SetKnobs(.3f, .6f, .4f, 0.0f, 5500.0f, 50.0f, 0.0f, .5f, .5f);
        break;    
    }

}

//R5.00 Function to set all of the reverb knobs at once. Used in DEFAULT section.
void MakoDist01AudioProcessorEditor::Reverb_SetKnobs(float mix, float time, float size, float pred, float lp, float hp, float duck, float bal, float chor)
{
    sldKnob[e_RevMix].setValue(mix);
    sldKnob[e_RevTime].setValue(time);
    sldKnob[e_RevSize].setValue(size);
    sldKnob[e_RevPreD].setValue(pred);
    sldKnob[e_RevLP].setValue(lp);
    sldKnob[e_RevHP].setValue(hp);
    sldKnob[e_RevDuck].setValue(duck);
    sldKnob[e_RevBal].setValue(bal);
    sldKnob[e_RevChor].setValue(chor);
}

//R5.00 Function to print knob values and suffixs for PEDALs.
void MakoDist01AudioProcessorEditor::Pedal_PrintValue(int idx)
{
    std::string Suf;

    switch (PedVals[idx].Suffix)
    {
    case 1: Suf = " Hz"; break;
    case 2: Suf = " %"; break;
    case 3: Suf = " dB"; break;
    default: Suf = ""; break;
    }
    labSuffix.setText(Suf, juce::sendNotification);

    float SetV = sldKnob[idx].getValue();

    if (PedVals[idx].IsInt)
    {
        int iV = PedVals[idx].Min + (SetV * PedVals[idx].Range);
        labValue.setText(std::to_string(iV) , juce::sendNotification);
    }
    else
    {
        float iV = PedVals[idx].Min + (SetV * PedVals[idx].Range);
        char tVal[40];
        sprintf(tVal, "%1.2f", iV);
        labValue.setText(tVal, juce::sendNotification);
    }
}

//R5.00 Set Display type. Suffix:0-norm,1-Hz,2-%,3-dB
void MakoDist01AudioProcessorEditor::PedVal_Fill(int t, float Min, float Range, int Suffix, bool IsInt)
{
    PedVals[t].Min = Min;
    PedVals[t].Range = Range;
    PedVals[t].Suffix = Suffix;
    PedVals[t].IsInt = IsInt;
}


void MakoDist01AudioProcessorEditor::Mako_EQ_Update(bool VisOnly)
{
    int tV = int(*makoProcessor.Setting[e_AmpEQMode]);

    if (!VisOnly)
    {
        makoProcessor.Amp_EQ_Mode = tV;
        //R5.00 Mako_EQ_VolReset();
    }

    //R2.16 Fill in our EQ vars with the selected EQ setup.
    switch (tV)
    {
      case 0: Mako_EQ_Set_0(VisOnly); break;
      case 1: Mako_EQ_Set_1(VisOnly); break;
      case 2: Mako_EQ_Set_2(VisOnly); break;
      case 3: Mako_EQ_Set_3(VisOnly); break;
      case 4: Mako_EQ_Set_4(VisOnly); break;
      case 5: Mako_EQ_Set_5(VisOnly); break;
      case 6: Mako_EQ_Set_6(VisOnly); break;
      case 7: Mako_EQ_Set_7(VisOnly); break;
      case 8: Mako_EQ_Set_8(VisOnly); break;
      case 9: Mako_EQ_Set_9(VisOnly); break;
      case 10: Mako_EQ_Set_10(VisOnly); break;
      case 11: Mako_EQ_Set_11(VisOnly); break;
      case 12: Mako_EQ_Set_12(VisOnly); break;
      case 13: Mako_EQ_Set_13(VisOnly); break;
      case 14: Mako_EQ_Set_14(VisOnly); break;
      case 15: Mako_EQ_Set_15(VisOnly); break;
      case 16: Mako_EQ_Set_16(VisOnly); break;
      case 17: Mako_EQ_Set_17(VisOnly); break;
      case 18: Mako_EQ_Set_18(VisOnly); break;
      case 19: Mako_EQ_Set_19(VisOnly); break;
    }

    if (!VisOnly)
    {
        makoProcessor.SettingRqd[e_AmpEQ1] = true;
        makoProcessor.SettingRqd[e_AmpEQ2] = true;
        makoProcessor.SettingRqd[e_AmpEQ3] = true;
        makoProcessor.SettingRqd[e_AmpEQ4] = true;
        makoProcessor.SettingRqd[e_AmpEQ5] = true;
        makoProcessor.SettingRqd[e_AmpEQ6] = true;
        makoProcessor.makoSettingsChanged += 6;     //R2.00 Flag processor we need to update values
    }

    //repaint();
}

//R5.00 Set all Amp EQs to .5.
void MakoDist01AudioProcessorEditor::Mako_EQ_VolReset()
{
    sldKnob[e_AmpEQ1].setValue(.5f);
    sldKnob[e_AmpEQ2].setValue(.5f);
    sldKnob[e_AmpEQ3].setValue(.5f);
    sldKnob[e_AmpEQ4].setValue(.5f);
    sldKnob[e_AmpEQ5].setValue(.5f);
    sldKnob[e_AmpEQ6].setValue(.5f);
}

//R5.00 Set knob visibility for the 20 Amp EQs.
void MakoDist01AudioProcessorEditor::Mako_EQ_Set_0(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_0();
    
    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(false);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_1(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_1();
    
    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(false);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_2(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_2();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(false);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_3(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_3();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_4(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_4();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(false);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_5(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_5();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_6(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_6();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_7(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_7();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_8(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_8();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_9(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_9();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_10(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_10();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_11(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_11();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_12(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_12();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_13(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_13();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_14(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_14();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_15(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_15();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_16(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_16();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_17(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_17();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(false);
        sldKnob[e_AmpEQ5].setVisible(false);
        sldKnob[e_AmpEQ6].setVisible(false);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_18(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_18();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

void MakoDist01AudioProcessorEditor::Mako_EQ_Set_19(bool VisOnly)
{
    if (!VisOnly) makoProcessor.EQ_Set_19();

    if (editMode == EM_Amp)
    {
        sldKnob[e_AmpEQ1].setVisible(true);
        sldKnob[e_AmpEQ2].setVisible(true);
        sldKnob[e_AmpEQ3].setVisible(true);
        sldKnob[e_AmpEQ4].setVisible(true);
        sldKnob[e_AmpEQ5].setVisible(true);
        sldKnob[e_AmpEQ6].setVisible(true);
    }
}

//R5.00 Handle a file change to the Default IR library.
void MakoDist01AudioProcessorEditor::MAKO_IR_UpdateDef()
{
    juce::File Fail;
    Fail = juce::File(makoProcessor.IR_Path);

    if (Fail.existsAsFile())
        dlgFile = std::make_unique<juce::FileChooser>("Load speaker IR (2048 sample)", makoProcessor.IR_Path, "*.wav");
    else
        dlgFile = std::make_unique<juce::FileChooser>("Load speaker IR (2048 sample)", juce::File{}, "*.wav");
    auto chooserFlags = juce::FileBrowserComponent::openMode | juce::FileBrowserComponent::canSelectFiles;

    //R2.23 Amp file.
    dlgFile->launchAsync(chooserFlags, [this](const juce::FileChooser& fc)
        {
            auto file = fc.getResult();
            if (file != juce::File{})
            {
                FILE_Mako_IR_Load_Def(file.getFullPathName());
                DefIR_UpdateList();
            }
        });
}

void MakoDist01AudioProcessorEditor::FILE_Mako_IR_Load_Def(juce::String tFile)
{
    //R3.00 
    makoProcessor.DefIR_Path[DefIR_CurrentIdx] = tFile;
    makoProcessor.DefIR_File[DefIR_CurrentIdx] = makoProcessor.DefIR_Path[DefIR_CurrentIdx].fromLastOccurrenceOf("\\", false, true);

    repaint();
}


//R4.00 Save a proprietary RBOX PRESET file.
//R4.00 This should be an XML file. Presented here as a text file for simplicity.
void MakoDist01AudioProcessorEditor::FILE_Mako_Save(juce::String tFile)
{
    //R4.00 Try to start the dialog in the correct directory.
    SetupName_Current = tFile.fromLastOccurrenceOf("\\", false, true);
    SetupPath_Current = tFile;

    //R4.00 Save a MAKO mini D setup file.    
    juce::FileOutputStream output(tFile);
    {
        //R4.00 Overwrite any data.
        output.setPosition(0);
        output.truncate();

        //R5.00 Write Mako Mini D header.
        output.writeText("RBOX_0500\r\n", false, false, nullptr);

        //R5.00 Save every parameter/slider value.
        output.writeText("SETTINGS\r\n", false, false, nullptr);
        for (int t = 0; t < e_Final; t++)
        {
            //R5.00 Write the parameter name declared in the e_strs array. Then write the parameter value if valid.
            output.writeText(e_strs[t] + "\r\n", false, false, nullptr);
            if (makoProcessor.Setting[t] != NULL)
                output.writeText(std::to_string(float(*makoProcessor.Setting[t])) + "\r\n", false, false, nullptr);
            else
                output.writeText("0.0\r\n", false, false, nullptr);
        }

        //R5.00 Values stored after e_Final are not parameters. 
        output.writeText("e_Syn_MoMo1_Path\r\n", false, false, nullptr); output.writeText(makoProcessor.Syn_MoMo1_Path + "\r\n", false, false, nullptr);
        output.writeText("e_Syn_MoMo2_Path\r\n", false, false, nullptr); output.writeText(makoProcessor.Syn_MoMo2_Path + "\r\n", false, false, nullptr);
        output.writeText("e_Syn_Sammy1_Path\r\n", false, false, nullptr); output.writeText(makoProcessor.Syn_Sammy1_Path + "\r\n", false, false, nullptr);
        output.writeText("e_Syn_Sammy2_Path\r\n", false, false, nullptr); output.writeText(makoProcessor.Syn_Sammy2_Path + "\r\n", false, false, nullptr);
        output.writeText("e_Syn_Harpy1_Path\r\n", false, false, nullptr); output.writeText(makoProcessor.Syn_Harpy1_Path + "\r\n", false, false, nullptr);
        output.writeText("e_Syn_Harpy2_Path\r\n", false, false, nullptr); output.writeText(makoProcessor.Syn_Harpy2_Path + "\r\n", false, false, nullptr);
                
        output.writeText("\r\n", false, false, nullptr);
    }
}

void MakoDist01AudioProcessorEditor::ERROR_Post(juce::String ErrString)
{
    labError.setVisible(true);
    labError.setText(ErrString, juce::dontSendNotification);
}


//R5.00 Load a proprietary RBOX PRESET file.
//R5.00 This should be an XML file. Presented here as a text file for simplicity.
//R5.00 Adding new parameters will break existing files unless the new parm is added last.
void MakoDist01AudioProcessorEditor::FILE_Mako_Load(juce::String tFile)
{
    //R5.00 Declare temp storage for new settings coming in from file.
    float tSet[260] = {};
    juce::String tParString = "";
    long MissCount = 0;

    //R4.00 Try to start the dialog in the correct directory.
    SetupName_Current = tFile.fromLastOccurrenceOf("\\", false, true);
    SetupPath_Current = tFile;

    //R4.00 Load a MAKO mini D setup file.
    juce::FileInputStream Input(tFile);
    {
        //R5.00 Temp index into parameter array.
        int Pidx = 0;
        float tVal = 0.0f;
        int ParCnt = 0;

        //R5.00 Initialize ALL VARIABLES that may not exist in previous files.
        //R5.00 May want to build DefaultValues array at some point.
        tSet[e_InEnabled] = 1.0f;
        tSet[e_InGain] = .5f;
        tSet[e_Mix2P1Enabled] = 1.0f;
        tSet[e_Mix2P2Enabled] = 1.0f;

        Input.setPosition(0);

        //R4.00 read the file version.
        auto tPar = Input.readNextLine();

        //R4.00 Verify the FILE REVISION.
        int Frev = 0;
        if (tPar == "RBOX_0500") Frev = 500;

        //R5.00 Check for valid file version.
        if (Frev < 500)
        {
            ERROR_Post(std::string("ERROR: Unsupported/Invalid Preset file. RBOX rev 5 files only."));
            return;
        }

        //R4.00 Settings label.
        tPar = Input.readNextLine();
        
        //R5.00 Read NEW version 5 files.
        if (Frev == 500)
        {        
            //R5.00 Read each line and match it to a parameter/slider value.
            while (!Input.isExhausted())
            {
                //R5.00 Init vars. Default to NOT a valid parameter.
                Pidx = -1;     
                tVal = 0.0f;

                //R5.00 Read the parameter title and value.
                tPar = Input.readNextLine();                  //R5.00 Read parameter tag.
                
                //R5.00 Find the matching Parameter Index.
                for (int t2 = 0; t2 < e_End; t2++)
                {
                    if (e_strs[t2] == tPar)
                    {
                        //R5.00 We found a match, stop looking.
                        Pidx = t2; break;
                    }
                }

                //R5.00 Check for undefined parameters.
                if (Pidx < 0)
                {
                    if (tPar != "") MissCount++; 
                }

                //R5.00 Deal with non- standard parameters.
                if ((e_Syn_MoMo1_Path <= Pidx) && (Pidx <= e_Syn_Harpy2_Path))
                {
                    tParString = Input.readNextLine();  //R5.00 Read parameter string.
                    switch (Pidx)
                    {
                        case e_Syn_MoMo1_Path: makoProcessor.Syn_MoMo1_Path = tParString; break;
                        case e_Syn_MoMo2_Path: makoProcessor.Syn_MoMo2_Path = tParString; break;
                        case e_Syn_Sammy1_Path: makoProcessor.Syn_Sammy1_Path = tParString; break;
                        case e_Syn_Sammy2_Path: makoProcessor.Syn_Sammy2_Path = tParString; break;
                        case e_Syn_Harpy1_Path: makoProcessor.Syn_Harpy1_Path = tParString; break;
                        case e_Syn_Harpy2_Path: makoProcessor.Syn_Harpy2_Path = tParString; break;
                    }
                    Pidx = -1; //5.00 Clear the Parm index because it is not used for strings.
                }
                else  //R5.00 Standard parameters.
                    tVal = Input.readNextLine().getFloatValue();  //R5.00 Read parameter value.

                //R5.00 If we have a valid index, store the new file value. 
                if (-1 < Pidx)
                {
                    //R5.00 Check for valid pointer before saving.
                    if (makoProcessor.Setting[Pidx] != NULL) tSet[Pidx] = tVal;
                    ParCnt++;
                }
            }
            tPar = Input.readNextLine();
        }
        
        //R5.00 Update the PEDAL combo box selectors.        
        cbPedal[1].setSelectedId(int(tSet[e_P1Mode]), juce::sendNotification);
        cbPedal[2].setSelectedId(int(tSet[e_P2Mode]), juce::sendNotification);
        cbPedal[3].setSelectedId(int(tSet[e_P3Mode]), juce::sendNotification);
        cbPedal[4].setSelectedId(int(tSet[e_P4Mode]), juce::sendNotification);
        cbPedal[5].setSelectedId(int(tSet[e_P5Mode]), juce::sendNotification);
        cbPedal[6].setSelectedId(int(tSet[e_P6Mode]), juce::sendNotification);
        cbPedal[7].setSelectedId(int(tSet[e_P7Mode]), juce::sendNotification);
        cbPedal[8].setSelectedId(int(tSet[e_P8Mode]), juce::sendNotification);

        //R5.00 Apply the loaded settings to their LISTBOXES.
        cbAmpList.setSelectedId(int(tSet[e_AmpChan]) + 1, juce::sendNotification);
        cbIRLList.setSelectedId(int(tSet[e_IRL]) + 1, juce::sendNotification);
        cbIRRList.setSelectedId(int(tSet[e_IRR]) + 1, juce::sendNotification);
        cbRevMode.setSelectedId(int(tSet[e_RevMode]) + 1, juce::sendNotification); 

        cbMod1.setSelectedId(int(tSet[e_Mod1Type]) + 1, juce::sendNotification);
        cbMod2.setSelectedId(int(tSet[e_Mod2Type]) + 1, juce::sendNotification);

        //R5.00 Apply settings. Check for valid pointer before saving.
        for (int t = 0; t < e_End; t++)
            if (makoProcessor.Setting[t] != NULL) sldKnob[t].setValue(tSet[t]);

        //R5.00 Load any WAVE files needed if we are using synths.
        if (int(tSet[e_Mod1Type]) == 13) FILE_MoMo1_Load_Wave(makoProcessor.Syn_MoMo1_Path);
        if (int(tSet[e_Mod2Type]) == 13) FILE_MoMo2_Load_Wave(makoProcessor.Syn_MoMo2_Path);
        if (int(tSet[e_Mod1Type]) == 14) FILE_Sammy1_Load_Wave(makoProcessor.Syn_Sammy1_Path); 
        if (int(tSet[e_Mod2Type]) == 14) FILE_Sammy2_Load_Wave(makoProcessor.Syn_Sammy2_Path);
        if (int(tSet[e_Mod1Type]) == 15) FILE_Harpy1_Load_Wave(makoProcessor.Syn_Harpy1_Path);
        if (int(tSet[e_Mod2Type]) == 15) FILE_Harpy2_Load_Wave(makoProcessor.Syn_Harpy2_Path);

        //R5.00 Verify we read in the correct amount of values.
        if (MissCount) ERROR_Post("FILE NOTE: File had unknown parameters (" + std::to_string(MissCount) + ").");
        
        //R5.00 Verify we read in the correct amount of values. If vals are missing the code will keep going.
        if (ParCnt != e_Final) ERROR_Post("FILE ERROR: Missing values. Normal when loading older presets.");        
    }
}



void MakoDist01AudioProcessorEditor::Mako_IRL_Load_Wave(juce::String tFile)
{
    int ErrorCode;
    int IR_Len = 1024;

    //R2.15 Track the filename of this IR.
    makoProcessor.makoIRL_Path = tFile;
    makoProcessor.makoIRL_Name = makoProcessor.makoIRL_Path.fromLastOccurrenceOf("\\", false, true);
    repaint();

    //R5.00 Load the IR file from disk.
    ErrorCode = (FILE_Load_IR_Wave(tFile, &IR_Len, &makoProcessor.TIRFile_L[0]));
    makoProcessor.makoIRL_Len = IR_Len;

    if (!ErrorCode)
    {
        //R2.15 Force IR to update.
        makoProcessor.makoIRL_Last = 100;
        makoProcessor.makoSettingsChanged += 1;        //R2.00 Flag processor we need to update values
    }
    else
    {
        //R3.00 Handle File size issues.
        if (ErrorCode == 1) labHelp.setText(std::string("ERROR: Left IR is too large. (") + std::to_string(int(makoProcessor.makoIRL)) + std::string(") (2048 samples~22mS@48kHz)."), juce::dontSendNotification);
        if (ErrorCode == 2) labHelp.setText(std::string("WARNING: Left IR has invalid Sample Rate. (") + std::to_string(int(makoProcessor.makoIRL)) + std::string(") (2048 samples~22mS@48kHz)."), juce::dontSendNotification);
        if (ErrorCode == 3) labHelp.setText(std::string("ERROR: Selected IR Left (") + std::to_string(int(makoProcessor.makoIRL)) + std::string(") file missing or invalid."), juce::dontSendNotification);
        repaint();
    }
}

void MakoDist01AudioProcessorEditor::Mako_IRR_Load_Wave(juce::String tFile)
{
    int ErrorCode;
    int IR_Len = 1024;

    //R2.15 Track the filename of this IR.
    makoProcessor.makoIRR_Path = tFile;
    makoProcessor.makoIRR_Name = makoProcessor.makoIRR_Path.fromLastOccurrenceOf("\\", false, true);
    repaint();

    //R5.00 Load the IR file from disk.
    ErrorCode = (FILE_Load_IR_Wave(tFile, &IR_Len, &makoProcessor.TIRFile_R[0]));
    makoProcessor.makoIRR_Len = IR_Len;

    if (!ErrorCode)
    {
        //R2.15 Force IR to update.
        makoProcessor.makoIRR_Last = 100;
        makoProcessor.makoSettingsChanged += 1; //R2.00 Flag processor we need to update values
    }
    else
    {
        //R3.00 Handle File size issues.
        if (ErrorCode == 1) labHelp.setText(std::string("ERROR: Right IR is too large. (") + std::to_string(int(makoProcessor.makoIRR)) + std::string(") (2048 samples~22mS@48kHz)."), juce::dontSendNotification);
        if (ErrorCode == 2) labHelp.setText(std::string("WARNING: Right IR has invalid Sample Rate. (") + std::to_string(int(makoProcessor.makoIRR)) + std::string(") (2048 samples~22mS@48kHz)."), juce::dontSendNotification);
        if (ErrorCode == 3) labHelp.setText(std::string("ERROR: Selected IR Right (") + std::to_string(int(makoProcessor.makoIRR)) + std::string(") file missing or invalid."), juce::dontSendNotification);
        repaint();
    }
}

//R5.00 Load an IR and place it into the IRFinal array.
int MakoDist01AudioProcessorEditor::FILE_Load_IR_Wave(juce::String tFile, int* IR_Len, float* IRFinal)
{
    float Vabs;
    float max = 0.0f;
    int maxIdx = 0;
    int maxSign = 1;
    int LIS = 0;
    int ErrorCode = 0; //R5.00 no errors.

    //R2.15 Setup JUCE variables to read the WAVE file.
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::File jFile = juce::File::File(tFile);
    formatManager.registerBasicFormats();
    auto fileBuffer = juce::AudioBuffer < float >::AudioBuffer();
    std::unique_ptr<juce::AudioFormatReader> reader (formatManager.createReaderFor(jFile));

    //R2.15 Read the WAVE file.
    if (reader.get() != nullptr)
    {
        //auto duration = (float)reader->lengthInSamples / reader->sampleRate;              
        //if (duration < 1)

        auto SampCount = (float)reader->lengthInSamples;
        if ((SampCount < 50000) && (reader->sampleRate < 50000))
        {
            fileBuffer.setSize((int)reader->numChannels, (int)reader->lengthInSamples);  
            reader->read(&fileBuffer, 0, (int)reader->lengthInSamples, 0, true, false); 

            LIS = (int)reader->lengthInSamples;
            if (2048 < LIS) LIS = 2048;           //R5.00 Limit to 2048 samples.

            //R5.00 Get the IR Length in samples.
            *IR_Len = 2048;
            if (LIS < 1200) *IR_Len = 1024;

            //R3.00 Get the max val in case we need to normalize the IR down to 1.0 max.
            float tV;
            float VScale = 1.0f;
            for (int t = 0; t < LIS; t++)
            {
                tV = fileBuffer.getSample(0, t);
                Vabs = abs(tV);
                if (max < Vabs)
                {
                    max = Vabs;
                    maxIdx = t;

                    if (0.0f < tV)
                        maxSign = 1;
                    else
                        maxSign = -1;
                }
            }

            //R2.15 Check for IR scale requirements.
            if (1.0f < max)  VScale = 1.0f / max;

            //R2.15 Store the WAVE file data into our Temporary IR buffer.
            for (int t = 0; t < LIS; t++) IRFinal[t] = VScale * fileBuffer.getSample(0, t);
            for (int t = LIS; t < 2048; t++) IRFinal[t] = 0.0f;
        }
        else
        {
            //R5.00 Handle File size issues.
            if (10000 < SampCount) ErrorCode = 1;
            if (50000 < SampleRate) ErrorCode = 2;            
        }
    }
    else
    {
        //R5.00 Handle File error issues.
        ErrorCode = 3;
    }

    //R5.00 If we had an error, make a default IR.
    if (0 < ErrorCode)
    {
        for (int t = 0; t < 2048; t++) IRFinal[t] = 0.0f;
        IRFinal[0] = 1.0f;
        *IR_Len = 0;
    }

    return ErrorCode;
}


//R5.00 Clip an integer to within a min and max.
int MakoDist01AudioProcessorEditor::FILE_ClipInt(int val, int min, int max)
{
    int val2 = val;
    if (val < min) val2 = min;
    if (max < val) val2 = max;
    return val2;
}

//R5.00 Clip a float to within a min and max.
float MakoDist01AudioProcessorEditor::FILE_ClipFloat(float val, float min, float max)
{
    float val2 = val;
    if (val < min) val2 = min;
    if (max < val) val2 = max;
    return val2;
}

//R5.00 Define a large round SLIDER (knob) object. 
void MakoDist01AudioProcessorEditor::GUI_Init_Large_Slider(int idx, float Vmin, float Vmax, float Vinterval, juce::String Suffix)
{
    //R1.00 Setup the slider edit parameters.
    sldKnob[idx].setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    sldKnob[idx].setTextValueSuffix(Suffix);
    sldKnob[idx].setRange(Vmin, Vmax, Vinterval);
    sldKnob[idx].setValue(*makoProcessor.Setting[idx]);
    sldKnob[idx].addListener(this);
    addAndMakeVisible(sldKnob[idx]);
    sldKnob[idx].setVisible(false);

    //R1.00 Override the default Juce drawing routines and use ours.
    sldKnob[idx].setLookAndFeel(&RBoxLookAndFeel);

    //R5.00 Flag that this slider is rotary.
    sldKnob_LargeRotary[idx] = true;

    //R5.00 Setup the type and colors for the sliders. Was standard Rotary.
    sldKnob[idx].setSliderStyle(juce::Slider::SliderStyle::RotaryVerticalDrag);
    sldKnob[idx].setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xFFA0A0A0));
    sldKnob[idx].setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xFF202020));
    sldKnob[idx].setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xFF000000));
    sldKnob[idx].setColour(juce::Slider::textBoxHighlightColourId, juce::Colour(10, 100, 150));
    sldKnob[idx].setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0x00000000));    //R1.00 Make this SEE THRU. Alpha=0.
    sldKnob[idx].setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000000)); //R1.00 Using this to set different knob types. 0 = default.
    sldKnob[idx].setColour(juce::Slider::thumbColourId, juce::Colour(0xFF000000));
}

/*
//R5.00 Define a large round SLIDER (knob) object. 
void MakoDist01AudioProcessorEditor::GUI_Init_Large_Slider(juce::Slider* slider, float Val, float Vmin, float Vmax, float Vinterval, juce::String Suffix)
{
    //R1.00 Setup the slider edit parameters.
    slider->setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 20);
    slider->setTextValueSuffix(Suffix);
    slider->setRange(Vmin, Vmax, Vinterval);
    slider->setValue(Val);
    slider->addListener(this);
    addAndMakeVisible(slider);
    slider->setVisible(false);

    //R1.00 Override the default Juce drawing routines and use ours.
    slider->setLookAndFeel(&RBoxLookAndFeel);

    //R5.00 Setup the type and colors for the sliders. Was standard Rotary.
    slider->setSliderStyle(juce::Slider::SliderStyle::RotaryVerticalDrag);    
    slider->setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xFFA0A0A0));
    slider->setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xFF202020));
    slider->setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xFF000000));
    slider->setColour(juce::Slider::textBoxHighlightColourId, juce::Colour(10, 100, 150));
    slider->setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0x00000000));    //R1.00 Make this SEE THRU. Alpha=0.
    slider->setColour(juce::Slider::rotarySliderOutlineColourId, juce::Colour(0x00000000)); //R1.00 Using this to set different knob types. 0 = default.
    slider->setColour(juce::Slider::thumbColourId, juce::Colour(0xFF000000));
}
*/

void MakoDist01AudioProcessorEditor::GUI_Init_Small_Slider(juce::Slider* slider, float Val, float Vmin, float Vmax, float Vinterval, juce::String Suffix)
{
    //R1.00 Setup the slider edit parameters.
    slider->setTextBoxStyle(juce::Slider::TextBoxRight, false, 70, 20);
    slider->setRange(Vmin, Vmax, Vinterval);
    slider->setTextValueSuffix(Suffix);
    slider->setValue(Val);
    slider->addListener(this);
    addAndMakeVisible(slider);
    slider->setVisible(false);

    //R1.00 Setup the type and colors for the sliders.
    slider->setSliderStyle(juce::Slider::LinearHorizontal);
    slider->setColour(juce::Slider::textBoxTextColourId, juce::Colour(0xFFA0A0A0));
    slider->setColour(juce::Slider::textBoxBackgroundColourId, juce::Colour(0xFF202020));
    slider->setColour(juce::Slider::textBoxOutlineColourId, juce::Colour(0xFF000000));
    slider->setColour(juce::Slider::textBoxHighlightColourId, juce::Colour(0xFF003860));    
    slider->setColour(juce::Slider::backgroundColourId, juce::Colour(0xFF003860));
    slider->setColour(juce::Slider::thumbColourId, juce::Colour(0xFFF0F0F0));

    //R1.00 Override the default Juce drawing routines and use ours to draw switch images.
    slider->setLookAndFeel(&RBoxLookAndFeel);
    slider->setColour(juce::Slider::trackColourId, juce::Colour(0x00000000));
}

void MakoDist01AudioProcessorEditor::GUI_Init_Switch_Slider(juce::Slider* slider, float Val, float Vmin, float Vmax, float Vinterval, juce::String Suffix)
{
    //R1.00 Setup the slider edit parameters.
    slider->setTextBoxStyle(juce::Slider::NoTextBox, false, 60, 20);
    slider->setRange(Vmin, Vmax, Vinterval);
    slider->setTextValueSuffix(Suffix);
    slider->setValue(Val);
    slider->addListener(this);
    addAndMakeVisible(slider);

    slider->setColour(juce::Slider::trackColourId, juce::Colour(0x00000001));

    //R1.00 Override the default Juce drawing routines and use ours to draw switch images.
    slider->setLookAndFeel(&RBoxLookAndFeel);
}

void MakoDist01AudioProcessorEditor::KNOB_DefinePosition(int idx, float x, float y, float sizex, float sizey, juce::String name, bool ForceBounds)
{

    //R1.00 Define our knob positions so we can just loop thru and draw them all easily.
    Knob_Pos[idx].x = x;
    Knob_Pos[idx].y = y;
    Knob_Pos[idx].sizex = sizex;
    Knob_Pos[idx].sizey = sizey;
    Knob_Name[idx] = name;

    sldKnob[idx].setTitle(name);

    if (ForceBounds) sldKnob[idx].setBounds(Knob_Pos[idx].x, Knob_Pos[idx].y, Knob_Pos[idx].sizex, Knob_Pos[idx].sizey);
}

/*
void MakoDist01AudioProcessorEditor::DRUMS_GetWaveFiles()
{
    int SCnt = 25000;

    const void* data = BinaryData::drum_kick_wav;
    int dataSize = BinaryData::drum_kick_wavSize;

    auto fileBuffer = juce::AudioBuffer < float >::AudioBuffer();
    juce::MemoryInputStream inputStream(data, static_cast<size_t>(dataSize), false);
    juce::WavAudioFormat wavFormat;
    std::unique_ptr<juce::AudioFormatReader> reader(wavFormat.createReaderFor(&inputStream, true));

    // Process the WAV data as needed
    if (reader != nullptr) {
        auto SampCount = (float)reader->lengthInSamples;
        if ((SampCount < 100000))
        {
            fileBuffer.setSize((int)reader->numChannels, (int)reader->lengthInSamples);
            reader->read(&fileBuffer, 0, (int)reader->lengthInSamples, 0, true, false);

            //R2.15 Store the WAVE file data into our Temporary IR buffer.
            if (SampCount < SCnt) SCnt = SampCount;

            for (int t = 0; t < SCnt; t++)
                DRUM_Kick[t] = fileBuffer.getSample(0, t);
            //makoProcessor.SYN_Harpy1_Len = SampCount;

            labHelp.setText("Sample Loaded successfully.", juce::dontSendNotification);
            repaint();
        }
        else
        {
            //R2.15 Handle File size issues.
            labHelp.setText("ERROR:Invalid Drum Sample (25k samp max).", juce::dontSendNotification);
            repaint();
        }
    }

    reader.release();
    //reader.reset();

}
*/


//R5.00 Initialize the PEDAL help strings.
void MakoDist01AudioProcessorEditor::HELP_DefinePedalHelp()
{   
    //R5.00 Mako OD
    PedalKnobHelp[1].Help[2] = "MIX: Adjust the Clean to Distorted signal mix.";
    PedalKnobHelp[1].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[1].Help[4] = "LOW: Adjust the Bass for this effect (150 Hz).";
    PedalKnobHelp[1].Help[5] = "HIGH: Adjust the Highs for this effect (2500 Hz).";
    PedalKnobHelp[1].Help[6] = "DRIVE: Adjust the amount of distortion of the pedal.";    
    PedalKnobHelp[1].Help[7] = "MID: Add/Remove preGain mids (500 Hz).";

    //R5.00 Distorty
    PedalKnobHelp[2].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[2].Help[4] = "MID FREQ: Adjust the freq of the pre Gain filter (400-1400Hz).";
    PedalKnobHelp[2].Help[5] = "MID: Adjust the amount of Mid to other freqs.";
    PedalKnobHelp[2].Help[6] = "MID Q: Adjust the Q (bandwidth) of the preGain filter (.1-3).";
    PedalKnobHelp[2].Help[7] = "HI CUT: Reduce excess post gain high freqs (2000-7000Hz).";
    PedalKnobHelp[2].Help[8] = "DRIVE 1: Adjust the amount of distortion.";

    //R5.00 Space Fuzz
    PedalKnobHelp[3].Help[2] = "FIZZ MIX: Adjust the mix of doubled freq to dist signal.";
    PedalKnobHelp[3].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[3].Help[4] = "BASS: Adjust the freq of the pre Gain filter.";
    PedalKnobHelp[3].Help[5] = "HI CUT: Reduce high frequencies to clean up the signal.";
    PedalKnobHelp[3].Help[6] = "DRIVE: Adjust the amount of Fuzz.";    
    PedalKnobHelp[3].Help[8] = "CLEAN MIX: Adjust the amount of clean signal to fuzz.";
    PedalKnobHelp[3].Help[9] = "FIZZ DUCKING: Set the doubled signal to slowly fade in while playing.";
    
    //R5.00 Chimera
    PedalKnobHelp[4].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[4].Help[4] = "LOW: Adjust the low freq of the pre Gain filter (100-600 Hz).";
    PedalKnobHelp[4].Help[5] = "LOW DRIVE: Adjust the amount of distortion in the low freq band.";
    PedalKnobHelp[4].Help[6] = "HIGH: Adjust the high freq of the pre Gain filter (500-2500 Hz).";
    PedalKnobHelp[4].Help[7] = "HIGH DRIVE: Adjust the amount of distortion in the high freq band.";
    PedalKnobHelp[4].Help[8] = "MIX: Adjust the amount of clean unaffected signal.";

    //R5.00 Compressor
    PedalKnobHelp[5].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[5].Help[4] = "DRIVE:  Adjust the amount of distortion to add after compression.";
    PedalKnobHelp[5].Help[5] = "ATTACK: Set how fast the compressor begins to work.";
    PedalKnobHelp[5].Help[6] = "RELEASE: Set how fast the compressor stops working.";
    PedalKnobHelp[5].Help[7] = "COMP: Set the volume level that the compressor begins working. (1.0 = off)";
    PedalKnobHelp[5].Help[8] = "RATIO: Set how much the compressor reduces the signal level. lower = more.";    
    PedalKnobHelp[5].Help[9] = "LOW PASS: Reduce highs entering the compressor trigger. (1.0 = off).";
    PedalKnobHelp[5].Help[10] = "HIGH PASS: Reduce Lows entering the compressor trigger. (0.0 = off).";
    PedalKnobHelp[5].Help[11] = "MIX: Set the amount of clean signal to mix with the compressed signal.";

    //R5.00 The Zone
    PedalKnobHelp[6].Help[2] = "MIX: Apply some clean signal to the effect. Clean is lo Cut for phase alignment.";
    PedalKnobHelp[6].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[6].Help[4] = "LOW: Adjust the low freq of the post Gain filter.";
    PedalKnobHelp[6].Help[5] = "MID: Adjust the mid freq of the post Gain filter.";
    PedalKnobHelp[6].Help[6] = "MID FREQ: Adjust the mid freq of the pre Gain filter.";
    PedalKnobHelp[6].Help[7] = "HIGH: Adjust the high freq of the post Gain filter.";
    PedalKnobHelp[6].Help[8] = "DRIVE: Adjust the amount of distortion.";
    
    //R5.00 Synth Drive
    PedalKnobHelp[7].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[7].Help[4] = "LOW: Adjust the low freq of the pre Gain filter (120 Hz).";
    PedalKnobHelp[7].Help[5] = "HIGH: Adjust the high freq of the pre Gain filter (2400 Hz).";
    PedalKnobHelp[7].Help[6] = "DRIVE: Adjust the amount of distortion.";
    PedalKnobHelp[7].Help[7] = "EFF SENSE: Adjust how much synth effect to apply.";
    PedalKnobHelp[7].Help[8] = "CLEAN MIX: Adjust the amount of clean uneffected signal.";

    //R5.00 Basic Fuzz
    PedalKnobHelp[8].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[8].Help[4] = "BASS: Adjust the low freq of the pre Gain filter.";
    PedalKnobHelp[8].Help[5] = "FUZZ: Adjust the amount of Fuzz.";
    PedalKnobHelp[8].Help[6] = "CLEAN: Mix the fuzz and clean signals.";
    PedalKnobHelp[8].Help[7] = "HI CUT: Adjust the fuzz high freqs.";

    //R5.00 Distortion EQ 1
    PedalKnobHelp[9].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[9].Help[4] = "LOW: Adjust the low freq of the pre gain filter (220 Hz).";
    PedalKnobHelp[9].Help[5] = "LOW MID: Adjust the low mid freq of the pre gain filter (900 Hz).";
    PedalKnobHelp[9].Help[6] = "HIGH MID: Adjust the high mid freq of the pre gain filter (1200 Hz).";
    PedalKnobHelp[9].Help[7] = "HIGH: Adjust the high freq of the pre gain filter (2200 Hz).";
    PedalKnobHelp[9].Help[8] = "HIGH CUT: Reduce the post gain high freqs (Fizz, 2kHz-12kHz).";
    PedalKnobHelp[9].Help[9] = "DRIVE: Adjust the amount of distortion.";

    //R5.00 OverDrive EQ 1
    PedalKnobHelp[10].Help[2] = "MIX: Adjust the amount of clean EQ signal to distorted.";
    PedalKnobHelp[10].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[10].Help[4] = "150 Hz: Adjust the low freq of the pre gain filter.";
    PedalKnobHelp[10].Help[5] = "400 Hz: Adjust the low mid freq of the pre gain filter.";
    PedalKnobHelp[10].Help[6] = "800 Hz: Adjust the high mid freq of the pre gain filter.";
    PedalKnobHelp[10].Help[7] = "1200 Hz: Adjust the high freq of the pre gain filter.";
    PedalKnobHelp[10].Help[8] = "5000 Hz: Adjust the very high freqs of the pre gain filter.";
    PedalKnobHelp[10].Help[9] = "DRIVE: Adjust the amount of distortion.";
    
    //R5.00 Bright Comp    
    PedalKnobHelp[11].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[11].Help[7] = "COMP: Set the volume level that the compressor begins working. (1.0 = off)";
    PedalKnobHelp[11].Help[8] = "BRIGHT: Increase brightness with compression.";
    PedalKnobHelp[11].Help[11] = "MIX: Set the amount of clean signal to mix with the compressed signal.";

    //R5.00 Howler
    PedalKnobHelp[12].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[12].Help[4] = "MID: Adjust the low freq of the pre gain filter (500-1500Hz).";
    PedalKnobHelp[12].Help[5] = "MID DRIVE: Adjust the pre gain filter peak to unfiltered freqs.";
    PedalKnobHelp[12].Help[6] = "HIGH CUT: Reduce the post gain high freqs (Fizz, 2kHz-12kHz).";
    PedalKnobHelp[12].Help[7] = "DRIVE: Adjust the amount of distortion.";
    PedalKnobHelp[12].Help[8] = "VOICE: Adjust the wah effect sensitivity.";

    //R5.00 Distorty 2 - MD2 OG Amp
    PedalKnobHelp[13].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[13].Help[4] = "LOW CUT: Remove bass before gain to reduce flub (20-520 Hz).";
    PedalKnobHelp[13].Help[5] = "MID FREQ: Adjust the mid freq of the pre gain filter (500-1500 Hz).";
    PedalKnobHelp[13].Help[6] = "MID: Adjust how strong to boost the pre gain mids.";
    PedalKnobHelp[13].Help[7] = "HIGH CUT: Reduce the post gain high freqs (Fizz, 2kHz-7kHz).";
    PedalKnobHelp[13].Help[8] = "DRIVE: Adjust the amount of distortion.";

    //R5.00 Distortion EQ 3
    PedalKnobHelp[14].Help[2] = "MIX: Adjust the amount of clean EQ signal to distorted.";
    PedalKnobHelp[14].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[14].Help[4] = "LOW CUT: Adjust the low freq of the pre gain filter (20-520 Hz).";
    PedalKnobHelp[14].Help[5] = "MID: Adjust the high mid freq of the pre gain filter (500 Hz).";
    PedalKnobHelp[14].Help[6] = "HIGH: Adjust the high freq of the pre gain filter (1500 Hz).";
    PedalKnobHelp[14].Help[7] = "HIGH CUT: Reduce the post gain high freqs (Fizz, 2kHz-12kHz).";
    PedalKnobHelp[14].Help[8] = "DRIVE: Adjust the amount of distortion.";
    
    //R5.00 Amp Enhancer
    PedalKnobHelp[15].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[15].Help[4] = "LOW: Adjust the low freq of the pre Gain filter (50-300 Hz).";
    PedalKnobHelp[15].Help[5] = "LOW DRIVE: Adjust the amount of distortion in the low freq band.";
    PedalKnobHelp[15].Help[6] = "HIGH: Adjust the high freq of the pre Gain filter (500-3000 Hz).";
    PedalKnobHelp[15].Help[7] = "HIGH DRIVE: Adjust the amount of distortion in the high freq band.";
    PedalKnobHelp[15].Help[8] = "POWER: Adjust the amount of full frequency distortion.";

    //R5.00 Simple OD
    PedalKnobHelp[16].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[16].Help[4] = "VOICE: Adjust the freq of the pre gain filter (100-3000 Hz).";
    PedalKnobHelp[16].Help[5] = "WAH: Adjust the pre gain filter Q / Width (.1-1.35).";
    PedalKnobHelp[16].Help[6] = "DRIVE: Adjust the amount of distortion.";
    PedalKnobHelp[16].Help[7] = "SING: Ducked Distortion.";
    PedalKnobHelp[16].Help[8] = "BOOM: Post gain bass boost.";

    //R5.00 70s Crunch
    PedalKnobHelp[17].Help[2] = "MIX: Adjust the amount of clean EQ signal to distorted.";
    PedalKnobHelp[17].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[17].Help[4] = "LOW: Adjust the low freq of the pre gain filter (100 Hz).";
    PedalKnobHelp[17].Help[5] = "LOW MID: Adjust the low mid freq of the pre gain filter (700 Hz).";
    PedalKnobHelp[17].Help[6] = "HIGH MID: Adjust the high mid freq of the pre gain filter (1500 Hz).";
    PedalKnobHelp[17].Help[7] = "HIGH: Adjust the high freq of the pre gain filter (10kHz).";
    PedalKnobHelp[17].Help[8] = "DRIVE: Adjust the amount of distortion.";    
    PedalKnobHelp[17].Help[9] = "HIGH CUT: Reduce the post gain high freqs (Fizz, 2kHz-12kHz).";

    //R5.00 Bass Bronzer
    PedalKnobHelp[18].Help[2] = "MIX: Adjust the mix of clean and effected signal.";
    PedalKnobHelp[18].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[18].Help[4] = "LOW FREQ: Adjust the low freq of the pedal.";
    PedalKnobHelp[18].Help[5] = "LOW: Adjust the amount of low freqs.";
    PedalKnobHelp[18].Help[6] = "HIGH FREQ: Adjust the high freq of the pedal.";
    PedalKnobHelp[18].Help[7] = "HIGH: Adjust the amount of high freqs.";
    
    //R5.00 Thrasher
    PedalKnobHelp[19].Help[2] = "MIX: Apply some clean signal to the effect.";
    PedalKnobHelp[19].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[19].Help[4] = "LOW: Adjust the low freq of the post Gain filter.";
    PedalKnobHelp[19].Help[5] = "MID: Adjust the pre gain mid freq (200-2200Hz).";
    PedalKnobHelp[19].Help[6] = "VOICE: Adjust the pre gain filter Q (.1-1.4).";
    PedalKnobHelp[19].Help[7] = "HIGH: Adjust the high freq of the post Gain filter (800-1800Hz).";
    PedalKnobHelp[19].Help[8] = "HIGH CUT: Reduce post gain high freqs (Fizz).";
    PedalKnobHelp[19].Help[9] = "DRIVE: Adjust the amount of distortion.";
    
    //R5.00 Chimera+
    PedalKnobHelp[20].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[20].Help[4] = "LOW: Adjust the low freq of the pre Gain filter (100-600Hz).";
    PedalKnobHelp[20].Help[5] = "LOW DRIVE: Adjust the amount of distortion in the low freq band.";
    PedalKnobHelp[20].Help[6] = "MID: Adjust the mid freq of the pre Gain filter (200-1200Hz).";
    PedalKnobHelp[20].Help[7] = "MID DRIVE: Adjust the amount of distortion in the mid freq band.";
    PedalKnobHelp[20].Help[8] = "HIGH: Adjust the high freq of the pre Gain filter (500-2500Hz).";
    PedalKnobHelp[20].Help[9] = "HIGH DRIVE:  Adjust the amount of distortion in the high freq band.";

    //R5.00 Fangorn
    PedalKnobHelp[21].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[21].Help[4] = "LOW CUT: Reduce pre gain bass/flub (20-520Hz).";
    PedalKnobHelp[21].Help[5] = "BASS: Adjust the post gain Bass (120 Hz).";
    PedalKnobHelp[21].Help[6] = "MID FREQ: Adjust the freq of the pre Gain mids (400-1400 Hz).";
    PedalKnobHelp[21].Help[7] = "MID: Adjust the balance of Mids to other freqs.";
    PedalKnobHelp[21].Help[8] = "TREBLE: Adjust the post gain Treble (4 kHz)";
    PedalKnobHelp[21].Help[9] = "DRIVE: Adjust the amount of distortion.";

    //R5.00 Speaker Simulator
    PedalKnobHelp[22].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[22].Help[4] = "LOW CUT: Contour the speakers low end (20-220 Hz).";
    PedalKnobHelp[22].Help[5] = "BASS: Adjust the amount of Bass EQ (80 Hz).";
    PedalKnobHelp[22].Help[6] = "MID FREQ: Adjust the mid freq to adjust (200-1700 Hz).";
    PedalKnobHelp[22].Help[7] = "MID: Adjust the balance of Mids to other freqs.";
    PedalKnobHelp[22].Help[8] = "HIGH: Adjust the Treble (2.2 kHz)";
    PedalKnobHelp[22].Help[9] = "HIGH CUT: Contour the speakers high end (2k-12k)";
    PedalKnobHelp[22].Help[10] = "DRIVE: Adjust the amount of distortion. Best for low gain amps.";

    //R5.00 Amp Simulator    
    PedalKnobHelp[23].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[23].Help[4] = "VOICE: Set the style of amp to be used (0-.1, .1-.2, etc). Amps are in order by gain.";
    PedalKnobHelp[23].Help[5] = "LOW CUT: Cut bass entering the gain circuit. Do this first!";
    PedalKnobHelp[23].Help[6] = "BASS: Adjust the amount of Bass EQ. Bass and Low Cut define the low voicing.";
    PedalKnobHelp[23].Help[7] = "MID FREQ: Adjust the mid freq to adjust.";
    PedalKnobHelp[23].Help[8] = "MID: Adjust the balance of Mids to other freqs.";
    PedalKnobHelp[23].Help[9] = "HIGH: Adjust the amount of post gain Treble EQ.";
    PedalKnobHelp[23].Help[10] = "DRIVE: Adjust the amount of distortion.";

    //R5.00 6 Band EQ
    PedalKnobHelp[24].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[24].Help[4] = "100 Hz: Add or remove EQ.";
    PedalKnobHelp[24].Help[5] = "400 Hz: Add or remove EQ.";
    PedalKnobHelp[24].Help[6] = "700 Hz: Add or remove EQ.";
    PedalKnobHelp[24].Help[7] = "1200 Hz: Add or remove EQ.";
    PedalKnobHelp[24].Help[8] = "1800 Hz: Add or remove EQ.";
    PedalKnobHelp[24].Help[9] = "3600 Hz: Add or remove EQ.";

    //R5.00 5 Band EQ
    PedalKnobHelp[25].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[25].Help[4] = "150 Hz: Add or remove EQ.";
    PedalKnobHelp[25].Help[5] = "500 Hz: Add or remove EQ.";
    PedalKnobHelp[25].Help[6] = "1000 Hz: Add or remove EQ.";
    PedalKnobHelp[25].Help[7] = "2000 Hz: Add or remove EQ.";
    PedalKnobHelp[25].Help[8] = "4000 Hz: Add or remove EQ.";

    //R5.00 Stereo EQ
    PedalKnobHelp[26].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[26].Help[4] = "LEFT BASS: Add or remove EQ.";
    PedalKnobHelp[26].Help[5] = "LEFT MID: Add or remove EQ.";
    PedalKnobHelp[26].Help[6] = "LEFT TREBLE: Add or remove EQ.";
    PedalKnobHelp[26].Help[7] = "RIGHT BASS: Add or remove EQ.";
    PedalKnobHelp[26].Help[8] = "RIGHT MID: Add or remove EQ.";
    PedalKnobHelp[26].Help[9] = "RIGHT TREBLE: Add or remove EQ.";
    PedalKnobHelp[26].Help[10] = "BALANCE: Adjust Left or Right side volume.";

    //R5.00 Parametric EQ
    PedalKnobHelp[27].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[27].Help[4] = "LOW: Add or remove Bass (150 Hz).";
    PedalKnobHelp[27].Help[5] = "MID: Add or remove Mids.";
    PedalKnobHelp[27].Help[6] = "MID FREQ: Select the desired frequency to adjust (200-2.2kHz).";
    PedalKnobHelp[27].Help[7] = "MID Q: Adjust the Q of the filter. More or less WAH sound (.1-2).";
    PedalKnobHelp[27].Help[8] = "HIGH: Add or remove Highs.";
    PedalKnobHelp[27].Help[9] = "HIGH FREQ: Select the desired frequency to adjust (1k-6kHz).";
    PedalKnobHelp[27].Help[10] = "HIGH Q: Adjust the Q of the filter. More or less WAH sound (.1-2).";

    //R5.00 Treble Boost
    PedalKnobHelp[28].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[28].Help[4] = "BOOST: Set the brightness or Treble.";
    PedalKnobHelp[28].Help[5] = "BOOST FREQ: Adjust what freq to start boosting the highs. (200-2200Hz).";
    PedalKnobHelp[28].Help[6] = "DRIVE: Adjust the amount of distortion of the pedal.";

    //R5.00 Gates of Hell
    PedalKnobHelp[29].Help[4] = "EXP GATE: Down expander. Fast gate but not as good. Use small amounts.";
    PedalKnobHelp[29].Help[5] = "AVG GATE: Adjust gate based on avg volume. Match Freq for best results.";
    PedalKnobHelp[29].Help[6] = "FREQ GATE: Adjust Hi Cut based on avg vol. Match AVG for best results.";

    //R5.00 Bronzer
    PedalKnobHelp[30].Help[2] = "MIX: Adjust the mix of clean and effected signal.";
    PedalKnobHelp[30].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[30].Help[4] = "LOW FREQ: Adjust the low freq of the pedal.";
    PedalKnobHelp[30].Help[5] = "LOW: Adjust the amount of low freqs.";
    PedalKnobHelp[30].Help[6] = "HIGH FREQ: Adjust the high freq of the pedal.";
    PedalKnobHelp[30].Help[7] = "HIGH: Adjust the amount of high freqs.";
    
    //R5.00 Swell Attack
    PedalKnobHelp[31].Help[3] = "VOLUME: Adjust the loudness of the effect.";
    PedalKnobHelp[31].Help[4] = "ATTACK TIME: How long to fade in the volume.";

    //R5.00 OverDrive EQ 2
    PedalKnobHelp[32].Help[2] = "MIX: Adjust the amount of clean EQ signal to distorted.";
    PedalKnobHelp[32].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[32].Help[4] = "80 Hz: Adjust the low freq of the pre gain filter.";
    PedalKnobHelp[32].Help[5] = "200 Hz: Adjust the low mid freq of the pre gain filter.";
    PedalKnobHelp[32].Help[6] = "400 Hz: Adjust the high mid freq of the pre gain filter.";
    PedalKnobHelp[32].Help[7] = "800 Hz: Adjust the high freq of the pre gain filter.";
    PedalKnobHelp[32].Help[8] = "2400 Hz: Adjust the very high freqs of the pre gain filter.";
    PedalKnobHelp[32].Help[9] = "DRIVE: Adjust the amount of distortion.";
    
    //R5.00 Lame Duck
    PedalKnobHelp[33].Help[3] = "VOL: Set the clean volume. Set to zero when adjusting ducking.";
    PedalKnobHelp[33].Help[4] = "DRIVE: Adjust the level of distortion/Drive.";
    PedalKnobHelp[33].Help[5] = "DUCKING: How much to reduce Drive when playing.";
    PedalKnobHelp[33].Help[6] = "DUCK VOL: Set the volume of the effected signal.";
    PedalKnobHelp[33].Help[7] = "DUCK FREQ 1: Set the freq to boost when not ducking.";
    PedalKnobHelp[33].Help[8] = "DUCK FREQ 2: Set the freq to boost when not ducking.";

    //R5.00 Shelf EQ
    PedalKnobHelp[34].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[34].Help[4] = "LOW: Add or remove Bass.";
    PedalKnobHelp[34].Help[5] = "LOW FREQ: Set the bass frequency (20-520).";
    PedalKnobHelp[34].Help[6] = "MID: Add or remove Mids.";
    PedalKnobHelp[34].Help[7] = "MID FREQ: Set the mid frequency (200-2200).";
    PedalKnobHelp[34].Help[8] = "HIGH: Add or remove Highs.";
    PedalKnobHelp[34].Help[9] = "HIGH FREQ: Set the high frequency (500-5500).";

    //R5.00 Tilted Amp
    PedalKnobHelp[35].Help[3] = "VOL: Set the overall volume of this effect.";
    PedalKnobHelp[35].Help[4] = "TILT: Adjust how tilted the freq response is.";
    PedalKnobHelp[35].Help[5] = "MID: Add or remove Mids.";
    PedalKnobHelp[35].Help[6] = "MID FREQ: Set the mid frequency (400-1400).";
    PedalKnobHelp[35].Help[7] = "HIGH CUT: Reduce high frequenies before gain (500-10500).";
    PedalKnobHelp[35].Help[8] = "DRIVE: Set the amount of distortion.";
    PedalKnobHelp[35].Help[9] = "LOW CUT: Remove very low frequencies.";

    //R5.00 54
    PedalKnobHelp[36].Help[3] = "VOL LEFT: Set the overall volume the Left side effect.";
    PedalKnobHelp[36].Help[4] = "AIR LEFT: Adjust the left highs of the pre Gain filter.";
    PedalKnobHelp[36].Help[5] = "POWER LEFT: Adjust the amount of Left side full frequency distortion.";
    PedalKnobHelp[36].Help[6] = "VOL RIGHT: Set the overall volume the Left side effect.";
    PedalKnobHelp[36].Help[7] = "AIR RIGHT: Adjust the left highs of the pre Gain filter.";
    PedalKnobHelp[36].Help[8] = "POWER RIGHT: Adjust the amount of Left side full frequency distortion.";

}

void MakoDist01AudioProcessorEditor::HELP_DefineModHelp()
{
    /*KNOB_DefinePosition(e_Mod1Rate, 220, 193, 70, 75, "Rate / Gliss", true);
    KNOB_DefinePosition(e_Mod1Depth, 300, 193, 70, 75, "Depth / Decay", true);
    KNOB_DefinePosition(e_Mod1LP, 380, 193, 70, 75, "Tone / Voice", true);
    KNOB_DefinePosition(e_Mod1Mix, 460, 193, 70, 75, "Mix", true);
    KNOB_DefinePosition(e_Mod1Bal, 540, 193, 70, 75, "Balance", true);
    KNOB_DefinePosition(e_Mod1Vol, 620, 193, 70, 75, "Volume", true);*/
    
   
    //Rate, Mix, Depth, Bal, Tone, Vol
    // 0     1     2     3    4     5
    //R5.00 Chorus.
    ModKnobHelp[1].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[1].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[1].Help[2] = "DEPTH: Set how strong the effect will be.";
    ModKnobHelp[1].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[1].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[1].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Tremolo.
    ModKnobHelp[2].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[2].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[2].Help[2] = "DEPTH: Set how strong the effect will be.";
    ModKnobHelp[2].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[2].Help[4] = "TONE: Adjust the effect signals tone.";          
    ModKnobHelp[2].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Mod Filter A AutoWahA
    ModKnobHelp[3].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[3].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[3].Help[2] = "RANGE: Set how far to sweep in frequency.";
    ModKnobHelp[3].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[3].Help[4] = "F SWEEP START: Set the low freq to start sweeping from.";
    ModKnobHelp[3].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Phaser  1 3 5 2 4 6
    ModKnobHelp[4].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[4].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[4].Help[2] = "DEPTH: Set how strong the effect will be.";
    ModKnobHelp[4].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[4].Help[4] = "F SWEEP START: Set the low freq to sweep from.";
    ModKnobHelp[4].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Auto Wah.
    ModKnobHelp[5].Help[0] = "WAH Q: Set the amount of Wah to use (filter Q).";
    ModKnobHelp[5].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[5].Help[2] = "RANGE: Set the high freq to sweep to (Start freq dependent).";
    ModKnobHelp[5].Help[4] = "F SWEEP START: Set the low freq to sweep from (20-500 Hz).";
    ModKnobHelp[5].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[5].Help[4] = "F SWEEP START: Set the low freq to sweep from (20-500 Hz).";
    ModKnobHelp[5].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Octawaver.
    ModKnobHelp[6].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[6].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[6].Help[2] = "STEREO WIDTH: Set the amount of stereo separation between L/R.";    
    ModKnobHelp[6].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[6].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[6].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Organa
    ModKnobHelp[7].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[7].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[7].Help[2] = "STEREO WIDTH: Set the amount of stereo separation between L/R.";
    ModKnobHelp[7].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[7].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[7].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Flanger
    ModKnobHelp[8].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[8].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[8].Help[2] = "DEPTH: Set how strong the effect will be.";
    ModKnobHelp[8].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[8].Help[4] = "REGEN: Set the amount of effected sound to regen.";
    ModKnobHelp[8].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Fiffy
    ModKnobHelp[9].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[9].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[9].Help[2] = "STEREO WIDTH: Set the amount of stereo separation between L/R.";
    ModKnobHelp[9].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[9].Help[4] = "TONE: Adjust the effect signals tone.";    
    ModKnobHelp[9].Help[5] = "VOL: Adjust the overall volume of this block.";
        
    //R5.00 Unichorus
    ModKnobHelp[10].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[10].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[10].Help[2] = "DEPTH: Set how strong the effect will be.";
    ModKnobHelp[10].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[10].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[10].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Wide
    ModKnobHelp[11].Help[0] = "FREQ OFF: Adjust the freq difference between L and R channels. 0 is OFF.";
    ModKnobHelp[11].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[11].Help[2] = "DEL OFF: Set the L/R delay offset. Left (0-0.5) Right (.5-1).";
    ModKnobHelp[11].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[11].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[11].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 MoPho
    ModKnobHelp[12].Help[0] = "GLISS: Set how long it takes to change to the newly played note.";
    ModKnobHelp[12].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[12].Help[2] = "VOICE: Select 1 of 10 voices (0-.1, .1-.2, etc).";
    ModKnobHelp[12].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[12].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[12].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 MOMO.
    ModKnobHelp[13].Help[0] = "GLISS: Set how long it takes to change to the newly played note.";
    ModKnobHelp[13].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[13].Help[2] = "DEPTH: Set how strong the effect will be.";    
    ModKnobHelp[13].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[13].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[13].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Sammy.
    ModKnobHelp[14].Help[0] = "GLISS: Set how long it takes to change to the newly played note.";
    ModKnobHelp[14].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[14].Help[2] = "DECAY: Set the note sensitivity/detection (def=.25).";
    ModKnobHelp[14].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[14].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[14].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Harp.
    ModKnobHelp[15].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[15].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[15].Help[2] = "DECAY: Select how long to sustain notes.";
    ModKnobHelp[15].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[15].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[15].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Rotobox.
    ModKnobHelp[16].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[16].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[16].Help[2] = "DEPTH: Set how smoothly the volume changes.";
    ModKnobHelp[16].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[16].Help[4] = "TONE: Adjust the effect signals tone.";    
    ModKnobHelp[16].Help[5] = "VOL: Adjust the overall volume of this block.";
      
    //R5.00 Mini Echo
    ModKnobHelp[17].Help[0] = "DEL OFF: Set the L/R delay offset.";
    ModKnobHelp[17].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[17].Help[2] = "DEL TIME: Adjust the amount of time between echoes.";
    ModKnobHelp[17].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[17].Help[4] = "REPEAT: How many echoes will be recreated.";
    ModKnobHelp[17].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Mini Verb
    ModKnobHelp[18].Help[0] = "REPEAT: How many echoes will be recreated.";
    ModKnobHelp[18].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[18].Help[2] = "DEL TIME: Adjust the amount of time between echoes.";
    ModKnobHelp[18].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[18].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[18].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Ambience A
    ModKnobHelp[19].Help[0] = "REPEAT: How many echoes will be recreated.";
    ModKnobHelp[19].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[19].Help[2] = "DEL TIME: Adjust the amount of time between echoes.";
    ModKnobHelp[19].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[19].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[19].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Ambience B
    ModKnobHelp[20].Help[0] = "REPEAT: How many echoes will be recreated.";
    ModKnobHelp[20].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[20].Help[2] = "DEL TIME: Adjust the amount of time between echoes.";
    ModKnobHelp[20].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[20].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[20].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Mod Filter B AutoWahB
    ModKnobHelp[21].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[21].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[21].Help[2] = "DEPTH: Adjust the effect strength (Mid Cut).";    
    ModKnobHelp[21].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[21].Help[4] = "STEREO WIDTH: 0-Mono, 1-Stereo.";
    ModKnobHelp[21].Help[5] = "VOL: Adjust the overall volume of this block.";
    
    //R5.00 Mod Filter C AutoWahC
    ModKnobHelp[22].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[22].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[22].Help[2] = "";    
    ModKnobHelp[22].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";    
    ModKnobHelp[22].Help[4] = "";
    ModKnobHelp[22].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Video Game
    ModKnobHelp[23].Help[0] = "RATE: Set how fast the effect will cycle.";
    ModKnobHelp[23].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[23].Help[2] = "SEQUENCE: 10 programmed patterns 0-.1, .1-.2, etc";
    ModKnobHelp[23].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[23].Help[4] = "TONE: Adjust the effect signals tone.";
    ModKnobHelp[23].Help[5] = "VOL: Adjust the overall volume of this block.";

    //R5.00 Chorus.
    ModKnobHelp[24].Help[0] = "RATE 1: Set how fast oscillator 1 will cycle.";
    ModKnobHelp[24].Help[1] = "MIX: Adjust between the effect and clean signals.";
    ModKnobHelp[24].Help[2] = "DEPTH: Set how strong the effect will be.";
    ModKnobHelp[24].Help[3] = "BAL: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[24].Help[4] = "RATE 2: Set how fast oscillator 2 will cycle.";
    ModKnobHelp[24].Help[5] = "VOL: Adjust the overall volume of this block.";

    //Rate, Mix, Depth, Bal, Tone, Vol
    // 0     1     2     3    4     5
    //R5.00 NOTHING - Extra to test crashing.
    ModKnobHelp[25].Help[0] = "WTF 1: Set how fast the effect will cycle.";
    ModKnobHelp[25].Help[1] = "WTF 3: Adjust between the effect and clean signals.";
    ModKnobHelp[25].Help[2] = "WTF 5: 0-Mono, 1-Stereo.";
    ModKnobHelp[25].Help[3] = "WTF 2: Adjust the effects stereo position if in STEREO mode.";
    ModKnobHelp[25].Help[4] = "WTF 4: Adjust the effect signals tone.";
    ModKnobHelp[25].Help[5] = "WTF 5: Adjust the overall volume of this block.";

}
