/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/
//#include <chrono>
#include "PluginProcessor.h"
#include "PluginEditor.h"
#include "cmath" 

//R1.00 DO NOT DECLARE ANY GLOBAL VARIABLES
//R1.00 This may cause major issues when multiple instances are used in DAWs.

//==============================================================================
MakoDist01AudioProcessor::MakoDist01AudioProcessor()
#ifndef JucePlugin_PreferredChannelConfigurations
    : AudioProcessor(BusesProperties()
#if ! JucePlugin_IsMidiEffect
#if ! JucePlugin_IsSynth
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
#endif
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)
#endif
    ),
    
    //R1.00 Added for VALUE TREE.
    parameters (*this, nullptr, "PARAMETERS",
    {
       std::make_unique<juce::AudioParameterInt>("in_enabled","In Enabled", 0, 1, 1),
       std::make_unique<juce::AudioParameterFloat>("in_ngate","In Gate",   .0f, 1.0f, .0f),
       std::make_unique<juce::AudioParameterFloat>("in_fgate","In Gate F", .0f, 1.0f, .0f),
       std::make_unique<juce::AudioParameterFloat>("in_gain","In Gain",    .0f, 1.0f, .5f),
              
       std::make_unique<juce::AudioParameterFloat>("out_bal","Out Balance",   .0f, 1.0f, .5f),
       std::make_unique<juce::AudioParameterFloat>("out_width","Stereo Width",   .0f, 1.0f, .5f),
       std::make_unique<juce::AudioParameterInt>("out_locut","Out Low Cut",  20, 500, 20),
       std::make_unique<juce::AudioParameterInt>("out_hicut","Out High Cut",  2000, 20000, 20000),

        std::make_unique<juce::AudioParameterInt>("amp_mode","Amp Mode",  0, 1, 1),
        std::make_unique<juce::AudioParameterInt>("amp_enabled","Amp Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterInt>("amp_qual","Amp Qual", 0, 3, 3),
        std::make_unique<juce::AudioParameterFloat>("amp_gain","Amp Gain", 0, 1.0f, .3f),
        std::make_unique<juce::AudioParameterInt>("amp_chan","Amp Channel", 0, 199, 1),
        std::make_unique<juce::AudioParameterInt>("amp_lp","Amp Low Pass", 2000, 12000, 12000),
        std::make_unique<juce::AudioParameterFloat>("amp_slope","Amp Slope", .0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterFloat>("amp_thump","Amp Thump", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterFloat>("amp_air","Amp Air", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterInt>("amp_airf","Amp Air F", 500, 3500, 1500),
        std::make_unique<juce::AudioParameterFloat>("amp_boom","Amp Boom", .0f, 1.0f, .8f),
        std::make_unique<juce::AudioParameterFloat>("amp_crisp","Amp Crisp", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("amp_power","Amp Power", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterFloat>("amp_sag","Amp Sag", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterFloat>("amp_clean","Amp Clean Mix", .0f, 1.0f, 0.0f),
        std::make_unique<juce::AudioParameterFloat>("amp_vol","Amp Volume", .0f, 1.0f, .3f),
        std::make_unique<juce::AudioParameterInt>("amp_eqmode","Amp EQ Mode", 0, 19, 3),
        std::make_unique<juce::AudioParameterFloat>("amp_eq1","Amp EQ 1", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("amp_eq2","Amp EQ 2", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("amp_eq3","Amp EQ 3", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("amp_eq4","Amp EQ 4", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("amp_eq5","Amp EQ 5", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("amp_eq6","Amp EQ 6", .0f, 1.0f, .5f),

        std::make_unique<juce::AudioParameterInt>("ir_enabled","IR Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterInt>("ir_qual","IR Qual", 0, 1, 0),
        std::make_unique<juce::AudioParameterInt>("irl","IR Left", 0, 199, 2),
        std::make_unique<juce::AudioParameterInt>("irr","IR Right", 0, 199, 3),
        std::make_unique<juce::AudioParameterFloat>("irl_voice","IR Left Voice", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterFloat>("irr_voice","IR Right Voice", .0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterInt>("irl_size","IR Left Size", -100, 100, 0),
        std::make_unique<juce::AudioParameterInt>("irr_size","IR Right Size", -100, 100, 0),
        std::make_unique<juce::AudioParameterFloat>("irl_vol","IR Left Volume", -1.0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterFloat>("irr_vol","IR Right Volume", -1.0f, 1.0f, 1.0f),

        std::make_unique<juce::AudioParameterInt>("mod1_type","Mod 1 Type", 0, 24, 0),
        std::make_unique<juce::AudioParameterInt>("mod1_loc","Mod 1 Loc", 0, 4, 1),
        std::make_unique<juce::AudioParameterInt>("mod1_enabled","Mod 1 Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterFloat>("mod1_rate","Mod 1 v1", .0f, 1.0f, .1f),
        std::make_unique<juce::AudioParameterFloat>("mod1_mix","Mod 1 v2", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("mod1_depth","Mod 1 v3", .0f, 1.0f, .1f),
        std::make_unique<juce::AudioParameterFloat>("mod1_lp","Mod 1 v4", .0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterFloat>("mod1_bal","Mod 1 Bal", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("mod1_vol","Mod 1 Vol", .0f, 1.0f, .45f),

        std::make_unique<juce::AudioParameterInt>("mod2_type","Mod 2 Type", 0, 24, 0),
        std::make_unique<juce::AudioParameterInt>("mod2_loc","Mod 2 Loc", 0, 4, 1),
        std::make_unique<juce::AudioParameterInt>("mod2_enabled","Mod 2 Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterFloat>("mod2_rate","Mod 2 v1", .0f, 1.0f, .1f),
        std::make_unique<juce::AudioParameterFloat>("mod2_mix","Mod 2 v2", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("mod2_depth","Mod 2 v3", .0f, 1.0f, .1f),
        std::make_unique<juce::AudioParameterFloat>("mod2_lp","Mod 2 v4", .0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterFloat>("mod2_bal","Mod 2 Bal", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("mod2_tone","Mod 2 Tone", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("mod2_vol","Mod 2 Vol", .0f, 1.0f, .45f),

        std::make_unique<juce::AudioParameterInt>("delay_enabled","Delay Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterFloat>("delay_time","Delay Time", .0f, 1.0f, .3f),
        std::make_unique<juce::AudioParameterFloat>("delay_mix","Delay Mix", .0f, 1.0f, .1f),
        std::make_unique<juce::AudioParameterFloat>("delay_offset","Delay Offset", .0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterFloat>("delay_repeat","Delay Repeat", .0f, 1.0f, .3f),
        std::make_unique<juce::AudioParameterFloat>("delay_bal","Delay Balance", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("delay_tone","Delay Tone", .0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterFloat>("delay_duck","Delay Duck", .0f, 1.0f, .0f),

        std::make_unique<juce::AudioParameterInt>("reverb_enabled","Rev Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterInt>("reverb_mode","Rev Mode", 0, 19, 0),
        std::make_unique<juce::AudioParameterFloat>("reverb_mix","Rev Mix", .0f, 1.0f, .1f),
        std::make_unique<juce::AudioParameterFloat>("reverb_time","Rev Time", .0f, 1.0f, .75f),
        std::make_unique<juce::AudioParameterFloat>("reverb_bal","Rev Bal", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("reverb_chor","Rev Chor", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("reverb_size","Rev Size", .0f, 1.0f, .4f),
        std::make_unique<juce::AudioParameterInt>("reverb_lp","Rev LP", 500, 5500, 1500),
        std::make_unique<juce::AudioParameterInt>("reverb_hp","Rev HP", 50, 550, 50),
        std::make_unique<juce::AudioParameterInt>("reverb_pred","Rev PreD", 0, 200, 0),
        std::make_unique<juce::AudioParameterFloat>("reverb_duck","Rev Duck", .0f, 1.0f, .0f),

        std::make_unique<juce::AudioParameterFloat>("mix2_p1on","Mix2 P1 On", .0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterFloat>("mix2_p2on","Mix2 P2 On", .0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterFloat>("mix2_p1l","Mix2 P1 L", .0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterFloat>("mix2_p1r","Mix2 P1 R", .0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterFloat>("mix2_p2l","Mix2 P2 L", .0f, 1.0f, 1.0f),
        std::make_unique<juce::AudioParameterFloat>("mix2_p2r","Mix2 P2 R", .0f, 1.0f, 1.0f),

        std::make_unique<juce::AudioParameterInt>("ped1_mode","Pedal 1 Mode", 0, 37, 0),
        std::make_unique<juce::AudioParameterInt>("ped1_enabled","Pedal 1 Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterFloat>("ped1_mix","Pedal 1 Mix", .0f, 1.0f, .0f), 
        std::make_unique<juce::AudioParameterFloat>("ped1_vol","Pedal 1 Vol", .0f, 1.0f, .5f), 
        std::make_unique<juce::AudioParameterFloat>("ped1_v4","Pedal 1 v4", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v5","Pedal 1 v5", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v6","Pedal 1 v6", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v7","Pedal 1 v7", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v8","Pedal 1 v8", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v9","Pedal 1 v9", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v10","Pedal 1 v10", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v11","Pedal 1 v11", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v12","Pedal 1 v12", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v13","Pedal 1 v13", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v14","Pedal 1 v14", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v15","Pedal 1 v15", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v16","Pedal 1 v16", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v17", "Pedal 1 v17", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v18", "Pedal 1 v18", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped1_v19", "Pedal 1 v19", .0f, 1.0f, .5f),

        std::make_unique<juce::AudioParameterInt>("ped2_mode", "Pedal 2 Mode", 0, 37, 0),
        std::make_unique<juce::AudioParameterInt>("ped2_enabled", "Pedal 2 Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterFloat>("ped2_mix", "Pedal 2 Mix", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterFloat>("ped2_vol", "Pedal 2 Vol", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v4", "Pedal 2 v4", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v5", "Pedal 2 v5", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v6", "Pedal 2 v6", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v7", "Pedal 2 v7", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v8", "Pedal 2 v8", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v9", "Pedal 2 v9", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v10", "Pedal 2 v10", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v11", "Pedal 2 v11", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v12", "Pedal 2 v12", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v13", "Pedal 2 v13", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v14", "Pedal 2 v14", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v15", "Pedal 2 v15", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v16", "Pedal 2 v16", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v17", "Pedal 2 v17", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v18", "Pedal 2 v18", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped2_v19", "Pedal 2 v19", .0f, 1.0f, .5f),

        std::make_unique<juce::AudioParameterInt>("ped3_mode", "Pedal 3 Mode", 0, 37, 0),
        std::make_unique<juce::AudioParameterInt>("ped3_enabled", "Pedal 3 Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterFloat>("ped3_mix", "Pedal 3 Mix", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterFloat>("ped3_vol", "Pedal 3 Vol", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v4", "Pedal 3 v4", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v5", "Pedal 3 v5", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v6", "Pedal 3 v6", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v7", "Pedal 3 v7", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v8", "Pedal 3 v8", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v9", "Pedal 3 v9", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v10", "Pedal 3 v10", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v11", "Pedal 3 v11", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v12", "Pedal 3 v12", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v13", "Pedal 3 v13", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v14", "Pedal 3 v14", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v15", "Pedal 3 v15", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v16", "Pedal 3 v16", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v17", "Pedal 3 v17", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v18", "Pedal 3 v18", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped3_v19", "Pedal 3 v19", .0f, 1.0f, .5f),

        std::make_unique<juce::AudioParameterInt>("ped4_mode", "Pedal 4 Mode", 0, 37, 0),
        std::make_unique<juce::AudioParameterInt>("ped4_enabled", "Pedal 4 Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterFloat>("ped4_mix", "Pedal 4 Mix", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterFloat>("ped4_vol", "Pedal 4 Vol", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v4", "Pedal 4 v4", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v5", "Pedal 4 v5", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v6", "Pedal 4 v6", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v7", "Pedal 4 v7", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v8", "Pedal 4 v8", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v9", "Pedal 4 v9", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v10", "Pedal 4 v10", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v11", "Pedal 4 v11", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v12", "Pedal 4 v12", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v13", "Pedal 4 v13", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v14", "Pedal 4 v14", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v15", "Pedal 4 v15", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v16", "Pedal 4 v16", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v17", "Pedal 4 v17", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v18", "Pedal 4 v18", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped4_v19", "Pedal 4 v19", .0f, 1.0f, .5f),

        std::make_unique<juce::AudioParameterInt>("ped5_mode", "Pedal 5 Mode", 0, 37, 0),
        std::make_unique<juce::AudioParameterInt>("ped5_enabled", "Pedal 5 Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterFloat>("ped5_mix", "Pedal 5 Mix", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterFloat>("ped5_vol", "Pedal 5 Vol", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v4", "Pedal 5 v4", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v5", "Pedal 5 v5", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v6", "Pedal 5 v6", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v7", "Pedal 5 v7", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v8", "Pedal 5 v8", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v9", "Pedal 5 v9", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v10", "Pedal 5 v10", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v11", "Pedal 5 v11", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v12", "Pedal 5 v12", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v13", "Pedal 5 v13", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v14", "Pedal 5 v14", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v15", "Pedal 5 v15", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v16", "Pedal 5 v16", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v17", "Pedal 5 v17", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v18", "Pedal 5 v18", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped5_v19", "Pedal 5 v19", .0f, 1.0f, .5f),

        std::make_unique<juce::AudioParameterInt>("ped6_mode", "Pedal 6 Mode", 0, 37, 0),
        std::make_unique<juce::AudioParameterInt>("ped6_enabled", "Pedal 6 Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterFloat>("ped6_mix", "Pedal 6 Mix", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterFloat>("ped6_vol", "Pedal 6 Vol", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v4", "Pedal 6 v4", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v5", "Pedal 6 v5", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v6", "Pedal 6 v6", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v7", "Pedal 6 v7", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v8", "Pedal 6 v8", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v9", "Pedal 6 v9", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v10", "Pedal 6 v10", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v11", "Pedal 6 v11", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v12", "Pedal 6 v12", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v13", "Pedal 6 v13", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v14", "Pedal 6 v14", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v15", "Pedal 6 v15", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v16", "Pedal 6 v16", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v17", "Pedal 6 v17", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v18", "Pedal 6 v18", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped6_v19", "Pedal 6 v19", .0f, 1.0f, .5f),

        std::make_unique<juce::AudioParameterInt>("ped7_mode", "Pedal 7 Mode", 0, 37, 0),
        std::make_unique<juce::AudioParameterInt>("ped7_enabled", "Pedal 7 Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterFloat>("ped7_mix", "Pedal 7 Mix", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterFloat>("ped7_vol", "Pedal 7 Vol", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v4", "Pedal 7 v4", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v5", "Pedal 7 v5", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v6", "Pedal 7 v6", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v7", "Pedal 7 v7", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v8", "Pedal 7 v8", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v9", "Pedal 7 v9", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v10", "Pedal 7 v10", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v11", "Pedal 7 v11", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v12", "Pedal 7 v12", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v13", "Pedal 7 v13", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v14", "Pedal 7 v14", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v15", "Pedal 7 v15", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v16", "Pedal 7 v16", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v17", "Pedal 7 v17", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v18", "Pedal 7 v18", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped7_v19", "Pedal 7 v19", .0f, 1.0f, .5f),

        std::make_unique<juce::AudioParameterInt>("ped8_mode", "Pedal 8 Mode", 0, 37, 0),
        std::make_unique<juce::AudioParameterInt>("ped8_enabled", "Pedal 8 Enabled", 0, 1, 0),
        std::make_unique<juce::AudioParameterFloat>("ped8_mix", "Pedal 8 Mix", .0f, 1.0f, .0f),
        std::make_unique<juce::AudioParameterFloat>("ped8_vol", "Pedal 8 Vol", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v4", "Pedal 8 v4", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v5", "Pedal 8 v5", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v6", "Pedal 8 v6", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v7", "Pedal 8 v7", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v8", "Pedal 8 v8", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v9", "Pedal 8 v9", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v10", "Pedal 8 v10", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v11", "Pedal 8 v11", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v12", "Pedal 8 v12", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v13", "Pedal 8 v13", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v14", "Pedal 8 v14", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v15", "Pedal 8 v15", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v16", "Pedal 8 v16", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v17", "Pedal 8 v17", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v18", "Pedal 8 v18", .0f, 1.0f, .5f),
        std::make_unique<juce::AudioParameterFloat>("ped8_v19", "Pedal 8 v19", .0f, 1.0f, .5f),

        std::make_unique<juce::AudioParameterInt>("scene1", "Scene 1", 0, 65535, 0),
        std::make_unique<juce::AudioParameterInt>("scene2", "Scene 2", 0, 65535, 0),
        std::make_unique<juce::AudioParameterInt>("scene3", "Scene 3", 0, 65535, 0),
        std::make_unique<juce::AudioParameterInt>("scene4", "Scene 4", 0, 65535, 0),
        std::make_unique<juce::AudioParameterInt>("scene5", "Scene 5", 0, 65535, 0),
        std::make_unique<juce::AudioParameterInt>("scene6", "Scene 6", 0, 65535, 0),
        std::make_unique<juce::AudioParameterInt>("scene7", "Scene 7", 0, 65535, 0),
        std::make_unique<juce::AudioParameterInt>("scene8", "Scene 8", 0, 65535, 0),
        std::make_unique<juce::AudioParameterInt>("scene9", "Scene 9", 0, 65535, 0),
        std::make_unique<juce::AudioParameterInt>("scene10", "Scene 10", 0, 65535, 0),

    }


    )

#endif
{   
   
    //***********************************************************************************
    //R5.00 Set our Setting pointers to the correct parameter memory addresses (values).
    //***********************************************************************************
    //R5.00 INPUT section.
    Setting[e_InEnabled] = parameters.getRawParameterValue("in_enabled");
    Setting[e_InGain] = parameters.getRawParameterValue("in_gain");
    Setting[e_InGate] = parameters.getRawParameterValue("in_ngate");
    Setting[e_InGateF] = parameters.getRawParameterValue("in_fgate");
        
    //R5.00 OUTPUT section.
    Setting[e_OutHP] = parameters.getRawParameterValue("out_locut");
    Setting[e_OutLP] = parameters.getRawParameterValue("out_hicut");

    //R5.00 AMPLIFIER section.    
    Setting[e_AmpMode] = parameters.getRawParameterValue("amp_mode");
    Setting[e_AmpEnabled] = parameters.getRawParameterValue("amp_enabled");
    Setting[e_AmpQual] = parameters.getRawParameterValue("amp_qual");
    Setting[e_AmpGain] = parameters.getRawParameterValue("amp_gain");
    Setting[e_AmpChan] = parameters.getRawParameterValue("amp_chan");
    Setting[e_AmpLP] = parameters.getRawParameterValue("amp_lp");
    Setting[e_AmpSlope] = parameters.getRawParameterValue("amp_slope");
    Setting[e_AmpThump] = parameters.getRawParameterValue("amp_thump");
    Setting[e_AmpAir] = parameters.getRawParameterValue("amp_air");
    Setting[e_AmpAirF] = parameters.getRawParameterValue("amp_airf");
    Setting[e_AmpBoom] = parameters.getRawParameterValue("amp_boom");
    Setting[e_AmpCrisp] = parameters.getRawParameterValue("amp_crisp");
    Setting[e_AmpPower] = parameters.getRawParameterValue("amp_power");
    Setting[e_AmpSag] = parameters.getRawParameterValue("amp_sag");
    Setting[e_AmpClean] = parameters.getRawParameterValue("amp_clean");    
    Setting[e_AmpVol] = parameters.getRawParameterValue("amp_vol");
    Setting[e_AmpEQmode] = parameters.getRawParameterValue("amp_eqmode");
    Setting[e_AmpEQ1] = parameters.getRawParameterValue("amp_eq1");
    Setting[e_AmpEQ2] = parameters.getRawParameterValue("amp_eq2");
    Setting[e_AmpEQ3] = parameters.getRawParameterValue("amp_eq3");
    Setting[e_AmpEQ4] = parameters.getRawParameterValue("amp_eq4");
    Setting[e_AmpEQ5] = parameters.getRawParameterValue("amp_eq5");
    Setting[e_AmpEQ6] = parameters.getRawParameterValue("amp_eq6");

    //R5.00 IMPULSE RESPONSE section.
    //e_IRL, e_IRR, e_IRLVoice, e_IRRVoice, e_IRLSize, e_IRRSize, e_IRLVol, e_IRRVol,    
    Setting[e_IREnabled] = parameters.getRawParameterValue("ir_enabled");
    Setting[e_IRQual] = parameters.getRawParameterValue("ir_qual");
    Setting[e_IRL] = parameters.getRawParameterValue("irl");
    Setting[e_IRR] = parameters.getRawParameterValue("irr");
    Setting[e_IRLVoice] = parameters.getRawParameterValue("irl_voice");
    Setting[e_IRRVoice] = parameters.getRawParameterValue("irr_voice");
    Setting[e_IRLSize] = parameters.getRawParameterValue("irl_size");
    Setting[e_IRRSize] = parameters.getRawParameterValue("irr_size");
    Setting[e_IRLVol] = parameters.getRawParameterValue("irl_vol");
    Setting[e_IRRVol] = parameters.getRawParameterValue("irr_vol");

    //R5.00 MODULATOR 1 section.    
    Setting[e_Mod1Enabled] = parameters.getRawParameterValue("mod1_enabled");
    Setting[e_Mod1Type] = parameters.getRawParameterValue("mod1_type");
    Setting[e_Mod1Loc] = parameters.getRawParameterValue("mod1_loc");
    Setting[e_Mod1Rate] = parameters.getRawParameterValue("mod1_rate");
    Setting[e_Mod1Mix] = parameters.getRawParameterValue("mod1_mix");
    Setting[e_Mod1Depth] = parameters.getRawParameterValue("mod1_depth");
    Setting[e_Mod1Bal] = parameters.getRawParameterValue("mod1_bal");
    Setting[e_Mod1LP] = parameters.getRawParameterValue("mod1_lp");
    Setting[e_Mod1Vol] = parameters.getRawParameterValue("mod1_vol");

    //R5.00 MODULATOR 2 section.    
    Setting[e_Mod2Enabled] = parameters.getRawParameterValue("mod2_enabled");
    Setting[e_Mod2Type] = parameters.getRawParameterValue("mod2_type");
    Setting[e_Mod2Loc] = parameters.getRawParameterValue("mod2_loc");
    Setting[e_Mod2Rate] = parameters.getRawParameterValue("mod2_rate");
    Setting[e_Mod2Mix] = parameters.getRawParameterValue("mod2_mix");
    Setting[e_Mod2Depth] = parameters.getRawParameterValue("mod2_depth");
    Setting[e_Mod2Bal] = parameters.getRawParameterValue("mod2_bal");
    Setting[e_Mod2LP] = parameters.getRawParameterValue("mod2_lp");
    Setting[e_Mod2Vol] = parameters.getRawParameterValue("mod2_vol");

    //R5.00 DELAY section.
    Setting[e_DelEnabled] = parameters.getRawParameterValue("delay_enabled");
    Setting[e_DelTime] = parameters.getRawParameterValue("delay_time");
    Setting[e_DelMix] = parameters.getRawParameterValue("delay_mix");
    Setting[e_DelOffset] = parameters.getRawParameterValue("delay_offset");
    Setting[e_DelRepeat] = parameters.getRawParameterValue("delay_repeat");
    Setting[e_DelBal] = parameters.getRawParameterValue("delay_bal");
    Setting[e_DelTone] = parameters.getRawParameterValue("delay_tone");
    Setting[e_DelDuck] = parameters.getRawParameterValue("delay_duck");

    //R5.00 REVERB section.
    Setting[e_RevEnabled] = parameters.getRawParameterValue("reverb_enabled");
    Setting[e_RevMode] = parameters.getRawParameterValue("reverb_mode");
    Setting[e_RevMix] = parameters.getRawParameterValue("reverb_mix");
    Setting[e_RevTime] = parameters.getRawParameterValue("reverb_time");
    Setting[e_RevBal] = parameters.getRawParameterValue("reverb_bal");
    Setting[e_RevChor] = parameters.getRawParameterValue("reverb_chor");
    Setting[e_RevSize] = parameters.getRawParameterValue("reverb_size");
    Setting[e_RevLP] = parameters.getRawParameterValue("reverb_lp");
    Setting[e_RevHP] = parameters.getRawParameterValue("reverb_hp");
    Setting[e_RevPreD] = parameters.getRawParameterValue("reverb_pred");
    Setting[e_RevDuck] = parameters.getRawParameterValue("reverb_duck");
    //Setting[e_RevPar] = parameters.getRawParameterValue("reverb_parallel");

    
    Setting[e_Mix2P1Enabled] = parameters.getRawParameterValue("mix2_p1on");
    Setting[e_Mix2P2Enabled] = parameters.getRawParameterValue("mix2_p2on");
    Setting[e_Mix2P1L] = parameters.getRawParameterValue("mix2_p1l");
    Setting[e_Mix2P1R] = parameters.getRawParameterValue("mix2_p1r");
    Setting[e_Mix2P2L] = parameters.getRawParameterValue("mix2_p2l");
    Setting[e_Mix2P2R] = parameters.getRawParameterValue("mix2_p2r");

    //R5.00 PEDAL 1 section.    
    Setting[e_P1Mode] = parameters.getRawParameterValue("ped1_mode");
    Setting[e_P1Enabled] = parameters.getRawParameterValue("ped1_enabled");
    Setting[e_P1Mix] = parameters.getRawParameterValue("ped1_mix");
    Setting[e_P1Vol] = parameters.getRawParameterValue("ped1_vol");
    Setting[e_P1Drive1] = parameters.getRawParameterValue("ped1_v4");
    Setting[e_P1Drive2] = parameters.getRawParameterValue("ped1_v5");
    Setting[e_P1Drive3] = parameters.getRawParameterValue("ped1_v6");
    Setting[e_P1Drive4] = parameters.getRawParameterValue("ped1_v7");
    Setting[e_P1F1Gain] = parameters.getRawParameterValue("ped1_v8");
    Setting[e_P1F1Freq] = parameters.getRawParameterValue("ped1_v9");
    Setting[e_P1F1Q] = parameters.getRawParameterValue("ped1_v10");
    Setting[e_P1F2Gain] = parameters.getRawParameterValue("ped1_v11");
    Setting[e_P1F2Freq] = parameters.getRawParameterValue("ped1_v12");
    Setting[e_P1F2Q] = parameters.getRawParameterValue("ped1_v13");
    Setting[e_P1F3Gain] = parameters.getRawParameterValue("ped1_v14");
    Setting[e_P1F3Freq] = parameters.getRawParameterValue("ped1_v15");
    Setting[e_P1F3Q] = parameters.getRawParameterValue("ped1_v16");
    Setting[e_P1F4Gain] = parameters.getRawParameterValue("ped1_v17");
    Setting[e_P1F4Freq] = parameters.getRawParameterValue("ped1_v18");
    Setting[e_P1F4Q] = parameters.getRawParameterValue("ped1_v19");

    //R5.00 PEDAL 2 section.
    Setting[e_P2Mode] = parameters.getRawParameterValue("ped2_mode");
    Setting[e_P2Enabled] = parameters.getRawParameterValue("ped2_enabled");
    Setting[e_P2Mix] = parameters.getRawParameterValue("ped2_mix");
    Setting[e_P2Vol] = parameters.getRawParameterValue("ped2_vol");
    Setting[e_P2Drive1] = parameters.getRawParameterValue("ped2_v4");
    Setting[e_P2Drive2] = parameters.getRawParameterValue("ped2_v5");
    Setting[e_P2Drive3] = parameters.getRawParameterValue("ped2_v6");
    Setting[e_P2Drive4] = parameters.getRawParameterValue("ped2_v7");
    Setting[e_P2F1Gain] = parameters.getRawParameterValue("ped2_v8");
    Setting[e_P2F1Freq] = parameters.getRawParameterValue("ped2_v9");
    Setting[e_P2F1Q] = parameters.getRawParameterValue("ped2_v10");
    Setting[e_P2F2Gain] = parameters.getRawParameterValue("ped2_v11");
    Setting[e_P2F2Freq] = parameters.getRawParameterValue("ped2_v12");
    Setting[e_P2F2Q] = parameters.getRawParameterValue("ped2_v13");
    Setting[e_P2F3Gain] = parameters.getRawParameterValue("ped2_v14");
    Setting[e_P2F3Freq] = parameters.getRawParameterValue("ped2_v15");
    Setting[e_P2F3Q] = parameters.getRawParameterValue("ped2_v16");
    Setting[e_P2F4Gain] = parameters.getRawParameterValue("ped2_v17");
    Setting[e_P2F4Freq] = parameters.getRawParameterValue("ped2_v18");
    Setting[e_P2F4Q] = parameters.getRawParameterValue("ped2_v19");

    //R5.00 PEDAL 3 section.
    Setting[e_P3Mode] = parameters.getRawParameterValue("ped3_mode");
    Setting[e_P3Enabled] = parameters.getRawParameterValue("ped3_enabled");
    Setting[e_P3Mix] = parameters.getRawParameterValue("ped3_mix");
    Setting[e_P3Vol] = parameters.getRawParameterValue("ped3_vol");
    Setting[e_P3Drive1] = parameters.getRawParameterValue("ped3_v4");
    Setting[e_P3Drive2] = parameters.getRawParameterValue("ped3_v5");
    Setting[e_P3Drive3] = parameters.getRawParameterValue("ped3_v6");
    Setting[e_P3Drive4] = parameters.getRawParameterValue("ped3_v7");
    Setting[e_P3F1Gain] = parameters.getRawParameterValue("ped3_v8");
    Setting[e_P3F1Freq] = parameters.getRawParameterValue("ped3_v9");
    Setting[e_P3F1Q] = parameters.getRawParameterValue("ped3_v10");
    Setting[e_P3F2Gain] = parameters.getRawParameterValue("ped3_v11");
    Setting[e_P3F2Freq] = parameters.getRawParameterValue("ped3_v12");
    Setting[e_P3F2Q] = parameters.getRawParameterValue("ped3_v13");
    Setting[e_P3F3Gain] = parameters.getRawParameterValue("ped3_v14");
    Setting[e_P3F3Freq] = parameters.getRawParameterValue("ped3_v15");
    Setting[e_P3F3Q] = parameters.getRawParameterValue("ped3_v16");
    Setting[e_P3F4Gain] = parameters.getRawParameterValue("ped3_v17");
    Setting[e_P3F4Freq] = parameters.getRawParameterValue("ped3_v18");
    Setting[e_P3F4Q] = parameters.getRawParameterValue("ped3_v19");

    //R5.00 PEDAL 4 section.
    Setting[e_P4Mode] = parameters.getRawParameterValue("ped4_mode");
    Setting[e_P4Enabled] = parameters.getRawParameterValue("ped4_enabled");
    Setting[e_P4Mix] = parameters.getRawParameterValue("ped4_mix");
    Setting[e_P4Vol] = parameters.getRawParameterValue("ped4_vol");
    Setting[e_P4Drive1] = parameters.getRawParameterValue("ped4_v4");
    Setting[e_P4Drive2] = parameters.getRawParameterValue("ped4_v5");
    Setting[e_P4Drive3] = parameters.getRawParameterValue("ped4_v6");
    Setting[e_P4Drive4] = parameters.getRawParameterValue("ped4_v7");
    Setting[e_P4F1Gain] = parameters.getRawParameterValue("ped4_v8");
    Setting[e_P4F1Freq] = parameters.getRawParameterValue("ped4_v9");
    Setting[e_P4F1Q] = parameters.getRawParameterValue("ped4_v10");
    Setting[e_P4F2Gain] = parameters.getRawParameterValue("ped4_v11");
    Setting[e_P4F2Freq] = parameters.getRawParameterValue("ped4_v12");
    Setting[e_P4F2Q] = parameters.getRawParameterValue("ped4_v13");
    Setting[e_P4F3Gain] = parameters.getRawParameterValue("ped4_v14");
    Setting[e_P4F3Freq] = parameters.getRawParameterValue("ped4_v15");
    Setting[e_P4F3Q] = parameters.getRawParameterValue("ped4_v16");
    Setting[e_P4F4Gain] = parameters.getRawParameterValue("ped4_v17");
    Setting[e_P4F4Freq] = parameters.getRawParameterValue("ped4_v18");
    Setting[e_P4F4Q] = parameters.getRawParameterValue("ped4_v19");

    //R5.00 PEDAL 5 section.
    Setting[e_P5Mode] = parameters.getRawParameterValue("ped5_mode");
    Setting[e_P5Enabled] = parameters.getRawParameterValue("ped5_enabled");
    Setting[e_P5Mix] = parameters.getRawParameterValue("ped5_mix");
    Setting[e_P5Vol] = parameters.getRawParameterValue("ped5_vol");
    Setting[e_P5Drive1] = parameters.getRawParameterValue("ped5_v4");
    Setting[e_P5Drive2] = parameters.getRawParameterValue("ped5_v5");
    Setting[e_P5Drive3] = parameters.getRawParameterValue("ped5_v6");
    Setting[e_P5Drive4] = parameters.getRawParameterValue("ped5_v7");
    Setting[e_P5F1Gain] = parameters.getRawParameterValue("ped5_v8");
    Setting[e_P5F1Freq] = parameters.getRawParameterValue("ped5_v9");
    Setting[e_P5F1Q] = parameters.getRawParameterValue("ped5_v10");
    Setting[e_P5F2Gain] = parameters.getRawParameterValue("ped5_v11");
    Setting[e_P5F2Freq] = parameters.getRawParameterValue("ped5_v12");
    Setting[e_P5F2Q] = parameters.getRawParameterValue("ped5_v13");
    Setting[e_P5F3Gain] = parameters.getRawParameterValue("ped5_v14");
    Setting[e_P5F3Freq] = parameters.getRawParameterValue("ped5_v15");
    Setting[e_P5F3Q] = parameters.getRawParameterValue("ped5_v16");
    Setting[e_P5F4Gain] = parameters.getRawParameterValue("ped5_v17");
    Setting[e_P5F4Freq] = parameters.getRawParameterValue("ped5_v18");
    Setting[e_P5F4Q] = parameters.getRawParameterValue("ped5_v19");

    //R5.00 PEDAL 6 section.
    Setting[e_P6Mode] = parameters.getRawParameterValue("ped6_mode");
    Setting[e_P6Enabled] = parameters.getRawParameterValue("ped6_enabled");
    Setting[e_P6Mix] = parameters.getRawParameterValue("ped6_mix");
    Setting[e_P6Vol] = parameters.getRawParameterValue("ped6_vol");
    Setting[e_P6Drive1] = parameters.getRawParameterValue("ped6_v4");
    Setting[e_P6Drive2] = parameters.getRawParameterValue("ped6_v5");
    Setting[e_P6Drive3] = parameters.getRawParameterValue("ped6_v6");
    Setting[e_P6Drive4] = parameters.getRawParameterValue("ped6_v7");
    Setting[e_P6F1Gain] = parameters.getRawParameterValue("ped6_v8");
    Setting[e_P6F1Freq] = parameters.getRawParameterValue("ped6_v9");
    Setting[e_P6F1Q] = parameters.getRawParameterValue("ped6_v10");
    Setting[e_P6F2Gain] = parameters.getRawParameterValue("ped6_v11");
    Setting[e_P6F2Freq] = parameters.getRawParameterValue("ped6_v12");
    Setting[e_P6F2Q] = parameters.getRawParameterValue("ped6_v13");
    Setting[e_P6F3Gain] = parameters.getRawParameterValue("ped6_v14");
    Setting[e_P6F3Freq] = parameters.getRawParameterValue("ped6_v15");
    Setting[e_P6F3Q] = parameters.getRawParameterValue("ped6_v16");
    Setting[e_P6F4Gain] = parameters.getRawParameterValue("ped6_v17");
    Setting[e_P6F4Freq] = parameters.getRawParameterValue("ped6_v18");
    Setting[e_P6F4Q] = parameters.getRawParameterValue("ped6_v19");

    //R5.00 PEDAL 7 section.
    Setting[e_P7Mode] = parameters.getRawParameterValue("ped7_mode");
    Setting[e_P7Enabled] = parameters.getRawParameterValue("ped7_enabled");
    Setting[e_P7Mix] = parameters.getRawParameterValue("ped7_mix");
    Setting[e_P7Vol] = parameters.getRawParameterValue("ped7_vol");
    Setting[e_P7Drive1] = parameters.getRawParameterValue("ped7_v4");
    Setting[e_P7Drive2] = parameters.getRawParameterValue("ped7_v5");
    Setting[e_P7Drive3] = parameters.getRawParameterValue("ped7_v6");
    Setting[e_P7Drive4] = parameters.getRawParameterValue("ped7_v7");
    Setting[e_P7F1Gain] = parameters.getRawParameterValue("ped7_v8");
    Setting[e_P7F1Freq] = parameters.getRawParameterValue("ped7_v9");
    Setting[e_P7F1Q] = parameters.getRawParameterValue("ped7_v10");
    Setting[e_P7F2Gain] = parameters.getRawParameterValue("ped7_v11");
    Setting[e_P7F2Freq] = parameters.getRawParameterValue("ped7_v12");
    Setting[e_P7F2Q] = parameters.getRawParameterValue("ped7_v13");
    Setting[e_P7F3Gain] = parameters.getRawParameterValue("ped7_v14");
    Setting[e_P7F3Freq] = parameters.getRawParameterValue("ped7_v15");
    Setting[e_P7F3Q] = parameters.getRawParameterValue("ped7_v16");
    Setting[e_P7F4Gain] = parameters.getRawParameterValue("ped7_v17");
    Setting[e_P7F4Freq] = parameters.getRawParameterValue("ped7_v18");
    Setting[e_P7F4Q] = parameters.getRawParameterValue("ped7_v19");

    //R5.00 PEDAL 8 section.
    Setting[e_P8Mode] = parameters.getRawParameterValue("ped8_mode");
    Setting[e_P8Enabled] = parameters.getRawParameterValue("ped8_enabled");
    Setting[e_P8Mix] = parameters.getRawParameterValue("ped8_mix");
    Setting[e_P8Vol] = parameters.getRawParameterValue("ped8_vol");
    Setting[e_P8Drive1] = parameters.getRawParameterValue("ped8_v4");
    Setting[e_P8Drive2] = parameters.getRawParameterValue("ped8_v5");
    Setting[e_P8Drive3] = parameters.getRawParameterValue("ped8_v6");
    Setting[e_P8Drive4] = parameters.getRawParameterValue("ped8_v7");
    Setting[e_P8F1Gain] = parameters.getRawParameterValue("ped8_v8");
    Setting[e_P8F1Freq] = parameters.getRawParameterValue("ped8_v9");
    Setting[e_P8F1Q] = parameters.getRawParameterValue("ped8_v10");
    Setting[e_P8F2Gain] = parameters.getRawParameterValue("ped8_v11");
    Setting[e_P8F2Freq] = parameters.getRawParameterValue("ped8_v12");
    Setting[e_P8F2Q] = parameters.getRawParameterValue("ped8_v13");
    Setting[e_P8F3Gain] = parameters.getRawParameterValue("ped8_v14");
    Setting[e_P8F3Freq] = parameters.getRawParameterValue("ped8_v15");
    Setting[e_P8F3Q] = parameters.getRawParameterValue("ped8_v16");
    Setting[e_P8F4Gain] = parameters.getRawParameterValue("ped8_v17");
    Setting[e_P8F4Freq] = parameters.getRawParameterValue("ped8_v18");
    Setting[e_P8F4Q] = parameters.getRawParameterValue("ped8_v19");

    Setting[e_Scene1] = parameters.getRawParameterValue("scene1");
    Setting[e_Scene2] = parameters.getRawParameterValue("scene2");
    Setting[e_Scene3] = parameters.getRawParameterValue("scene3");
    Setting[e_Scene4] = parameters.getRawParameterValue("scene4");
    Setting[e_Scene5] = parameters.getRawParameterValue("scene5");
    Setting[e_Scene6] = parameters.getRawParameterValue("scene6");
    Setting[e_Scene7] = parameters.getRawParameterValue("scene7");
    Setting[e_Scene8] = parameters.getRawParameterValue("scene8");
    Setting[e_Scene9] = parameters.getRawParameterValue("scene9");
    Setting[e_Scene10] = parameters.getRawParameterValue("scene10");

    //R5.00 Get Sample Rate.
    makoSampleRate = MakoDist01AudioProcessor::getSampleRate();
    if (makoSampleRate < 21000) makoSampleRate = 48000;
    if (193000 < makoSampleRate) makoSampleRate = 48000;
    makoSampleRateInv = 1.0f / makoSampleRate;

    Mako_Program_Construct();
}

MakoDist01AudioProcessor::~MakoDist01AudioProcessor()
{
    //R3.00 This should never be called unless closing as the save button was pressed.
    if (DefAmp_Save) Mako_ExternalData_Save();   
}

//==============================================================================
const juce::String MakoDist01AudioProcessor::getName() const
{
    return JucePlugin_Name;
}

bool MakoDist01AudioProcessor::acceptsMidi() const
{
   #if JucePlugin_WantsMidiInput
    return true;
   #else
    return false;
   #endif
}

bool MakoDist01AudioProcessor::producesMidi() const
{
   #if JucePlugin_ProducesMidiOutput
    return true;
   #else
    return false;
   #endif
}

bool MakoDist01AudioProcessor::isMidiEffect() const
{
   #if JucePlugin_IsMidiEffect
    return true;
   #else
    return false;
   #endif
}

double MakoDist01AudioProcessor::getTailLengthSeconds() const
{
    return 0.0;
}

int MakoDist01AudioProcessor::getNumPrograms()
{
    return 1;   // NB: some hosts don't cope very well if you tell them there are 0 programs,
                // so this should be at least 1, even if you're not really implementing programs.
}

int MakoDist01AudioProcessor::getCurrentProgram()
{
    return 0;
}

void MakoDist01AudioProcessor::setCurrentProgram (int index)
{
}

const juce::String MakoDist01AudioProcessor::getProgramName (int index)
{
    return {};
}

void MakoDist01AudioProcessor::changeProgramName (int index, const juce::String& newName)
{
}

//==============================================================================
void MakoDist01AudioProcessor::prepareToPlay (double sampleRate, int samplesPerBlock)
{
    // Use this method as the place to do any pre-playback
    // initialisation that you need..
    Mako_Program_Update(false);
}

void MakoDist01AudioProcessor::releaseResources()
{
    // When playback stops, you can use this as an opportunity to free up any
    // spare memory, etc.
}

#ifndef JucePlugin_PreferredChannelConfigurations
bool MakoDist01AudioProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
  #if JucePlugin_IsMidiEffect
    juce::ignoreUnused (layouts);
    return true;
  #else
    // This is the place where you check if the layout is supported.
    // In this template code we only support mono or stereo.
    // Some plugin hosts, such as certain GarageBand versions, will only
    // load plugins that support stereo bus layouts.
    if (layouts.getMainOutputChannelSet() != juce::AudioChannelSet::mono()
     && layouts.getMainOutputChannelSet() != juce::AudioChannelSet::stereo())
        return false;

    // This checks if the input layout matches the output layout
   #if ! JucePlugin_IsSynth
    if (layouts.getMainOutputChannelSet() != layouts.getMainInputChannelSet())
        return false;
   #endif

    return true;
  #endif
}
#endif

//R5.00 Process all audio buffers.
void MakoDist01AudioProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer& midiMessages)
{
    juce::ScopedNoDenormals noDenormals;
    auto totalNumInputChannels  = getTotalNumInputChannels();
    auto totalNumOutputChannels = getTotalNumOutputChannels();
    float tS;
    float tS2;
    float tMixSample = 0.0f;
    int tAmpMode = int(*Setting[e_AmpMode] + .1f);
    
    //R1.00 Update our output and input PEAK VOLUME variables.
    makoClip_Display = makoClip_Peak * 100;
    makoClip_Peak *= .99f;
    makoClip_Display2 = makoClip_Peak2 * 100; 
    makoClip_Peak2 *= .99f;
    
    //R5.00 Used for Process Block Timer.
    //auto Block_Start = std::chrono::steady_clock::now();

    //R1.00 Make a copy of sample rate. JUCE says this is the best place to read it.
    makoSampleRate = MakoDist01AudioProcessor::getSampleRate();
    makoSampleRateInv = 1.0f / makoSampleRate;

    //R1.00 Handle any settings changes made in Editor. 
    while (0 < makoSettingsChanged) Mako_SettingsUpdate(true);
    
    // JUCE NOTES
    // In case we have more outputs than inputs, this code clears any output
    // channels that didn't contain input data, (because these aren't
    // guaranteed to be empty - they may contain garbage).
    // This is here to avoid people getting screaming feedback
    // when they first compile a plugin, but obviously you don't need to keep
    // this code if your algorithm always overwrites all the output channels.
    for (auto i = totalNumInputChannels; i < totalNumOutputChannels; ++i)
        buffer.clear (i, 0, buffer.getNumSamples());

    //JUCE NOTES
    // This is the place where you'd normally do the guts of your plugin's
    // audio processing...
    // Make sure to reset the state if your inner loop is processing
    // the samples and the outer loop is handling the channels.
    // Alternatively, you can process the samples with the channels
    // interleaved by keeping the same state.
    
    //R2.22 Create an array to hold the MONO audio data. Size will be unknown.
    int BScnt = buffer.getNumSamples();
    std::vector <float> channelMonoData(BScnt, 0.0f);  
    
    //R2.22 Loop thru all of the channels of audio and adjust the audio buffers for each channel.
    for (int channel = 0; channel < totalNumInputChannels; ++channel)
    {
        auto* channelData = buffer.getWritePointer (channel);
    
        //R5.00 If selected, create an IMPULSE RESPONSE in the audio data.
        if (makoIRPulse == 1)
        {
            if (channel == 0)
            {
                //R5.00 Clear the audio buffer, track that we have created the IR pulse, and set the pulse val in the audio buffer.
                for (int samp = 0; samp < BScnt; samp++) channelData[samp] = 0.0f;
                if (!makoTriggerIR[channel])
                {
                    makoTriggerIR[channel] = true;
                    channelData[0] = 1.0f;
                    makoIRPulse_Count = 0;          //R5.00 Reset the IR pulse counter.
                }                
            }
        }
       

        //*********************************************************************************************
        //R5.00 MAKO INFORMATION
        //R5.00 This app has two paths, AMP (Path 1) and CLEAN (Path 2). 
        //R5.00 Path 1 uses the normal controls to gain distortion and filtering.
        //R5.00 Path 2 does not get amplified and merges after the amplifier.            
        //*********************************************************************************************

        //R2.11 Process the AUDIO buffer data.
        for (int samp = 0; samp < BScnt; samp++)
        {   
            //R1.00 Get SAMPLE
            tS = buffer.getSample(channel, samp);    //R1.00 Get the RAW untouched sample. 

            //R2.10 Show Tune in HELP window.
            if ((makoTune) && (channel == 0)) Mako_Tuner(tS);

            //R1.00 Frequency Test. Test var val changes as test stages proceed.
            if (makoFreqTest == e_FTrunning) tS = Mako_FreqTest(channel);

            //R1.00 Noise gate and Attack effects.
            tS = Mako_FX_InputEffects(tS, channel);

            //R5.00 Track our input volume for Editor INPUT view.
            if (makoClip_Input[channel] < abs(tS)) makoClip_Input[channel] = abs(tS);

            // **************************************************
            // R5.00 CLEAN PATH
            // **************************************************
            if (DoMix2)
            {
                //R2.00 Path2/Mix Balance.
                tMixSample = tS; 

                //R2.23 Apply Effects PEDALS. 
                if (DoPed4Enabled) tMixSample = Mako_PEDAL_Audio(tMixSample, channel, 4);
                if (DoPed5Enabled) tMixSample = Mako_PEDAL_Audio(tMixSample, channel, 5);

                //R1.00 Input VU Meter - Store the loudest Sample. Verify we are not clipping in the mod section!
                if (makoClip_Peak2 < abs(tMixSample)) makoClip_Peak2 = abs(tMixSample);
                tMixSample = Mako_Clip(tMixSample);

                //R2.23 Apply MOD effects.
                if ((DoMod1Loc == 1) && DoMod1) tMixSample = Mako_Modulate(tMixSample, channel);
                if ((DoMod2Loc == 1) && DoMod2) tMixSample = Mako_Modulate2(tMixSample, channel);

                //R2.23 Apply final PEDAL. 
                if (DoPed6Enabled) tMixSample = Mako_PEDAL_Audio(tMixSample, channel, 6);
            }

            //**************************************************
            //R1.00 AMPLIFIER PATH
            //R2.22 Changed from MONO to Amp_Mode.
            //**************************************************
            if (DoMix1)
            {
                if (channel == 0)
                {
                    //R2.00 Apply Effects PEDALS. 
                    if (DoPed1Enabled) tS = Mako_PEDAL_Audio(tS, channel, 1);
                    if (DoPed2Enabled) tS = Mako_PEDAL_Audio(tS, channel, 2);

                    //R1.00 Input VU Meter - Store the loudest Sample. Verify we are not clipping in the mod section!
                    if (makoClip_Peak2 < abs(tS)) makoClip_Peak2 = abs(tS);
                    tS = Mako_Clip(tS);

                    //R5.00 Apply MOD effects.                
                    if ((DoMod1Loc == 2) && DoMod1) tS = Mako_Modulate(tS, channel);
                    if ((DoMod2Loc == 2) && DoMod2) tS = Mako_Modulate2(tS, channel);

                    //R2.23 Apply final PEDAL. 
                    if (DoPed3Enabled) tS = Mako_PEDAL_Audio(tS, channel, 3);

                    //R2.22 Do clean amp or IR based input EQ Amps.
                    //R4.00 Do FINAL EQ.
                    if (InputEQ_PreEQ) tS = Mako_Amp_EQ(tS * .01f, channel);

                    //R5.00 Do selected Amp simulation.
                    if (DoAmp)
                    {
                        //R4.00 Apply high/low pass filters to shape signal before gain stage.
                        if (DoAmpBoom) tS = Mako_FX_Boom(tS, channel);
                        if (DoAmpCrisp) tS = Mako_FX_Crisp(tS, channel);

                        //R5.00 Amplifier Sag.
                        if (DoAmpSag) tS = Mako_Amp_Sag(tS, channel);

                        tS = (this->*fptr_Amp_Audio)(tS, channel);
                    }

                    //R2.21 Calc Speaker Thump and AIR.
                    if (DoAmpThump) tS = Mako_FX_Thump(tS, channel);
                    if (DoAmpAir)  tS = Mako_FX_Air(tS, channel);
                
                    //R5.00 Store Sample for Right Channel.
                    if (tAmpMode) channelMonoData[samp] = tS;

                    //R1.00 Apply Impulse Response.
                    if (DoIR) tS = Mako_CabSim(tS, channel);

                    //R4.00 Do FINAL EQ.
                    if (!InputEQ_PreEQ) tS = Mako_Amp_EQ(tS * .1f, channel);

                    // R1.00 POWER AMP STAGE for POST EQ Power Amp (default).                 
                    if (DoAmpPower) tS = tanhf(tS * Amp_Opt_Power);

                    //R5.00 Store our max value for sag calc.
                    InputEQ_MaxGain_New = tS;

                    //R4.00 LOW PASS - Removes harshness. Moved to position after POWER to remove crispyness.
                    if (DoAmpLP) tS = Filter_Calc_BiQuad(tS, channel, &fil_Amp_LP);

                    //R2.22 Store the mono signal(Chan 0) calculated up to this point to be used as Chan 1 data.
                    if (tAmpMode == 0) channelMonoData[samp] = tS;
                }
            }
            else
            {
                //R5.00 MIX2 PATH 1 is OFF, mute this paths audio.
                tS = 0.0f;
            }

            //R5.00 If processing Right channel (1), pull stored mono data from Chan 0.
            if (channel) tS = channelMonoData[samp];

            //R5.00 If in STEREO mode, apply Right channel calcs AFTER the amp.
            if ((tAmpMode == 1) && (channel))
            {
                //R1.00 Apply Impulse Response.
                if (DoIR) tS = Mako_CabSim(tS, channel);

                //R4.00 Do FINAL EQ.
                if (!InputEQ_PreEQ) tS = Mako_Amp_EQ(tS * .1f, channel);

                // R1.00 POWER AMP STAGE for POST EQ Power Amp (default).                 
                if (DoAmpPower) tS = tanhf(tS * Amp_Opt_Power);

                //R4.00 LOW PASS - Removes harshness. Moved to position after POWER to remove crispyness.
                if (DoAmpLP) tS = Filter_Calc_BiQuad(tS, channel, &fil_Amp_LP);
            }

            //R5.00 Mix our two signal paths after the amp section.
            tS = Mako_Volume_Final(tS, channel);
            tS = (tS * Mix2_P1Vol[channel]) + (tMixSample * Mix2_P2Vol[channel]);
            
            tS = Mako_Clip(tS);

            //R5.00 Apply post amp FX. 
            if (DoPed7Enabled) tS = Mako_PEDAL_Audio(tS, channel, 7);
            if (DoPed8Enabled) tS = Mako_PEDAL_Audio(tS, channel, 8);
            if ((DoMod1Loc == 3) && DoMod1) tS = Mako_Modulate(tS, channel);
            if ((DoMod2Loc == 3) && DoMod2) tS = Mako_Modulate2(tS, channel);
            if (DoDelMix) tS = Mako_FX_Delay(tS, channel);
            if (DoRevMix) tS = Mako_FX_Reverb(tS, channel);
            
            //R1.00 Post gain - HI/LO CUTS
            //R2.21 THESE MUST BE USED or DC offset may occur.
            tS = Mako_EQ_Output_Filters(tS, channel);

            //R1.00 Track our highest peak volume. 
            tS2 = abs(tS);             
            if (makoClip_Output[channel] < tS2) makoClip_Output[channel] = tS2;
            if (makoClip_Peak < tS2) makoClip_Peak = tS2;

            //R1.00 Store loudest sample for Freq Response test.
            if (makoFreqTest == e_FTrunning)
            {
                if ((channel == 0) && (makoFreqTestMax < tS2)) makoFreqTestMax = tS2;
            }
            
            //R5.00 Test for clipping.
            tS = Mako_Clip(tS);

            //R5.00 Save the updated audio into the playback buffer.
            channelData[samp] = tS;

            //R5.00 IR PULSE TEST
            if (makoIRPulse == 1)
            {
                if ((channel == 0) && (makoIRPulse_Count < 2060))
                {
                    makoIRPulse_Data[makoIRPulse_Count] = tS;
                    makoIRPulse_Count++;                    
                }
            }
        }       
    }

    ////R5.00 Used for Process Block Timer.
    //auto Block_Stop = std::chrono::steady_clock::now();    
    //auto duration = std::chrono::duration_cast<std::chrono::microseconds>(Block_Stop - Block_Start);
    //Process_Block_Timer = duration.count();
}

//R1.00 Clip signal to -1 and 1.
float MakoDist01AudioProcessor::Mako_Clip(float tSample)
{
    float tS = tSample;

    if (.9999f < tS)
        tS = .9999f;
    else if (tS < -.9999f)
        tS = -.9999f;

    return tS;
}

//R5.00 Clip sample if needed and flag indicator lights a clip has occurred.
float MakoDist01AudioProcessor::Mako_Clip_Mod(float tSample, int ModNum)
{
    float tS = tSample;
    
    if (.9999f < tS)
    {
        tS = .9999f;
        Indicator_Mod[ModNum] = 1;
    }
    else if (tS < -.9999f)
    {
        tS = -.9999f;
        Indicator_Mod[ModNum] = 1;
    }   

    return tS;
}

//R5.00 Apply any INPUT effects: Gain and Gates.
//R5.00 This func must not be bypassed so signal_avg and Gain are calced.
float MakoDist01AudioProcessor::Mako_FX_InputEffects(float tSample, int channel)
{
    float Gain;
    float tS = tSample;

    //R5.00 Track our Input Signal Average (Absolute vals).
    Signal_AVG[channel] = (Signal_AVG[channel] * RATI50ms) + (abs(tS) * RAT50ms);

    tS *= *Setting[e_InGain] * 2.0f;

    //R5.00 Apply the Noise Gate effects.
    if (DoInEffects)
    {
        //R5.00 Apply the Gain Gate.        
        In_NGateAvg[channel] = Signal_AVG[channel];
        if (In_NGateAvg[channel] < In_NGateLim)
        {
            Gain = 1.0f - ((In_NGateLim - In_NGateAvg[channel]) / In_NGateLim);
            tS *= Gain;
            makoClip_InputGate[channel] = true;
        }

        //R5.00 Apply the Freq Gate.
        Gain = 1.0f;
        if (In_NGateAvg[channel] < In_FGateLim)
        {
            Gain = 1.0f - ((In_FGateLim - In_NGateAvg[channel]) / In_FGateLim);
            if (Gain < 0.0f) Gain = 0.0f;
            tS = (tS * Gain) + (In_FGateLast[channel] * (1.0f - Gain));
            In_FGateLast[channel] = tS;
            makoClip_InputGate[channel] = true;
        }
    }

    return tS;
}

//R3.00 Reduce lows entering the IR gain calcs.
float MakoDist01AudioProcessor::Mako_FX_Boom(float tSample, int channel)
{  
   return Filter_Calc_BiQuad(tSample, channel, &fil_Amp_Boom);
}

//R3.00 Reduce highs entering the IR gain calcs.
float MakoDist01AudioProcessor::Mako_FX_Crisp(float tSample, int channel)
{
    return Filter_Calc_BiQuad(tSample, channel, &fil_Amp_Crisp);
}

//R5.00 Apply the amp THUMP effect. Low Freq boost.
float MakoDist01AudioProcessor::Mako_FX_Thump(float tSample, int channel)
{
    float tS = Filter_Calc_BiQuad(tSample, channel, &fil_AmpThump);
    return tSample + tanhf(tS * Amp_Opt_Thump); // *Setting[e_AmpThump] * 4.0f);
}

//R5.00 Apply the amp AIR effect. High Freq boost.
float MakoDist01AudioProcessor::Mako_FX_Air(float tSample, int channel)
{
    float tS = Filter_Calc_BiQuad(tSample, channel, &fil_AmpAir);
    return tSample + tanhf(tS * Amp_Opt_Air); // *Setting[e_AmpAir] * 4.0f);
}

//R1.00 FINAL Volume.
float MakoDist01AudioProcessor::Mako_Volume_Final(float tSample, int channel)
{
    float tS = tSample;
    
    //R1.00 Slowly fade volume in when making PRESET changes.
    if (*Setting[e_AmpVol] < Amp_Vol)
        Amp_Vol = *Setting[e_AmpVol];
    else
        Amp_Vol = (Amp_Vol * RATI1000ms) + (*Setting[e_AmpVol] * RAT1000ms);
       
    //R2.22 Apply VOLUME.
    tS = tS * (Amp_Vol * Amp_Vol * 15.0f);

    //R1.00 Final CLIP. Flag that we are clipping.
    if (tS < -.9999f)
    {
        tS = -.9999f;
        makoClipStage = 2;
    }
    else if (.9999f < tS)
    {
        tS = .9999f;
        makoClipStage = 2;
    }

    return tS;
}

//R5.00 Create sin wave sweep from 20 Hz to 20 kHz. 
float MakoDist01AudioProcessor::Mako_FreqTest(int channel)
{
    float max = -999.0f;

    //R1.00 Try to get the output channels in sync.
    if (channel == 0) makoFreqTestStart = 1;
    if (makoFreqTestStart == 0) return 0.0f;    

    //R1.00 We are starting the test.
    if (makoFreqTest_F[channel] < 1)
    {
        for (int t = 0; t < 20002; t++) makoFreqGfxAmpl[t] = -500.0f;
        makoFreqGfxStart = 20;
        makoFreqGfxStop = 20;
        makoFreqTest_F[channel] = 19;
        makoFreqTest_A[channel] = 100.0f;
        makoFreqTest_Stp[channel] = 0.0f;
    }

    //R1.00 Update our current sine wave.
    makoFreqTest_A[channel] += makoFreqTest_Stp[channel];
    
    //R2.22 Add more cycles at high freqs.
    float SampleStop = pi2 * 2.0f;
    //if (5000.f < makoFreqTest_F[channel]) SampleStop = pi2 * 2.0f;

    if (SampleStop < makoFreqTest_A[channel]) 
    {
        //R1.00 Store our latest max value.
        if (channel == 0)
        {
            makoFreqGfxAmpl[makoFreqTest_F[channel]] = 20 * log10(makoFreqTestMax);
            makoFreqTestMax = 0.0;
            makoFreqGfxStop = makoFreqTest_F[channel] + 1;
        }

        //R1.00 We have cycled one whole sine wave, so start the next frequency.
        makoFreqTest_F[channel] += 1;        

        //R1.00 If we have swept 20000 kHz, end the test. 
        //R1.00 If we end on channel 0, channel 1 may not be completed.
        if (20001 < makoFreqTest_F[channel])
        {
            makoFreqTest_F[0] = 0;
            makoFreqTest_F[1] = 0;
            makoFreqTest = e_FTcomplete;    //R1.00 Turn off the freq test. 
            makoFreqTestStart = 0;

            //R5.00 Normalize the measurement data.
            //R5.00 Get loudest amplitude.
            for (int t = 20; t <= 20000; t++)
                if (max < makoFreqGfxAmpl[t]) max = makoFreqGfxAmpl[t];

            //R5.00 Normalize to 0 dB, clip at -50 dB on the low side. 
            max = 0.0f - max;
            for (int t = 20; t <= 20000; t++)
            {
                makoFreqGfxAmpl[t] += max;
                if (makoFreqGfxAmpl[t] < -50.0f) makoFreqGfxAmpl[t] = -50.0f;
            }

        }

        //R1.00 Restart the sine wave at 0 radians and calc new radians/sample rate. 
        makoFreqTest_A[channel] = 0.0f;
        makoFreqTest_Stp[channel] = pi2 / ((1.0f / makoFreqTest_F[channel]) * makoSampleRate);
    }

    //R1.00 Return the current sine wave sample. Scale between 0 to .1    
    return sinf(makoFreqTest_A[channel]) * .05f;
}

/*
float MakoDist01AudioProcessor::Mako_TuneA(int channel)
{
    //R1.00 Try to get the output channels in sync.
    if (channel == 0) makoTuneTestStart = true;
    if (!makoTuneTestStart) return 0.0f;

    //R1.00 Update our current sine wave.
    makoTuneA1[channel] += makoTuneStp1[channel];  

    //R1.00 We need to loop 0 - 6.283 (pi2). If Sine Wave does not loop the freq will wander from lack of precision.
    if (pi2 < makoTuneA1[channel]) makoTuneA1[channel] = makoTuneA1[channel] - pi2;

    return (sinf(makoTuneA1[channel]) + sinf(makoTuneA1[channel] * makoTuneH1[makoTuneNote])) * .05f;
}
*/

//R2.00 EQ 0 - 5 Band
void MakoDist01AudioProcessor::EQ_Set_0()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = false;
    Amp_EQ7.Enabled = false;
    Amp_EQ8.Enabled = false;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;

    Amp_EQ1.Freq = 150.0f;
    Amp_EQ2.Freq = 500.0f;
    Amp_EQ3.Freq = 1200.0f;
    Amp_EQ4.Freq = 2500.0f;
    Amp_EQ5.Freq = 5500.0f;

    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .707f;
    Amp_EQ3.Q = .35f;
    Amp_EQ4.Q = .707f;
    Amp_EQ5.Q = 1.414f;
}

//R2.00 EQ 1
void MakoDist01AudioProcessor::EQ_Set_1()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = false;
    Amp_EQ7.Enabled = false;
    Amp_EQ8.Enabled = false;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;

    Amp_EQ1.Freq = 100.0f;  
    Amp_EQ2.Freq = 330.0f;  
    Amp_EQ3.Freq = 700.0f;
    Amp_EQ4.Freq = 1800.0f; 
    Amp_EQ5.Freq = 5000.0f;

    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .707f;
    Amp_EQ3.Q = .350f;
    Amp_EQ4.Q = .150f;
    Amp_EQ5.Q = .350f;
}

//R2.00 EQ 2
void MakoDist01AudioProcessor::EQ_Set_2()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = false;
    Amp_EQ7.Enabled = false;
    Amp_EQ8.Enabled = false;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;

    Amp_EQ1.RangedB = 12.0f;
    Amp_EQ2.RangedB = 12.0f;
    Amp_EQ3.RangedB = 12.0f;
    Amp_EQ4.RangedB = 12.0f;
    Amp_EQ5.RangedB = 12.0f;

    Amp_EQ1.Freq = 80.0f;
    Amp_EQ2.Freq = 220.0f;
    Amp_EQ3.Freq = 750.0f;
    Amp_EQ4.Freq = 2200.0f;
    Amp_EQ5.Freq = 6600.0f;

    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .35f;
    Amp_EQ3.Q = .35f;
    Amp_EQ4.Q = .35f;
    Amp_EQ5.Q = .35f;
}

//R2.00 EQ 3
void MakoDist01AudioProcessor::EQ_Set_3()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;
    Amp_EQ7.Enabled = false;
    Amp_EQ8.Enabled = false;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 12.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 12.0f;
    Amp_EQ6.RangedB = 12.0f;

    Amp_EQ1.Freq = 120.0f;
    Amp_EQ2.Freq = 600.0f;
    Amp_EQ3.Freq = 2000.0f;
    Amp_EQ4.Freq = 10000.0f;
    Amp_EQ5.Freq = 80.0f;
    Amp_EQ6.Freq = 1500.0f;

    Amp_EQ1.Q = .35f;
    Amp_EQ2.Q = .35f;
    Amp_EQ3.Q = .15f;
    Amp_EQ4.Q = .15f;
    Amp_EQ5.Q = 1.414f;
    Amp_EQ6.Q = 1.414f;

}

//R2.00 EQ 4
void MakoDist01AudioProcessor::EQ_Set_4()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = false;
    Amp_EQ7.Enabled = false;
    Amp_EQ8.Enabled = false;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;

    Amp_EQ1.Freq = 100.0f;
    Amp_EQ2.Freq = 400.0f;
    Amp_EQ3.Freq = 1000.0f;
    Amp_EQ4.Freq = 2500.0f;
    Amp_EQ5.Freq = 6600.0f;

    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .35f;
    Amp_EQ3.Q = .35f;
    Amp_EQ4.Q = .35f;
    Amp_EQ5.Q = .707f;

}

//R2.00 EQ 5
void MakoDist01AudioProcessor::EQ_Set_5()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;
    Amp_EQ7.Enabled = false;
    Amp_EQ8.Enabled = false;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 50.0f;
    Amp_EQ2.Freq = 120.0f;
    Amp_EQ3.Freq = 240.0f;
    Amp_EQ4.Freq = 500.0f;
    Amp_EQ5.Freq = 1000.0f;
    Amp_EQ6.Freq = 2200.0f;

    Amp_EQ1.Q = .35f;
    Amp_EQ2.Q = .707f;
    Amp_EQ3.Q = .707f;
    Amp_EQ4.Q = .707f;
    Amp_EQ5.Q = .707f;
    Amp_EQ6.Q = .35f;
}

//R2.00 EQ 6
void MakoDist01AudioProcessor::EQ_Set_6()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;
    Amp_EQ7.Enabled = false;
    Amp_EQ8.Enabled = false;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 80.0f;
    Amp_EQ2.Freq = 300.0f;
    Amp_EQ3.Freq = 900.0f;
    Amp_EQ4.Freq = 1500.0f;
    Amp_EQ5.Freq = 3000.0f;
    Amp_EQ6.Freq = 6000.0f;

    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .35f;
    Amp_EQ3.Q = .35f;
    Amp_EQ4.Q = .35f;
    Amp_EQ5.Q = .35f;
    Amp_EQ6.Q = .707f;
}

//R2.00 EQ 7
void MakoDist01AudioProcessor::EQ_Set_7()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;
    Amp_EQ7.Enabled = false;
    Amp_EQ8.Enabled = false;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 100.0f;
    Amp_EQ2.Freq = 400.0f;
    Amp_EQ3.Freq = 1000.0f;
    Amp_EQ4.Freq = 2000.0f;
    Amp_EQ5.Freq = 4000.0f;
    Amp_EQ6.Freq = 8000.0f;

    Amp_EQ1.Q = .1f;
    Amp_EQ2.Q = .5f;
    Amp_EQ3.Q = .35f;
    Amp_EQ4.Q = .35f;
    Amp_EQ5.Q = .35f;
    Amp_EQ6.Q = .1f;
}

//R2.00 EQ 8
void MakoDist01AudioProcessor::EQ_Set_8()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;
    Amp_EQ7.Enabled = false;
    Amp_EQ8.Enabled = false;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 80.0f;
    Amp_EQ2.Freq = 400.0f;
    Amp_EQ3.Freq = 750.0f;
    Amp_EQ4.Freq = 1500.0f;
    Amp_EQ5.Freq = 3000.0f;
    Amp_EQ6.Freq = 6000.0f;

    Amp_EQ1.Q = .35f;
    Amp_EQ2.Q = .5f;
    Amp_EQ3.Q = .5f;
    Amp_EQ4.Q = .35f;
    Amp_EQ5.Q = .2f;
    Amp_EQ6.Q = .1f;
}

//R2.00 EQ 9
void MakoDist01AudioProcessor::EQ_Set_9()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;
    //Amp_EQ7.Enabled = true;
    //Amp_EQ8.Enabled = true;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;
    //Amp_EQ7.Gain = .50f;
    //Amp_EQ8.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;
    //Amp_EQ7.RangedB = 24.0f;
    //Amp_EQ8.RangedB = 24.0f;

    Amp_EQ1.Freq = 80.0f;
    Amp_EQ2.Freq = 200.0f;
    Amp_EQ3.Freq = 400.0f;
    Amp_EQ4.Freq = 800.0f;
    Amp_EQ5.Freq = 1600.0f;
    Amp_EQ6.Freq = 3200.0f;
    //Amp_EQ7.Freq = 2800.0f;
    //Amp_EQ8.Freq = 6600.0f;

    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .707f;
    Amp_EQ3.Q = .707f;
    Amp_EQ4.Q = .35f;
    Amp_EQ5.Q = .707f;
    Amp_EQ6.Q = .707f;
    //Amp_EQ7.Q = .707f;
    //Amp_EQ8.Q = .707f;
}

void MakoDist01AudioProcessor::EQ_Set_10()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;
    //Amp_EQ7.Enabled = true;
    //Amp_EQ8.Enabled = true;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;
    //Amp_EQ7.Gain = .50f;
    //Amp_EQ8.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;
    //Amp_EQ7.RangedB = 24.0f;
    //Amp_EQ8.RangedB = 24.0f;

    Amp_EQ1.Freq = 100.0f;
    Amp_EQ2.Freq = 450.0f;
    Amp_EQ3.Freq = 700.0f;
    Amp_EQ4.Freq = 900.0f;
    Amp_EQ5.Freq = 1500.0f;
    Amp_EQ6.Freq = 3000.0f;
    //Amp_EQ7.Freq = 3000.0f;
    //Amp_EQ8.Freq = 6000.0f;

    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .707f;
    Amp_EQ3.Q = .35f;
    Amp_EQ4.Q = .35f;
    Amp_EQ5.Q = .707f;
    Amp_EQ6.Q = .35f;
    //Amp_EQ7.Q = .707f;
    //Amp_EQ8.Q = .707f;
}

void MakoDist01AudioProcessor::EQ_Set_11()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;
    
    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;
    
    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;
    
    Amp_EQ1.Freq = 80.0f;
    Amp_EQ2.Freq = 180.0f;
    Amp_EQ3.Freq = 600.0f;
    Amp_EQ4.Freq = 1200.0f;
    Amp_EQ5.Freq = 2000.0f;
    Amp_EQ6.Freq = 4000.0f;
   
    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .707f;
    Amp_EQ3.Q = .35f;
    Amp_EQ4.Q = .35f;
    Amp_EQ5.Q = .35f;
    Amp_EQ6.Q = .35f;
    //Amp_EQ7.Q = .707f;
    //Amp_EQ8.Q = .707f;
}

void MakoDist01AudioProcessor::EQ_Set_12()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 120.0f;
    Amp_EQ2.Freq = 450.0f;
    Amp_EQ3.Freq = 800.0f;
    Amp_EQ4.Freq = 1000.0f;
    Amp_EQ5.Freq = 1500.0f;
    Amp_EQ6.Freq = 2200.0f;

    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .707f;
    Amp_EQ3.Q = .707f;
    Amp_EQ4.Q = .707f;
    Amp_EQ5.Q = 1.414f;
    Amp_EQ6.Q = .35f;
}

void MakoDist01AudioProcessor::EQ_Set_13()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 100.0f;
    Amp_EQ2.Freq = 200.0f;
    Amp_EQ3.Freq = 400.0f;
    Amp_EQ4.Freq = 800.0f;
    Amp_EQ5.Freq = 1600.0f;
    Amp_EQ6.Freq = 3200.0f;

    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .707f;
    Amp_EQ3.Q = .707f;
    Amp_EQ4.Q = .707f;
    Amp_EQ5.Q = .707f;
    Amp_EQ6.Q = .707f;
}

void MakoDist01AudioProcessor::EQ_Set_14()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 80.0f;
    Amp_EQ2.Freq = 500.0f;
    Amp_EQ3.Freq = 900.0f;
    Amp_EQ4.Freq = 1400.0f;
    Amp_EQ5.Freq = 2500.0f;
    Amp_EQ6.Freq = 5000.0f;

    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .707f;
    Amp_EQ3.Q = .707f;
    Amp_EQ4.Q = .35f;
    Amp_EQ5.Q = .707;
    Amp_EQ6.Q = .35f;
}

void MakoDist01AudioProcessor::EQ_Set_15()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 200.0f;
    Amp_EQ2.Freq = 700.0f;
    Amp_EQ3.Freq = 1200.0f;
    Amp_EQ4.Freq = 1900.0f;
    Amp_EQ5.Freq = 3000.0f;
    Amp_EQ6.Freq = 8000.0f;

    Amp_EQ1.Q = .35f;
    Amp_EQ2.Q = .707f;
    Amp_EQ3.Q = .707f;
    Amp_EQ4.Q = .35f;
    Amp_EQ5.Q = .707;
    Amp_EQ6.Q = .35f;
}

void MakoDist01AudioProcessor::EQ_Set_16()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 50.0f;
    Amp_EQ2.Freq = 120.0f;
    Amp_EQ3.Freq = 300.0f;
    Amp_EQ4.Freq = 600.0f;
    Amp_EQ5.Freq = 900.0f;
    Amp_EQ6.Freq = 4000.0f;

    Amp_EQ1.Q = .707f;
    Amp_EQ2.Q = .707f;
    Amp_EQ3.Q = .707f;
    Amp_EQ4.Q = .707f;
    Amp_EQ5.Q = .707;
    Amp_EQ6.Q = .35f;
}

void MakoDist01AudioProcessor::EQ_Set_17()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = false;
    Amp_EQ5.Enabled = false;
    Amp_EQ6.Enabled = false;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 30.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 30.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 20.0f;
    Amp_EQ2.Freq = 700.0f;
    Amp_EQ3.Freq = 10000.0f;
    //Amp_EQ4.Freq = 600.0f;
    //Amp_EQ5.Freq = 900.0f;
    //Amp_EQ6.Freq = 4000.0f;

    Amp_EQ1.Q = .1f;
    Amp_EQ2.Q = .35f;
    Amp_EQ3.Q = .1f;
    //Amp_EQ4.Q = .707f;
    //Amp_EQ5.Q = .707;
    //Amp_EQ6.Q = .35f;
}

void MakoDist01AudioProcessor::EQ_Set_18()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 60.0f;
    Amp_EQ2.Freq = 240.0f;
    Amp_EQ3.Freq = 660.0f;
    Amp_EQ4.Freq = 1200.0f;
    Amp_EQ5.Freq = 2400.0f;
    Amp_EQ6.Freq = 10000.0f;

    Amp_EQ1.Q = .1f;
    Amp_EQ2.Q = .35f;
    Amp_EQ3.Q = .5f;
    Amp_EQ4.Q = .5f;
    Amp_EQ5.Q = .5f;
    Amp_EQ6.Q = .1f;
}

void MakoDist01AudioProcessor::EQ_Set_19()
{
    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ6.Enabled = true;

    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ6.Gain = .50f;

    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;

    Amp_EQ1.Freq = 100.0f;
    Amp_EQ2.Freq = 350.0f;
    Amp_EQ3.Freq = 700.0f;
    Amp_EQ4.Freq = 1400.0f;
    Amp_EQ5.Freq = 2800.0f;
    Amp_EQ6.Freq = 10000.0f;

    Amp_EQ1.Q = .1f;
    Amp_EQ2.Q = .35f;
    Amp_EQ3.Q = .5f;
    Amp_EQ4.Q = .5f;
    Amp_EQ5.Q = .5f;
    Amp_EQ6.Q = .1f;
}


void MakoDist01AudioProcessor::EQ_Set_Filters()
{
    //R2.00 AMPLIFIER EQ
    if ((Amp_EQ1.Enabled) && (SettingRqd[e_AmpEQ1]))
    {
        Mako_UpdateLastVar(e_AmpEQ1);
        Filter_BP_Coeffs((*Setting[e_AmpEQ1] - .5f) * Amp_EQ1.RangedB, Amp_EQ1.Freq, Amp_EQ1.Q, &fil_Amp_EQ1);
    }
    if ((Amp_EQ2.Enabled) && (SettingRqd[e_AmpEQ2]))
    {
        Mako_UpdateLastVar(e_AmpEQ2);
        Filter_BP_Coeffs((*Setting[e_AmpEQ2] - .5f) * Amp_EQ2.RangedB, Amp_EQ2.Freq, Amp_EQ2.Q, &fil_Amp_EQ2);
    }
    if ((Amp_EQ3.Enabled) && (SettingRqd[e_AmpEQ3]))
    {
        Mako_UpdateLastVar(e_AmpEQ3);
        Filter_BP_Coeffs((*Setting[e_AmpEQ3] - .5f) * Amp_EQ3.RangedB, Amp_EQ3.Freq, Amp_EQ3.Q, &fil_Amp_EQ3);
    }
    if ((Amp_EQ4.Enabled) && (SettingRqd[e_AmpEQ4]))
    {
        Mako_UpdateLastVar(e_AmpEQ4);
        Filter_BP_Coeffs((*Setting[e_AmpEQ4] - .5f) * Amp_EQ4.RangedB, Amp_EQ4.Freq, Amp_EQ4.Q, &fil_Amp_EQ4);
    }
    if ((Amp_EQ5.Enabled) && (SettingRqd[e_AmpEQ5]))
    {
        Mako_UpdateLastVar(e_AmpEQ5);
        Filter_BP_Coeffs((*Setting[e_AmpEQ5] - .5f) * Amp_EQ5.RangedB, Amp_EQ5.Freq, Amp_EQ5.Q, &fil_Amp_EQ5);
    }
    if ((Amp_EQ6.Enabled) && (SettingRqd[e_AmpEQ6]))
    {
        Mako_UpdateLastVar(e_AmpEQ6);
        Filter_BP_Coeffs((*Setting[e_AmpEQ6] - .5f) * Amp_EQ6.RangedB, Amp_EQ6.Freq, Amp_EQ6.Q, &fil_Amp_EQ6);
    }
    
}

void MakoDist01AudioProcessor::EQ_Set_Values()
{
    //R5.00 Setup the selected EQ style.
    switch (int(*Setting[e_AmpEQmode]))
    {
    case 0: EQ_Set_0(); break;
    case 1: EQ_Set_1(); break;
    case 2: EQ_Set_2(); break;
    case 3: EQ_Set_3(); break;
    case 4: EQ_Set_4(); break;
    case 5: EQ_Set_5(); break;
    case 6: EQ_Set_6(); break;
    case 7: EQ_Set_7(); break;
    case 8: EQ_Set_8(); break;
    case 9: EQ_Set_9(); break;
    case 10: EQ_Set_10(); break;
    case 11: EQ_Set_11(); break;
    case 12: EQ_Set_12(); break;
    case 13: EQ_Set_13(); break;
    case 14: EQ_Set_14(); break;
    case 15: EQ_Set_15(); break;
    case 16: EQ_Set_16(); break;
    case 17: EQ_Set_17(); break;
    case 18: EQ_Set_18(); break;
    case 19: EQ_Set_19(); break;
    }
}

//R1.00 Some settings need to be calculated here instead of editor. 
void MakoDist01AudioProcessor::Mako_SettingsUpdate(bool UpdateParms)
{   
    int StartCount = makoSettingsChanged;

    //R3.00 User has requested a database reload.
    if (DefAmp_Reload == 1)
    {
        Mako_ExternalData_Load(true);
        DefAmp_Reload = 2;           //R3.00 Reload request complete.
        makoEditorNeedsUpdated = 1;  //R3.00 Flag editor to rebuild its amp lists.
    }

    //R3.00 We have unsaved database edits, save.
    if (DefAmp_Save)  { DefAmp_Save = false;  Mako_ExternalData_Save(); }
    
    //**********************************************************
    //R4.00 Amp Settings
    //**********************************************************
    if (SettingRqd[e_AmpGain])
    {
        Amp_Pre_Gain = 1.0f + (*Setting[e_AmpGain] * *Setting[e_AmpGain] * InputEQ_GainRange);
        Mako_UpdateLastVar(e_AmpGain);
    }
    if (SettingRqd[e_AmpSlope]) Mako_UpdateLastVar(e_AmpSlope);
    if (SettingRqd[e_AmpThump]) { Amp_Opt_Thump = 1.0f + (*Setting[e_AmpThump] * 4.0f);  Mako_UpdateLastVar(e_AmpThump); }
    if (SettingRqd[e_AmpAir])   { Amp_Opt_Air = 1.0f + (*Setting[e_AmpAir] * 4.0f);      Mako_UpdateLastVar(e_AmpAir);   }
    if (SettingRqd[e_AmpPower]) { Amp_Opt_Power = 1.0f + (*Setting[e_AmpPower] * 10.0f); Mako_UpdateLastVar(e_AmpPower); }
    if (SettingRqd[e_AmpClean]) { Amp_Pre_Clean = *Setting[e_AmpClean] * 10.0f; Mako_UpdateLastVar(e_AmpClean); }
    if (SettingRqd[e_AmpVol]) Mako_UpdateLastVar(e_AmpVol);
    
    //R5.00 Set values based on mode before calculating. 
    if (SettingRqd[e_AmpEQmode])
    {
        Mako_UpdateLastVar(e_AmpEQmode);
        EQ_Set_Values();
        EQ_Set_Filters();
    }    
    if (SettingRqd[e_AmpAirF]) { Mako_UpdateLastVar(e_AmpAirF); Filter_HP_Coeffs(*Setting[e_AmpAirF], &fil_AmpAir); }
    if (SettingRqd[e_AmpLP])   { Mako_UpdateLastVar(e_AmpLP); 
    Filter_LP_Coeffs(*Setting[e_AmpLP], &fil_Amp_LP);   }       
    if (SettingRqd[e_AmpChan]) { Mako_UpdateLastVar(e_AmpChan); Mako_Amp_Set();  }   
    if (SettingRqd[e_AmpQual])
    {
        Mako_UpdateLastVar(e_AmpQual);

        switch (int(*Setting[e_AmpQual]))
        {
        case 0: Amp_Qual_Max = 128; break;
        case 1: Amp_Qual_Max = 256; break;
        case 2: Amp_Qual_Max = 512; break;
        case 3: Amp_Qual_Max = 1024; break;
        }
    }

    EQ_Set_Filters();

    //R3.00 Added Boom and Crisp.
    if (SettingRqd[e_AmpBoom])
    {
        Mako_UpdateLastVar(e_AmpBoom);        
        Filter_FO_HP_Coeffs(20.0f + ((1.0f - *Setting[e_AmpBoom]) * 1000.0f), &fil_Amp_Boom);
    }
    if (SettingRqd[e_AmpCrisp])
    {
        Mako_UpdateLastVar(e_AmpCrisp);
        Filter_FO_LP_Coeffs(500.0f + *Setting[e_AmpCrisp] * 5000.0f, &fil_Amp_Crisp);
    }
    if (SettingRqd[e_AmpSag])
    {
        Mako_UpdateLastVar(e_AmpSag);
        InputEQ_SagScaler = *Setting[e_AmpSag] * *Setting[e_AmpSag] * *Setting[e_AmpSag] * 5.0f;        
    }
    

    //**********************************************************
    //R4.00 INPUT Settings.
    //********************************************************** 
    if (SettingRqd[e_InEnabled]) Mako_UpdateLastVar(e_InEnabled);
    if (SettingRqd[e_InGain]) Mako_UpdateLastVar(e_InGain);

    //R5.00 New gate added.
    if (SettingRqd[e_InGate])
    {
        Mako_UpdateLastVar(e_InGate);
        In_NGateLim = *Setting[e_InGate] * *Setting[e_InGate] * *Setting[e_InGate];
    }
    if (SettingRqd[e_InGateF])
    {
        Mako_UpdateLastVar(e_InGateF);
        In_FGateLim = *Setting[e_InGateF] * *Setting[e_InGateF] * *Setting[e_InGateF];
    }    

    //**********************************************************
    //R5.00 OUTPUT VARS.
    //**********************************************************    
    if (SettingRqd[e_OutLP])
    {
        Mako_UpdateLastVar(e_OutLP);
        Filter_LP_Coeffs(Setting_Last[e_OutLP], &fil_Out_LP);
    }
    if (SettingRqd[e_OutHP])
    {
        Mako_UpdateLastVar(e_OutHP);
        Filter_HP_Coeffs(Setting_Last[e_OutHP], &fil_Out_HP);
    }   

    
    //**********************************************************
    //R5.00 MODULATION SETTINGS
    //**********************************************************
    if (SettingRqd[e_Mod1Enabled]) Mako_UpdateLastVar(e_Mod1Enabled);
    if (SettingRqd[e_Mod2Enabled]) Mako_UpdateLastVar(e_Mod2Enabled);

    if (SettingRqd[e_Mod1Mix]) Mako_UpdateLastVar(e_Mod1Mix);
    if (SettingRqd[e_Mod2Mix]) Mako_UpdateLastVar(e_Mod2Mix);

    if (SettingRqd[e_Mod1Vol]) Mako_UpdateLastVar(e_Mod1Vol);
    if (SettingRqd[e_Mod2Vol]) Mako_UpdateLastVar(e_Mod2Vol);

    if (SettingRqd[e_Mod1Rate])  { Mako_UpdateLastVar(e_Mod1Rate); Setup_Mod1(int(*Setting[e_Mod1Type])); }
    if (SettingRqd[e_Mod1Depth]) { Mako_UpdateLastVar(e_Mod1Depth); Setup_Mod1(int(*Setting[e_Mod1Type])); }
    
    if (SettingRqd[e_Mod2Rate]) { Mako_UpdateLastVar(e_Mod2Rate); Setup_Mod2(int(*Setting[e_Mod2Type])); }
    if (SettingRqd[e_Mod2Depth]) { Mako_UpdateLastVar(e_Mod2Depth); Setup_Mod2(int(*Setting[e_Mod2Type])); }
    
    if (SettingRqd[e_Mod1Type]) { Mako_UpdateLastVar(e_Mod1Type); Setup_Mod1_FunctionPointer(int(*Setting[e_Mod1Type])); Setup_Mod1(int(*Setting[e_Mod1Type])); }
    if (SettingRqd[e_Mod2Type]) { Mako_UpdateLastVar(e_Mod2Type); Setup_Mod2_FunctionPointer(int(*Setting[e_Mod2Type])); Setup_Mod2(int(*Setting[e_Mod2Type])); }

    //R4.00 VOICE / LP settings.
    if (SettingRqd[e_Mod1LP])
    {
        Mako_UpdateLastVar(e_Mod1LP);
        Setup_Mod1(int(*Setting[e_Mod1Type]));
        if (int(*Setting[e_Mod1Type]) == opt12) Mod1_LPI = int(*Setting[e_Mod1LP] * 10.0f + .005f);
    }
    if (SettingRqd[e_Mod2LP])
    {
        Mako_UpdateLastVar(e_Mod2LP);
        Setup_Mod2(int(*Setting[e_Mod2Type]));
        if (int(*Setting[e_Mod2Type]) == opt12) Mod2_LPI = int(*Setting[e_Mod2LP] * 10.0f + .005f);
    }

    if (SettingRqd[e_Mod1Loc]) Mako_UpdateLastVar(e_Mod1Loc);
    if (SettingRqd[e_Mod2Loc]) Mako_UpdateLastVar(e_Mod2Loc);

    //R4.00 BALANCE Settings.
    if (SettingRqd[e_Mod1Bal]) { Mako_UpdateLastVar(e_Mod1Bal); Setup_Mod1(int(*Setting[e_Mod1Type])); }
    if (SettingRqd[e_Mod2Bal]) { Mako_UpdateLastVar(e_Mod2Bal); Setup_Mod2(int(*Setting[e_Mod2Type])); }
   

    //**********************************************************
    //R5.00 DELAY Settings.
    //**********************************************************
    if (SettingRqd[e_DelRepeat]) Mako_UpdateLastVar(e_DelRepeat);
    if (SettingRqd[e_DelTime] || SettingRqd[e_DelOffset])
    {
        Mako_UpdateLastVar(e_DelTime);
        Mako_UpdateLastVar(e_DelOffset);
        Delay_B_Ring1[0] = int(2.0f * *Setting[e_DelTime] * (.5f + ((1.0f - *Setting[e_DelOffset]) * .5f)) * makoSampleRate);
        Delay_B_Ring1_Max[0] = int(2.0f * *Setting[e_DelTime] * (.5f + ((1.0f - *Setting[e_DelOffset]) * .5f)) * makoSampleRate) + 1;
        Delay_B_Ring1[1] = int(2.0f * *Setting[e_DelTime] * makoSampleRate);
        Delay_B_Ring1_Max[1] = int(2.0f * *Setting[e_DelTime] * makoSampleRate) + 1;
    }
    if (SettingRqd[e_DelMix])
    {
        Mako_UpdateLastVar(e_DelMix);
        if (*Setting[e_DelMix] < .5f)
        {
            Delay_Dry = 1.0f;
            Delay_Wet = *Setting[e_DelMix] * 2;
        }
        else
        {
            Delay_Dry = 1.0f - ((*Setting[e_DelMix] - .5f) * 2.0f);
            Delay_Wet = 1.0f;
        }
    }
    if (SettingRqd[e_DelTone]) Mako_UpdateLastVar(e_DelTone);
    if (SettingRqd[e_DelBal])
    {
        Mako_UpdateLastVar(e_DelBal);
        if (*Setting[e_DelBal] < .5f) { Delay_BalLR[0] = 1.0f; Delay_BalLR[1] = *Setting[e_DelBal] * 2; }
        else { Delay_BalLR[0] = 1.0f - ((*Setting[e_DelBal] - .5f) * 2.0f); Delay_BalLR[1] = 1.0f; }
    }

    //**********************************************************
    //R2.00 REVERB Settings
    //**********************************************************
    if (SettingRqd[e_RevTime]) Mako_UpdateLastVar(e_RevTime);    
    if (SettingRqd[e_RevChor]) Mako_UpdateLastVar(e_RevChor);
    if (SettingRqd[e_RevSize]) { Mako_UpdateLastVar(e_RevSize); Mako_FX_Reverb_CalcSize(); }
    if (SettingRqd[e_RevMode]) { Mako_UpdateLastVar(e_RevMode); Mako_FX_Reverb_CalcSize(); }
    
    //R2.22 Calc our PreDelay. Max 200mS or 38400 samples. 
    if (SettingRqd[e_RevPreD])
    {   
        Mako_UpdateLastVar(e_RevPreD);
        PreDEnd = *Setting[e_RevPreD] * .001f * makoSampleRate;
        if (PreDMax < PreDEnd) PreDEnd = PreDMax;
    }
    if (SettingRqd[e_RevMix])
    {
        Mako_UpdateLastVar(e_RevMix);
        if (*Setting[e_RevMix] < .5f)
        {
            Reverb_Dry = 1.0f;
            Reverb_Wet = *Setting[e_RevMix] * 2;
        }
        else
        {
            Reverb_Dry = 1.0f - ((*Setting[e_RevMix] - .5f) * 2.0f);
            Reverb_Wet = 1.0f;
        }
    }
    if (SettingRqd[e_RevBal])
    {
        Mako_UpdateLastVar(e_RevBal);
        if (*Setting[e_RevBal] < .5f)
        {
            Reverb_BalLR[0] = 1.0f;
            Reverb_BalLR[1] = *Setting[e_RevBal] * 2;
        }
        else
        {
            Reverb_BalLR[0] = 1.0f - ((*Setting[e_RevBal] - .5f) * 2.0f);
            Reverb_BalLR[1] = 1.0f;
        }
    }
    if (SettingRqd[e_RevLP])
    {
        Mako_UpdateLastVar(e_RevLP);
        Filter_LP_Coeffs(*Setting[e_RevLP], &fil_Rev_LP);   //R2.00 NEEDS to use real freqs. 500-20k
    }
    if (SettingRqd[e_RevHP])
    {
        Mako_UpdateLastVar(e_RevHP);
        Filter_HP_Coeffs(*Setting[e_RevHP], &fil_Rev_HP);    //R2.00 50-10k
    }

    //R5.00 Get the current IR Quality (1024,2048).
    if (SettingRqd[e_IRQual]) { Mako_UpdateLastVar(e_IRQual); Mako_SetIRQual(); }

    //**********************************************************
    //R5.00 LEFT Impulse response Settings
    //**********************************************************
    if (SettingRqd[e_IRL]) {
        Mako_UpdateLastVar(e_IRL); 
        Mako_IR_Load_Left();
        Mako_IR_Create_Left();
        Mako_IR_Create_Right();
        Mako_SetIRQual();
    }
    if (SettingRqd[e_IRLVoice]) { Mako_UpdateLastVar(e_IRLVoice); Mako_IR_Create_Left(); }
    if (SettingRqd[e_IRLSize]) { Mako_UpdateLastVar(e_IRLSize); Mako_IR_Create_Left(); }
    if (SettingRqd[e_IRLVol]) { Mako_UpdateLastVar(e_IRLVol); Mako_IR_Create_Left(); }
    
    //**********************************************************
    //R5.00 RIGHT Impulse response Settings
    //**********************************************************
    if (SettingRqd[e_IRR]) {
        Mako_UpdateLastVar(e_IRR);
        Mako_IR_Load_Right();
        Mako_IR_Create_Right();
        Mako_IR_Create_Left();
        Mako_SetIRQual();
    }
    if (SettingRqd[e_IRRVoice]) { Mako_UpdateLastVar(e_IRRVoice); Mako_IR_Create_Right(); }
    if (SettingRqd[e_IRRSize]) { Mako_UpdateLastVar(e_IRRSize); Mako_IR_Create_Right(); }
    if (SettingRqd[e_IRRVol]) { Mako_UpdateLastVar(e_IRRVol); Mako_IR_Create_Right(); }
    
    //R5.00 Added MIX 2 path volumes Left and Right. 
    if (SettingRqd[e_Mix2P1Enabled]) Mako_UpdateLastVar(e_Mix2P1Enabled); 
    if (SettingRqd[e_Mix2P2Enabled]) Mako_UpdateLastVar(e_Mix2P2Enabled);
    if (SettingRqd[e_Mix2P1L]) { Mako_UpdateLastVar(e_Mix2P1L); Mix2_P1Vol[0] = *Setting[e_Mix2P1L]; }
    if (SettingRqd[e_Mix2P1R]) { Mako_UpdateLastVar(e_Mix2P1R); Mix2_P1Vol[1] = *Setting[e_Mix2P1R]; }
    if (SettingRqd[e_Mix2P2L]) { Mako_UpdateLastVar(e_Mix2P2L); Mix2_P2Vol[0] = *Setting[e_Mix2P2L]; }
    if (SettingRqd[e_Mix2P2R]) { Mako_UpdateLastVar(e_Mix2P2R); Mix2_P2Vol[1] = *Setting[e_Mix2P2R]; }
    

    if (makoSettingsClearbuffers == 1)
    {
        //R1.00 Clear delay/Reverb buffers so we dont get loud bangs when updating. 
        //R1.00 Still happens anyway.
        for (int t = 0; t <= 192000; t++)
        {
            Delay_B[0][t] = 0.0f;
            Delay_B[1][t] = 0.0f;
        }
        for (int t = 0; t <= 192000; t++)
        {
            Reverb_B[0][t] = 0.0f;
            Reverb_B[1][t] = 0.0f;
        }

        makoSettingsClearbuffers = 0;
    }

    // ********************************************************************
    // PEDAL SECTION
    // ********************************************************************
    //R2.00 Check for PEDAL settings updates.
    //R4.00 Calc pedal position 1-8.
    //int Pid = 1 + ((Setting_Index - Knob_PedalStart) / 20);

    //R4.00 Calc starting index into Setting/Knob array.
    //int id = Knob_PedalStart + ((Pid - 1) * 20);

    //R5.00 Loop thru each pedal set it up if needed.
    for (int t = 1; t < 9; t++)
    {
        //R5.00 Update this pedal?
        if (SettingPed[t])
        {   
            //R5.00 Get the parameter index for this pedal.
            int id = e_P1Mode + ((t - 1) * 20);

            //R5.00 PEDAL UPDATE
            switch (int(*Setting[id]))
            {
                case  LUM1_1: Mako_PEDAL_01_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_01; break;  //R4.00 Mako OD. 
                case  LUM1_2: Mako_PEDAL_02_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_02; break;  //R4.00 Distorty. 
                case  LUM1_3: Mako_PEDAL_03_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_03; break;  //R4.00 Space Fuzz. 
                case  LUM1_4: Mako_PEDAL_04_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_04; break;  //R4.00 Chimera
                case  LUM1_5: Mako_PEDAL_05_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_05; break;  //R4.00 Compressor
                case  LUM1_6: Mako_PEDAL_06_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_06; break;  //R5.00 The Zone
                case  LUM1_7: Mako_PEDAL_07_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_07; break;  //R4.00 SynthDrive
                case  LUM1_8: Mako_PEDAL_08_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_08; break;  //R5.00 Basic Fuzz
                case  LUM1_9: Mako_PEDAL_09_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_09; break;  //R4.00 Dist EQ
                case LUM1_10: Mako_PEDAL_10_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_10; break;  //R5.00 Overdrive EQ 1
                case LUM1_11: Mako_PEDAL_11_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_11; break;  //R4.00 De-Esser
                case LUM1_12: Mako_PEDAL_12_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_12; break;  //R4.00 Howler
                case LUM1_13: Mako_PEDAL_13_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_13; break;  //R4.00 Distorty2. 
                case LUM1_14: Mako_PEDAL_14_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_14; break;  //R4.00 Dist EQ 3. 
                case LUM1_15: Mako_PEDAL_15_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_15; break;  //R5.00 Amp Enhancer. 
                case LUM1_16: Mako_PEDAL_16_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_16; break;  //R4.00 Simple OD. 
                case LUM1_17: Mako_PEDAL_17_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_17; break;  //R5.00 70s Crunch. 
                case LUM1_18: Mako_PEDAL_18_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_18; break;  //R5.00 Bass Bronzer. 
                case LUM1_19: Mako_PEDAL_19_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_19; break;  //R4.00 Thrasher / 90s Metal. 
                case LUM1_20: Mako_PEDAL_20_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_20; break;  //R4.00 Chimera+.
                case LUM1_21: Mako_PEDAL_21_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_21; break;  //R4.00 Fangorn.
                case LUM1_22: Mako_PEDAL_22_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_22; break;  //R4.00 Speaker Sim.
                case LUM1_23: Mako_PEDAL_23_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_23; break;  //R4.00 Amp Sim.
                case LUM1_24: Mako_PEDAL_24_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_24; break;  //R4.00 6 Band EQ.
                case LUM1_25: Mako_PEDAL_25_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_25; break;  //R4.00 5 Band EQ.
                case LUM1_26: Mako_PEDAL_26_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_26; break;  //R4.00 Stereo EQ.
                case LUM1_27: Mako_PEDAL_27_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_27; break;  //R4.00 Para EQ.
                case LUM1_28: Mako_PEDAL_28_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_28; break;  //R4.00 Treble Boost.
                case LUM1_29: Mako_PEDAL_29_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_29; break;  //R4.00 Noise gate.
                case LUM1_30: Mako_PEDAL_30_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_30; break;  //R5.00 Bronzer.
                case LUM1_31: Mako_PEDAL_31_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_31; break;  //R5.00 Swell Attack.
                case LUM1_32: Mako_PEDAL_32_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_32; break;  //R5.00 Overdrive EQ 1
                case LUM1_33: Mako_PEDAL_33_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_33; break;  //R5.00 Lame Duck
                case LUM1_34: Mako_PEDAL_34_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_34; break;  //R5.00 Shelf EQ
                case LUM1_35: Mako_PEDAL_35_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_35; break;  //R5.00 Tilted Amp
                case LUM1_36: Mako_PEDAL_36_Coeffs(t, id); this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_36; break;  //R5.00 Stereo Enhancer
                default: this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_00; break;
            }
            
            //R5.00 Flag we made updated this pedal so we have a LAST state stored.
            Mako_UpdateLastVar(id);

            //R4.00 If anymore settings for this Pedal need updated, RESET the PED needs update flag.
            //R5.00 Changed to setting ALL pedal requirements to false. There are no more changes so flags were always true.
            SettingPed[t] = false;
            for (int tt = 0; tt < 20; tt++)
            {                
                if (SettingRqd[id + tt]) Mako_UpdateLastVar(id + tt);
            }            
        }
    }

    //R5.00 Set DO TEST vars.
    //R5.00 These vars are used to speed up the Audio processing decision making.
    ((0.0f < *Setting[e_InEnabled]) && ((0.001f < *Setting[e_InGate]) || (0.001f < *Setting[e_InGateF]))) ? DoInEffects = true: DoInEffects = false;
    (0.001f < *Setting[e_Mix2P1Enabled]) ? DoMix1 = true : DoMix1 = false;
    (0.001f < *Setting[e_Mix2P2Enabled]) ? DoMix2 = true : DoMix2 = false;

    (0.001f < *Setting[e_P1Enabled]) ? DoPed1Enabled = true : DoPed1Enabled = false;
    (0.001f < *Setting[e_P2Enabled]) ? DoPed2Enabled = true : DoPed2Enabled = false;
    (0.001f < *Setting[e_P3Enabled]) ? DoPed3Enabled = true : DoPed3Enabled = false;
    (0.001f < *Setting[e_P4Enabled]) ? DoPed4Enabled = true : DoPed4Enabled = false;
    (0.001f < *Setting[e_P5Enabled]) ? DoPed5Enabled = true : DoPed5Enabled = false;
    (0.001f < *Setting[e_P6Enabled]) ? DoPed6Enabled = true : DoPed6Enabled = false;
    (0.001f < *Setting[e_P7Enabled]) ? DoPed7Enabled = true : DoPed7Enabled = false;
    (0.001f < *Setting[e_P8Enabled]) ? DoPed8Enabled = true : DoPed8Enabled = false;
    
    //R5.00 DoMod1 Checks.
    DoMod1 = true;
    DoMod1Loc = int(*Setting[e_Mod1Loc]);
    int SetType = int(*Setting[e_Mod1Type]);
    if ((SetType == 0) || (*Setting[e_Mod1Enabled] < .001f)) DoMod1 = false;
    if (*Setting[e_Mod1Mix] < .001f) DoMod1 = false;
    ((DoMod1Loc == 4) && DoMod1) ? DoMod1Delay = true : DoMod1Delay = false;


    //R5.00 DoMod2 Checks.
    DoMod2 = true;
    DoMod2Loc = int(*Setting[e_Mod2Loc]);
    SetType = int(*Setting[e_Mod2Type]);
    if ((SetType == 0) || (*Setting[e_Mod2Enabled] < .001f)) DoMod2 = false;
    if (*Setting[e_Mod2Mix] < .001f) DoMod2 = false;
    ((DoMod2Loc == 4) && DoMod2) ? DoMod2Reverb = true : DoMod2Reverb = false;

    //R5.00 Setup which AMP SIM code we use for PATH 1.
    //R5.00 Added Function Pointer and 4xOS.
    DoAmp = int(*Setting[e_AmpEnabled]);
    if (DoAmp)
    {
        if (InputEQ_4xOS)
            this->fptr_Amp_Audio = &MakoDist01AudioProcessor::Mako_Amp_InputIR_4x;
        else
            this->fptr_Amp_Audio = &MakoDist01AudioProcessor::Mako_Amp_InputIR;
    }
    else
        this->fptr_Amp_Audio = &MakoDist01AudioProcessor::Mako_Amp_Off;
    

    (0.0f < *Setting[e_AmpSlope]) ? DoAmpSlope = true : DoAmpSlope = false;
    (*Setting[e_AmpSag] < .01f) ? DoAmpSag = false : DoAmpSag = true;
    (*Setting[e_AmpBoom] < .999f) ? DoAmpBoom = true : DoAmpBoom = false;
    (*Setting[e_AmpCrisp] < .999f) ? DoAmpCrisp = true : DoAmpCrisp = false;
    (0.001f < *Setting[e_AmpThump]) ? DoAmpThump = true : DoAmpThump = false;
    (0.001f < *Setting[e_AmpAir]) ? DoAmpAir = true : DoAmpAir = false;
    (0.001f < *Setting[e_AmpPower]) ? DoAmpPower = true : DoAmpPower = false;
    (*Setting[e_AmpLP] < 11999.0f) ? DoAmpLP = true : DoAmpLP = false;
    (0.001f < *Setting[e_IREnabled]) ? DoIR = true : DoIR = false;
    (0.001f < *Setting[e_IRL]) ? DoIRLR[0] = true : DoIRLR[0] = false;
    (0.001f < *Setting[e_IRR]) ? DoIRLR[1] = true : DoIRLR[1] = false;

    (0.001f < *Setting[e_DelDuck]) ? DoDelDuck = true : DoDelDuck = false;
    (0.001f < *Setting[e_DelMix]) ? DoDelMix = true : DoDelMix = false;
    (0.001f < *Setting[e_DelEnabled]) ? DoDelMix = true : DoDelMix = false;
    (0.001f < *Setting[e_RevMix]) ? DoRevMix = true : DoRevMix = false;
    (0.001f < *Setting[e_RevDuck]) ? DoRevDuck = true : DoRevDuck = false;
    (0.001f < *Setting[e_RevEnabled]) ? DoRevMix = true : DoRevMix = false;
    ((Amp_EQ1.Enabled) && (*Setting[e_AmpEQ1] != .5f)) ? DoAmpEQ1 = true: DoAmpEQ1 = false;
    ((Amp_EQ2.Enabled) && (*Setting[e_AmpEQ2] != .5f)) ? DoAmpEQ2 = true : DoAmpEQ2 = false;
    ((Amp_EQ3.Enabled) && (*Setting[e_AmpEQ3] != .5f)) ? DoAmpEQ3 = true : DoAmpEQ3 = false;
    ((Amp_EQ4.Enabled) && (*Setting[e_AmpEQ4] != .5f)) ? DoAmpEQ4 = true : DoAmpEQ4 = false;
    ((Amp_EQ5.Enabled) && (*Setting[e_AmpEQ5] != .5f)) ? DoAmpEQ5 = true : DoAmpEQ5 = false;
    ((Amp_EQ6.Enabled) && (*Setting[e_AmpEQ6] != .5f)) ? DoAmpEQ6 = true : DoAmpEQ6 = false;
    (*Setting[e_OutLP] < 20000.0f) ? DoOutLP = true : DoOutLP = false;

    //R1.00 RESET our settings changed flag. 
    if (makoSettingsChanged == StartCount) makoSettingsChanged -= 1; //R4.00 A change is not being found so decrement so we dont get stuck in a loop.
    if (makoSettingsChanged < 0) makoSettingsChanged = 0;
}

void MakoDist01AudioProcessor::Mako_UpdateLastVar(int idx)
{
    //R4.00 Update the LAST setting and decrement our setting counter.
    Setting_Last[idx] = *Setting[idx]; 

    //R4.00 Reset flag and update counter.
    if (SettingRqd[idx])
    {
        SettingRqd[idx] = false;
        makoSettingsChanged -= 1;
    }
}


//==============================================================================
bool MakoDist01AudioProcessor::hasEditor() const
{
    return true; // (change this to false if you choose to not supply an editor)
}

juce::AudioProcessorEditor* MakoDist01AudioProcessor::createEditor()
{
    return new MakoDist01AudioProcessorEditor (*this);
}

//==============================================================================
void MakoDist01AudioProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    // You should use this method to store your parameters in the memory block.
    // You could do that either as raw data, or use the XML or ValueTree classes
    // as intermediaries to make it easy to save and load complex data.
    
    //R1.00 Save our parameters to file/DAW.
    auto state = parameters.copyState();
    std::unique_ptr<juce::XmlElement> xml(state.createXml());
    copyXmlToBinary(*xml, destData);    
}

int MakoDist01AudioProcessor::makoGetParmValue_int(juce::String Pstring)
{
    auto parm = parameters.getRawParameterValue(Pstring);
    if (parm != NULL)
        return int(parm->load());
    else
        return 0;
}

float MakoDist01AudioProcessor::makoGetParmValue_float(juce::String Pstring)
{
    auto parm = parameters.getRawParameterValue(Pstring);
    if (parm != NULL)
        return float(parm->load());
    else
        return 0.0f;
}


void MakoDist01AudioProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    // You should use this method to restore your parameters from this memory block,
    // whose contents will have been created by the getStateInformation() call.

    //R1.00 Read our parameters from file/DAW.
    std::unique_ptr<juce::XmlElement> xmlState(getXmlFromBinary(data, sizeInBytes));

    if (xmlState.get() != nullptr)
        if (xmlState->hasTagName(parameters.state.getType()))
            parameters.replaceState(juce::ValueTree::fromXml(*xmlState));
    
    

    //R5.00 Flag that all of the current settings need looked at (except synth files).
    for (int t = 0; t < e_Final; t++) SettingRqd[t] = true;

    //R5.00 These are Wave file paths and do not get updated (Synth files).
    SettingRqd[e_Syn_MoMo1_Path] = false;
    SettingRqd[e_Syn_MoMo2_Path] = false;
    SettingRqd[e_Syn_Sammy1_Path] = false;
    SettingRqd[e_Syn_Sammy2_Path] = false;
    SettingRqd[e_Syn_Harpy1_Path] = false;
    SettingRqd[e_Syn_Harpy2_Path] = false;

    Mako_SettingsUpdate(true);

    return;
}


void MakoDist01AudioProcessor::Mako_Program_Init()
{
    //*******************************************************************
    // MAKO VARIABLES
    //*******************************************************************
    //R2.00 Only call this once. It gets called everytime you "render" a track in a DAW. 
    if ((PrePlay) && (makoSampleRate == MakoDist01AudioProcessor::getSampleRate())) return;
    PrePlay = true;

    Mako_FX_Reverb_CalcSize();

    //R1.00 Get the SAMPLE RATE.
    //char SR[100]; 
    //sprintf(SR, "RATE: %f \n", MakoDist01AudioProcessor::getSampleRate());
    //MessageBox(0, SR, "Error", MB_ICONSTOP);
    makoSampleRate = MakoDist01AudioProcessor::getSampleRate();
    if (makoSampleRate < 21000) makoSampleRate = 48000;
    if (192000 < makoSampleRate) makoSampleRate = 48000;
    makoSampleRateInv = 1.0f / makoSampleRate;

    //R1.00 Calculate some rough decay subtraction values for peak tracking (compress,autowah,etc). 
    Release_100mS = (1.0f / .100f) * makoSampleRateInv;
    Release_200mS = (1.0f / .200f) * makoSampleRateInv;
    Release_300mS = (1.0f / .300f) * makoSampleRateInv;
    Release_400mS = (1.0f / .400f) * makoSampleRateInv;
    Release_500mS = (1.0f / .500f) * makoSampleRateInv;

    //R1.00 REVERB MODULATE Vars.
    RevMod_B_Rate_Up = (1.0f / makoSampleRate) * 250.0f; //R5.00 RATE How fast we traverse thru the modulation indexes.
    RevMod_B_Rate_Down = -RevMod_B_Rate_Up;
    RevMod_B_Rate[0] = RevMod_B_Rate_Up;                 //R4.30 Starting rate.
    RevMod_B_Rate[1] = RevMod_B_Rate_Up;                 //R4.30 Starting rate.    

    RevMod_B_Ring1[0] = 0;         //R1.00 index into buffer.
    RevMod_B_Ring1_Max[0] = 8000;  //R1.00 Size of buffer.
    RevMod_B_Offset[0] = 1190;     //R1.00 Where our mod index starts
    RevMod_B_Offset_Min[0] = 880;  //R1.00 580 - Min distance our index can get from the buffer index.
    RevMod_B_Offset_Max[0] = 1460; //R1.00 1860 - Max distance our index can get from the buffer index.
    RevMod_B_Ring1[1] = 0;
    RevMod_B_Ring1_Max[1] = 8000;
    RevMod_B_Offset[1] = 900;       //R1.00 We will modulate from 1mS (48) onward. 
    RevMod_B_Offset_Min[1] = 880;
    RevMod_B_Offset_Max[1] = 1460;

    //R1.00 DELAY Vars.
    Delay_B_Ring1[0] = 15000;
    Delay_B_Ring1_Max[0] = 15001;
    Delay_B_Ring1[1] = 30000;
    Delay_B_Ring1_Max[1] = 30001;

    //R1.00 MODULATE Vars.
    Mod1_B_Rate_Up = makoSampleRateInv;     //R1.00 RATE How fast we traverse thru the modulation indexes.
    Mod1_B_Rate_Down = -makoSampleRateInv;
    Mod1_B_Rate1[0] = Mod1_B_Rate_Up;           //R1.00 Starting rate.
    Mod1_B_Rate1[1] = Mod1_B_Rate_Up;           //R1.00 Starting rate.
    Mod1_B_Rate2[0] = Mod1_B_Rate_Up;           //R1.00 Starting rate.
    Mod1_B_Rate2[1] = Mod1_B_Rate_Up;           //R1.00 Starting rate.
    Mod1_B_Ring1[0] = 0;         //R1.00 index into buffer.
    Mod1_B_Ring1_Max[0] = 8000;  //R1.00 Size of buffer.
    Mod1_B_Offset1[0] = 1600;     //R1.00 1220 - Where our mod index starts
    Mod1_B_Offset_Min[0] = 280;  //R1.00 580 - Min distance our index can get from the buffer index.
    Mod1_B_Offset_Max[0] = 1860; //R1.00 1860 - Max distance our index can get from the buffer index.

    Mod1_B_Ring1[1] = 0;
    Mod1_B_Ring1_Max[1] = 8000;
    Mod1_B_Offset1[1] = 800;       //R1.00 581 - We will modulate from 1mS (48) onward. 
    Mod1_B_Offset_Min[1] = 280;   //R1.00 580
    Mod1_B_Offset_Max[1] = 1860;  //R1.00 1860 

    //R1.00 MODULATE 2 Vars.
    Mod2_B_Rate_Up = makoSampleRateInv;    //R1.00 RATE How fast we traverse thru the modulation indexes.
    Mod2_B_Rate_Down = -makoSampleRateInv;
    Mod2_B_Rate[0] = Mod2_B_Rate_Up;      //R1.00 Starting rate.
    Mod2_B_Rate[1] = Mod2_B_Rate_Up;      //R1.00 Starting rate.
    Mod2_B_Ring1[0] = 0;                       //R1.00 index into buffer.
    Mod2_B_Ring1_Max[0] = 8000;                //R1.00 Size of buffer.
    Mod2_B_Offset1[0] = 800;                    //R1.00 Where our mod index starts
    Mod2_B_Offset2[0] = 800;
    Mod2_B_Offset_Min[0] = 280;                //R1.00 580 - Min distance our index can get from the buffer index.
    Mod2_B_Offset_Max[0] = 1860;               //R1.00 1860 - Max distance our index can get from the buffer index.

    Mod2_B_Ring1[1] = 0;
    Mod2_B_Ring1_Max[1] = 8000;
    Mod2_B_Offset1[1] = 1600;
    Mod2_B_Offset2[1] = 1600;    //R1.00 We will modulate from 1mS (48) onward. 
    Mod2_B_Offset_Min[1] = 280;
    Mod2_B_Offset_Max[1] = 1860;

    //R1.00 Init IR Cabs.
    Mako_IR_Create_Left();
    Mako_IR_Create_Right();

    //R5.00 Calculate the default filter coefficients.
    Filter_LP_Coeffs(*Setting[e_OutLP], &fil_Out_LP);
    Filter_HP_Coeffs(*Setting[e_OutHP], &fil_Out_HP);
    Filter_LP_Coeffs(1500, &fil_Rev_LP);   //R2.00 NEEDS to use real freqs. 500-20k
    Filter_HP_Coeffs(50, &fil_Rev_HP);    //R2.00 50-10k

    //R2.00 Init PHASERS
    F10_Phaser_Init();
    F10_Phaser2_Init();

    //R2.18 Mod SYNTH Low Pass filters.
    Filter_LP_Coeffs(220.0f, &Mod1_Filt01);
    Filter_LP_Coeffs(440.0f, &Mod1_Filt02);
    Filter_LP_Coeffs(220.0f, &Mod2_Filt01);
    Filter_LP_Coeffs(440.0f, &Mod2_Filt02);

    //R2.00 Pre Calc our AMPLIFIER EQs.
    Filter_LP_Coeffs(*Setting[e_AmpLP], &fil_Amp_LP);
    Filter_FO_LP_Coeffs(150.0f, &fil_AmpThump);    
    Filter_HP_Coeffs(1500.0f, &fil_AmpAir);
    
    //R2.10 TUNER FILTERS
    //E-82.407f, A-110.0f, D-146.832f, G-195.998f, B-246.942f, E-329.628f
    for (int t = 0; t < 6; t++)
    {
        Filter_BP_Coeffs(100, Tune_Freq[t], 5.0f, &tp_Tune[t]);
    }

    Amp_EQ1.Enabled = true;
    Amp_EQ2.Enabled = true;
    Amp_EQ3.Enabled = true;
    Amp_EQ4.Enabled = true;
    Amp_EQ5.Enabled = true;
    Amp_EQ1.Gain = .50f;
    Amp_EQ2.Gain = .50f;
    Amp_EQ3.Gain = .50f;
    Amp_EQ4.Gain = .50f;
    Amp_EQ5.Gain = .50f;
    Amp_EQ1.Freq = 150.0f;
    Amp_EQ2.Freq = 500.0f;
    Amp_EQ3.Freq = 1200.0f;
    Amp_EQ4.Freq = 2500.0f;
    Amp_EQ5.Freq = 5500.0f;
    Amp_EQ6.Freq = 5500.0f;
    //Amp_EQ7.Freq = 7500.0f;
    //Amp_EQ8.Freq = 15000.0f;
    Amp_EQ1.Q = 1.0f;
    Amp_EQ2.Q = 1.0f;
    Amp_EQ3.Q = 1.0f;
    Amp_EQ4.Q = 1.0f;
    Amp_EQ5.Q = 1.0f;
    Amp_EQ6.Q = 1.0f;
    Amp_EQ7.Q = 1.0f;
    Amp_EQ8.Q = 1.0f;
    Amp_EQ1.RangedB = 24.0f;
    Amp_EQ2.RangedB = 24.0f;
    Amp_EQ3.RangedB = 24.0f;
    Amp_EQ4.RangedB = 24.0f;
    Amp_EQ5.RangedB = 24.0f;
    Amp_EQ6.RangedB = 24.0f;
    //Amp_EQ7.RangedB = 24.0f;
    //Amp_EQ8.RangedB = 24.0f;

    if (Amp_EQ1.Enabled) Filter_BP_Coeffs((Amp_EQ1.Gain - .5f) * Amp_EQ1.RangedB, Amp_EQ1.Freq, Amp_EQ1.Q, &fil_Amp_EQ1);
    if (Amp_EQ2.Enabled) Filter_BP_Coeffs((Amp_EQ2.Gain - .5f) * Amp_EQ2.RangedB, Amp_EQ2.Freq, Amp_EQ2.Q, &fil_Amp_EQ2);
    if (Amp_EQ3.Enabled) Filter_BP_Coeffs((Amp_EQ3.Gain - .5f) * Amp_EQ3.RangedB, Amp_EQ3.Freq, Amp_EQ3.Q, &fil_Amp_EQ3);
    if (Amp_EQ4.Enabled) Filter_BP_Coeffs((Amp_EQ4.Gain - .5f) * Amp_EQ4.RangedB, Amp_EQ4.Freq, Amp_EQ4.Q, &fil_Amp_EQ4);
    if (Amp_EQ5.Enabled) Filter_BP_Coeffs((Amp_EQ5.Gain - .5f) * Amp_EQ5.RangedB, Amp_EQ5.Freq, Amp_EQ5.Q, &fil_Amp_EQ5);
    if (Amp_EQ6.Enabled) Filter_BP_Coeffs((Amp_EQ6.Gain - .5f) * Amp_EQ6.RangedB, Amp_EQ6.Freq, Amp_EQ6.Q, &fil_Amp_EQ6);
    //if (Amp_EQ7.Enabled) Filter_BP_Coeffs((Amp_EQ7.Gain - .5f) * Amp_EQ7.RangedB, Amp_EQ7.Freq, Amp_EQ7.Q, &fil_Amp_EQ7);
    //if (Amp_EQ8.Enabled) Filter_BP_Coeffs((Amp_EQ8.Gain - .5f) * Amp_EQ8.RangedB, Amp_EQ8.Freq, Amp_EQ8.Q, &fil_Amp_EQ8);

}

//R3.00 Moved the initial setup routines to the CONSTRUCTOR because they were not being setup from SetInformation in the DAW.
void MakoDist01AudioProcessor::Mako_Program_Construct()
{   
    Mako_Program_Init();

    //R3.00 Force strings to be "" since we trigger off of this in the LOAD routine.
    for (int t = 0; t < 200; t++) DefAmp_File[t] = "";
    Mako_ExternalData_Load(true);

    //R5.00 Set a default Pedal Audio function. 00 - pass thru.
    for (int t = 0; t < 9; t++) this->fptr_Mako_Pedal_Audio[t] = &MakoDist01AudioProcessor::Mako_PEDAL_Audio_00;
    this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_None;
    this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_None;
    this->fptr_Amp_Audio = &MakoDist01AudioProcessor::Mako_Amp_Off;
    this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;
    
    //R5.00 Calc Over Sampling filters.
    Filter_LP_Coeffs_4xOS(10000.0f, &fil_AmpOverSamp);

    //R5.00 Setup the selected EQ style.
    switch (int(*Setting[e_AmpEQmode]))
    {
    case 0: EQ_Set_0(); break;
    case 1: EQ_Set_1(); break;
    case 2: EQ_Set_2(); break;
    case 3: EQ_Set_3(); break;
    case 4: EQ_Set_4(); break;
    case 5: EQ_Set_5(); break;
    case 6: EQ_Set_6(); break;
    case 7: EQ_Set_7(); break;
    case 8: EQ_Set_8(); break;
    case 9: EQ_Set_9(); break;
    case 10: EQ_Set_10(); break;
    case 11: EQ_Set_11(); break;
    case 12: EQ_Set_12(); break;
    case 13: EQ_Set_13(); break;
    case 14: EQ_Set_14(); break;
    case 15: EQ_Set_15(); break;
    case 16: EQ_Set_16(); break;
    case 17: EQ_Set_17(); break;
    case 18: EQ_Set_18(); break;
    case 19: EQ_Set_19(); break;    
    }
    EQ_Set_Filters();


    Mako_Program_Update(true);

    Mako_SettingsUpdate(false);

    //R5.00 Initial AMP and IR Cab.
    Mako_Amp_Set();
    Mako_IR_Set();

    makoEditorNeedsUpdated = 1;

    //R5.00 Tell IR loaders to pull from the Editor values now.
    //PROG_Initiated = true;
}

void MakoDist01AudioProcessor::Mako_Program_Update(bool ForceUpdate)
{
    //R1.00 Get the SAMPLE RATE. Exit if unchanged since last run.
    if ((makoSampleRate == MakoDist01AudioProcessor::getSampleRate()) && (!ForceUpdate)) return;

    //R1.00 Get Sample Rate.
    makoSampleRate = MakoDist01AudioProcessor::getSampleRate();
    if (makoSampleRate < 21000.0f) makoSampleRate = 48000.0f;
    if (192000.0f < makoSampleRate) makoSampleRate = 48000.0f;
    makoSampleRateInv = 1.0f / makoSampleRate;
    
    //R5.00 PreCalc some averaging ratios.
    //S = (5 * (1 / Ratio)) / SampRate
    RAT2ms = 1.0f / ((.002f * makoSampleRate) * .2f);
    RATI2ms = 1.0f - RAT2ms;                          //.948 @ 48kHz 
    RAT5ms = 1.0f / ((.005f * makoSampleRate) * .2f);
    RATI5ms = 1.0f - RAT5ms;                          //.9792 @ 48kHz 
    RAT20ms = 1.0f / ((.02f * makoSampleRate) * .2f);
    RATI20ms = 1.0f - RAT20ms;                          //.995 @ 48kHz 
    RAT50ms = 1.0f / ((.05f * makoSampleRate) * .2f);
    RATI50ms = 1.0f - RAT50ms;                          //.997 @ 48kHz
    RAT100ms = 1.0f / ((.1f * makoSampleRate) * .2f);
    RATI100ms = 1.0f - RAT100ms;                        //.9989 @ 48kHz
    RAT1000ms = 1.0f / ((1.0f * makoSampleRate) * .2f);
    RATI1000ms = 1.0f - RAT1000ms;                      //.99989 @ 48kHz

    //R5.00 REVERB MODULATE Vars.
    RevMod_B_Rate_Up = makoSampleRateInv * 250.0f; //R5.00 RATE How fast we traverse thru the modulation indexes.
    RevMod_B_Rate_Down = -RevMod_B_Rate_Up;
    RevMod_B_Rate[0] = RevMod_B_Rate_Up;                 //R4.30 Starting rate.
    RevMod_B_Rate[1] = RevMod_B_Rate_Up;                 //R4.30 Starting rate.
    
    //R1.00 MODULATE Vars.
    Mod1_B_Rate_Up = makoSampleRateInv;     //R1.00 RATE How fast we traverse thru the modulation indexes.
    Mod1_B_Rate_Down = -makoSampleRateInv;
    Mod1_B_Rate1[0] = Mod1_B_Rate_Up;           //R1.00 Starting rate.
    Mod1_B_Rate1[1] = Mod1_B_Rate_Up;           //R1.00 Starting rate.
    Mod1_B_Rate2[0] = Mod1_B_Rate_Up;           //R1.00 Starting rate.
    Mod1_B_Rate2[1] = Mod1_B_Rate_Up;           //R1.00 Starting rate.
    
    //R1.00 MODULATE 2 Vars.
    Mod2_B_Rate_Up = makoSampleRateInv;    //R1.00 RATE How fast we traverse thru the modulation indexes.
    Mod2_B_Rate_Down = -makoSampleRateInv;
    Mod2_B_Rate[0] = Mod2_B_Rate_Up;      //R1.00 Starting rate.
    Mod2_B_Rate[1] = Mod2_B_Rate_Up;      //R1.00 Starting rate.
    
    //R5.00 Calculate the default filter coefficients.
    Filter_LP_Coeffs(*Setting[e_OutLP], &fil_Out_LP);
    Filter_HP_Coeffs(*Setting[e_OutHP], &fil_Out_HP);
    Filter_LP_Coeffs(1500, &fil_Rev_LP);      
    Filter_HP_Coeffs(50, &fil_Rev_HP);        
        
    //R2.00 Pre Calc our AMPLIFIER EQs.
    Filter_LP_Coeffs(*Setting[e_AmpLP], &fil_Amp_LP);
    Filter_FO_HP_Coeffs(20.0f + ((1.0f - *Setting[e_AmpBoom]) * 1000.0f), &fil_Amp_Boom);
    Filter_FO_LP_Coeffs(500.0f + *Setting[e_AmpCrisp] * 5000.0f, &fil_Amp_Crisp);
    Filter_FO_LP_Coeffs(150.0f, &fil_AmpThump);    
    Filter_HP_Coeffs(*Setting[e_AmpAirF], &fil_AmpAir);
    
    //R2.10 TUNER FILTERS
    //E-82.407f, A-110.0f, D-146.832f, G-195.998f, B-246.942f, E-329.628f
    for (int t = 0; t < 6; t++)
    {
        Filter_BP_Coeffs(100, Tune_Freq[t], 150.0f, &tp_Tune[t]);
    }

    if (Amp_EQ1.Enabled) Filter_BP_Coeffs((Amp_EQ1.Gain - .5f) * Amp_EQ1.RangedB, Amp_EQ1.Freq, Amp_EQ1.Q, &fil_Amp_EQ1);
    if (Amp_EQ2.Enabled) Filter_BP_Coeffs((Amp_EQ2.Gain - .5f) * Amp_EQ2.RangedB, Amp_EQ2.Freq, Amp_EQ2.Q, &fil_Amp_EQ2);
    if (Amp_EQ3.Enabled) Filter_BP_Coeffs((Amp_EQ3.Gain - .5f) * Amp_EQ3.RangedB, Amp_EQ3.Freq, Amp_EQ3.Q, &fil_Amp_EQ3);
    if (Amp_EQ4.Enabled) Filter_BP_Coeffs((Amp_EQ4.Gain - .5f) * Amp_EQ4.RangedB, Amp_EQ4.Freq, Amp_EQ4.Q, &fil_Amp_EQ4);
    if (Amp_EQ5.Enabled) Filter_BP_Coeffs((Amp_EQ5.Gain - .5f) * Amp_EQ5.RangedB, Amp_EQ5.Freq, Amp_EQ5.Q, &fil_Amp_EQ5);
    if (Amp_EQ6.Enabled) Filter_BP_Coeffs((Amp_EQ6.Gain - .5f) * Amp_EQ6.RangedB, Amp_EQ6.Freq, Amp_EQ6.Q, &fil_Amp_EQ6);
   
}

//R2.23 Load our last used In/Out IR and Synth Sample files.
void MakoDist01AudioProcessor::Mako_ExternalData_Load(bool ForceUpdate)
{
    //R4.00 Have issues in DAW where this file is not loaded when instantiated.
    if (DefAmp_File[0] == "") MakoExternalData_Loaded = false;

    //R4.00 Only load at the start of the application.
    if ((!ForceUpdate) && (MakoExternalData_Loaded)) return;
    MakoExternalData_Loaded = true;

    //R4.00 AMPLIFIER database.
    DefAmp_File[0] = "*No amplifier";
    DefAmp_File[1] = "*Grandma"; DefAmp_GainSetting[1] = 0; DefAmp_PreGain[1] = true;
    DefAmp_File[2] = "*Train"; DefAmp_GainSetting[2] = 0; DefAmp_PreGain[2] = true;
    DefAmp_File[3] = "*Tweedle"; DefAmp_GainSetting[3] = 0; DefAmp_PreGain[3] = true;
    DefAmp_File[4] = "*Divine 13"; DefAmp_GainSetting[4] = 1; DefAmp_PreGain[4] = true;
    DefAmp_File[5] = "*DlxCl"; DefAmp_GainSetting[5] = 1; DefAmp_PreGain[5] = true;
    DefAmp_File[6] = "*Matches"; DefAmp_GainSetting[6] = 1; DefAmp_PreGain[6] = true;
    DefAmp_File[7] = "*Dr Zzzs"; DefAmp_GainSetting[7] = 1; DefAmp_PreGain[7] = true;
    DefAmp_File[8] = "*Dumbo"; DefAmp_GainSetting[8] = 2;
    DefAmp_File[9] = "*AC30c"; DefAmp_GainSetting[9] = 2;
    DefAmp_File[10] = "*SupaLead"; DefAmp_GainSetting[10] = 2;
    DefAmp_File[11] = "*England Fire"; DefAmp_GainSetting[11] = 2;
    DefAmp_File[12] = "*JM War 10"; DefAmp_GainSetting[12] = 2;
    DefAmp_File[13] = "*Bogo Sheba"; DefAmp_GainSetting[13] = 2;
    DefAmp_File[14] = "*Orangutan"; DefAmp_GainSetting[14] = 2;
    DefAmp_File[15] = "*JoSox"; DefAmp_GainSetting[15] = 2;
    DefAmp_File[16] = "*Reverend Red "; DefAmp_GainSetting[16] = 2;
    DefAmp_File[17] = "*Crank It"; DefAmp_GainSetting[17] = 2;
    DefAmp_File[18] = "*515 III"; DefAmp_GainSetting[18] = 2;
    DefAmp_File[19] = "*J8 223"; DefAmp_GainSetting[19] = 2;
    for (int t = 20; t < 200; t++)
    {
        DefAmp_GainSetting[t] = 2;
    }

    DefIR_File[0] = "*None";
    DefIR_File[1] = "*Grandma";
    DefIR_File[2] = "*Train";
    DefIR_File[3] = "*Tweedle";
    DefIR_File[4] = "*Divine 13";
    DefIR_File[5] = "*DlxCl";
    DefIR_File[6] = "*Matches";
    DefIR_File[7] = "*Dr Zzzs";
    DefIR_File[8] = "*DumbO";
    DefIR_File[9] = "*AC30c";
    DefIR_File[10] = "*SupaLead";
    DefIR_File[11] = "*England Fire";
    DefIR_File[12] = "*JM War 10";
    DefIR_File[13] = "*BoGo Sheba";
    DefIR_File[14] = "*Orangutan";
    DefIR_File[15] = "*JoSoX";
    DefIR_File[16] = "*Reverend Red";
    DefIR_File[17] = "*Crank It";
    DefIR_File[18] = "*515 III";
    DefIR_File[19] = "*J8 223";
    for (int t = 20; t < 200; t++) DefIR_File[20] = "";

    //R4.00 Try to read the last know IRs we were using.
    //R4.00 This is a hack. Should be saved in XML value tree data.
    juce::File f = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getFullPathName() + "\\Mako Distortion 2\\ExternalData.txt";

    if (f.existsAsFile())
    {
        int Frev = 0;
        bool FileValid = false;
        juce::FileInputStream Input(f);
        {
            Input.setPosition(0);

            //R4.00 Get the file revision.
            auto b = Input.readNextLine();        
            if (b == "MD2_SAVE_400") Frev = 400;

            //R4.00 If we have a valid file, read the data.
            if (Frev < 400)
                FileValid = false;
            else
            {                
                b = Input.readNextLine();    //R4.00 Do not edit this file notice.

                //R4.00 Read in the Samples used for Synths.
                b = Input.readNextLine(); Mod1_Type = FILE_ClipInt(b.getIntValue(), 0, 100);
                b = Input.readNextLine(); Mod2_Type = FILE_ClipInt(b.getIntValue(), 0, 100);
                Syn_MoMo1_Path = Input.readNextLine(); Syn_MoMo1_Path = "";
                Syn_MoMo2_Path = Input.readNextLine(); Syn_MoMo2_Path = "";
                Syn_Sammy1_Path = Input.readNextLine(); Syn_Sammy1_Path = "";
                Syn_Sammy2_Path = Input.readNextLine(); Syn_Sammy2_Path = "";
                Syn_Harpy1_Path = Input.readNextLine(); Syn_Harpy1_Path = "";
                Syn_Harpy2_Path = Input.readNextLine(); Syn_Harpy2_Path = "";

                Syn_MoMo1_File = "Sample not loaded";
                Syn_MoMo2_File = "Sample not loaded";
                Syn_Sammy1_File = "Sample not loaded";
                Syn_Sammy2_File = "Sample not loaded";
                Syn_Harpy1_File = "Sample not loaded";
                Syn_Harpy2_File = "Sample not loaded";                

                //R2.23 Try to load the samples if possible.
                //FILE_MoMo1_Load_Wave(makoProcessor.Syn_MoMo1_Path);
                //FILE_MoMo2_Load_Wave(makoProcessor.Syn_MoMo2_Path);
                //FILE_Sammy1_Load_Wave(makoProcessor.Syn_Sammy1_Path);
                //FILE_Sammy2_Load_Wave(makoProcessor.Syn_Sammy2_Path);
                //FILE_Harpy1_Load_Wave(makoProcessor.Syn_Harpy1_Path);
                //FILE_Harpy2_Load_Wave(makoProcessor.Syn_Harpy2_Path);


                //R4.00 Read in the AMPLIFIER DATABASE.
                if (399 < Frev)
                {                    
                    b = Input.readNextLine();      //R4.00 AMP header.
                    for (int t = 0; t < 200; t++)
                    {
                        b = Input.readNextLine();
                        if (19 < t)
                        {
                            DefAmp_Path[t] = b;
                            DefAmp_File[t] = DefAmp_Path[t].fromLastOccurrenceOf("\\", false, true);
                        }
                        
                        b = Input.readNextLine();
                        if (19 < t) DefAmp_GainSetting[t] = FILE_ClipInt(b.getFloatValue(), 0, 2);
                        
                        b = Input.readNextLine();
                        if (19 < t)
                        {
                            DefAmp_PreGain[t] = false;
                            if (FILE_ClipInt(b.getFloatValue(), 0, 1))DefAmp_PreGain[t] = true;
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
                            DefIR_Path[t] = b;
                            DefIR_File[t] = DefIR_Path[t].fromLastOccurrenceOf("\\", false, true);
                        }
                    }
                    b = Input.readNextLine();

                }

                //R4.00 We have successfully loaded the file.
                FileValid = true;
            }
        }

        //R2.23 We should have valid data from our file.
        //if (FileValid) Mako_AMP_Setup();
       
    }

    return;
}

//R2.23 Save our last used In/Out IR and Synth Sample files.
void MakoDist01AudioProcessor::Mako_ExternalData_Save()
{
    //R1.00 This code is a hack. Probably NOT a good idea. But fun to try.
    //R1.00 Need to write this data into the XML value tree data instead.

    //R2.23 We need to create a data directory to save our large STRING data. Strings are NOT suitable for host parameters (bool,float).
    juce::File fDir = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getFullPathName() + "\\Mako Distortion 2";
    juce::Result tRes(fDir.createDirectory());

    //R2.23 Did our directory get created?
    if (!fDir.isDirectory())
        return;

    //R2.23 We have a working data directory to store data, save data.
    juce::File f = juce::File::getSpecialLocation(juce::File::userApplicationDataDirectory).getFullPathName() + "\\Mako Distortion 2\\ExternalData.txt";
    juce::FileOutputStream output(f);
    {
        //R4.00 Over write any data.
        output.setPosition(0);
        output.truncate();

        //R4.00 Mako IR PATHS file, version 0.
        output.writeText("MD2_SAVE_400\r\n", false, false, nullptr);
        output.writeText("DO NOT EDIT THIS FILE - Initial IR and WAVE file data that is not stored in VST data.\r\n", false, false, nullptr);

        //R4.00 Store the Samples used if any.
        output.writeText(std::to_string(Mod1_Type) + "\r\n", false, false, nullptr);
        output.writeText(std::to_string(Mod2_Type) + "\r\n", false, false, nullptr);
        output.writeText(Syn_MoMo1_Path + "\r\n", false, false, nullptr);
        output.writeText(Syn_MoMo2_Path + "\r\n", false, false, nullptr);
        output.writeText(Syn_Sammy1_Path + "\r\n", false, false, nullptr);
        output.writeText(Syn_Sammy2_Path + "\r\n", false, false, nullptr);
        output.writeText(Syn_Harpy1_Path + "\r\n", false, false, nullptr);
        output.writeText(Syn_Harpy2_Path + "\r\n", false, false, nullptr);

        //R4.00 Store Amplifier List.
        output.writeText(std::string("AMPLIFIER DATABASE") + "\r\n", false, false, nullptr);
        for (int t = 0; t < 200; t++)
        {
            output.writeText(DefAmp_Path[t] + "\r\n", false, false, nullptr);
            output.writeText(std::to_string(DefAmp_GainSetting[t]) + "\r\n", false, false, nullptr);
            output.writeText(std::to_string(DefAmp_PreGain[t]) + "\r\n", false, false, nullptr);
        }
        output.writeText("\r\n", false, false, nullptr);

        //R4.00 Store Amplifier List.
        output.writeText(std::string("IR DATABASE") + "\r\n", false, false, nullptr);
        for (int t = 0; t < 200; t++)
        {
            output.writeText(DefIR_Path[t] + "\r\n", false, false, nullptr);
        }
        output.writeText("\r\n", false, false, nullptr);
       
    }
}

//R5.00 CLIP FLOAT - Tool to trim vars to safe numbers.
float MakoDist01AudioProcessor::FILE_ClipFloat(float val, float min, float max)
{
    float val2 = val;
    if (val < min) val2 = min;
    if (max < val) val2 = max;
    return val2;
}

//R5.00 CLIP INT - Tool to trim vars to safe numbers.
int MakoDist01AudioProcessor::FILE_ClipInt(int val, int min, int max)
{
    int val2 = val;
    if (val < min) val2 = min;
    if (max < val) val2 = max;
    return val2;
}

//R5.00 Setup the user selected Amp IR. 0-19 are fixed built-ins. Default is the current IR loaded from disk.
void MakoDist01AudioProcessor::Mako_Amp_Set()
{
    int Idx = int(*Setting[e_AmpChan]);
    
    //R5.00 If the program is uninitialized, load IRs from file (editor is not loaded yet).
    if ((EDITOR_Loaded) || (Idx < 20))
    {
        //R3.00 Load the IR array with the selected Bult-in amp or file data.
        switch (int(*Setting[e_AmpChan]))
        {
        case 0: //R2.22 Not used. Code here just in case to catch a bug.        
            for (int t = 0; t < 1024; t++) InputEQ[t] = 0.0f;
            InputEQ[0] = .9f;
            InputEQ_IRGain = .8f; // .9f;
            InputEQ_GainRange = 20.0f;
            InputEQ_PreEQ = false;
            break;
        case 1://R4.00 Grandma
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_Grandma[t];
            InputEQ_IRGain = .9f;
            InputEQ_GainRange = 400.0f;
            InputEQ_PreEQ = true;
            break;
        case 2://R4.00 Trained
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_Train[t];
            InputEQ_IRGain = .1f;
            InputEQ_GainRange = 2000.0f;
            InputEQ_PreEQ = true;
            break;
        case 3://R4.00 Tweedle
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_Tweed[t];
            InputEQ_IRGain = .1f;
            InputEQ_GainRange = 2000.0f;
            InputEQ_PreEQ = true;
            break;
        case 4://R4.00 Divine
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_Div13[t];
            InputEQ_IRGain = .35f;
            InputEQ_GainRange = 2000.0f;
            InputEQ_PreEQ = true;
            break;
        case 5://R5.00 DlxCl
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_DlxCl[t];
            InputEQ_IRGain = .04f; // .1f;
            InputEQ_GainRange = 40000.0f; // 5000.0f;
            InputEQ_PreEQ = true;
            break;
        case 6://R4.00 Matches
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_MatNight[t];
            InputEQ_IRGain = .35f;
            InputEQ_GainRange = 500.0f;
            InputEQ_PreEQ = false;
            break;
        case 7://R4.00 Dr Zzzs
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_DrZ[t];
            InputEQ_IRGain = .30f;
            InputEQ_GainRange = 500.0f;
            InputEQ_PreEQ = false;
            break;
        case 8://R4.00 Dumbo
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_Dumbo[t];
            InputEQ_IRGain = .30f;
            InputEQ_GainRange = 1000.0f;
            InputEQ_PreEQ = false;
            break;
        case 9://R4.00 AC30c
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_AC30c[t];
            InputEQ_IRGain = .30f;
            InputEQ_GainRange = 1000.0f;
            InputEQ_PreEQ = false;
            break;
        case 10://R4.00 SupaLead
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_SupaLead[t];
            InputEQ_IRGain = .30f;
            InputEQ_GainRange = 1000.0f;
            InputEQ_PreEQ = false;
            break;
        case 11://R5.00 England Fire
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_EnglandFire[t];
            InputEQ_IRGain = .4f;
            InputEQ_GainRange = 1000.0f;
            InputEQ_PreEQ = false;
            break;
        case 12://R4.00 JM War 10
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_VM410[t];
            InputEQ_IRGain = .3f;
            InputEQ_GainRange = 1000.0f;
            InputEQ_PreEQ = false;
            break;
        case 13://R4.00 Bogo Sheba
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_BogoSheba[t];
            InputEQ_IRGain = .3f;
            InputEQ_GainRange = 1000.0f;
            InputEQ_PreEQ = false;
            break;
        case 14://R4.00 Bogo Orangutan
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_Orangutan[t];
            InputEQ_IRGain = .3f;
            InputEQ_GainRange = 1000.0f;
            InputEQ_PreEQ = false;
            break;
        case 15: //R4.00 JoSox
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_JSX[t];
            InputEQ_IRGain = .3f;
            InputEQ_GainRange = 1000.0f;
            InputEQ_PreEQ = false;
            break;
        case 16: //R4.00 Reverend Red
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_RevRed[t];
            InputEQ_IRGain = .3f;
            InputEQ_GainRange = 1000.0f;
            InputEQ_PreEQ = false;
            break;
        case 17: //R4.00 CrankIt
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_Krank[t];
            InputEQ_IRGain = .3f;
            InputEQ_GainRange = 1000.0f;
            InputEQ_PreEQ = false;
            break;
        case 18: //R5.00 515 III
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_5153[t];
            InputEQ_IRGain = .3f;
            InputEQ_GainRange = 1000.0f;
            InputEQ_PreEQ = false;
            break;
        case 19: //R5.00 J8 223
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_J8223[t];
            InputEQ_IRGain = .3f;
            InputEQ_GainRange = 5000.0f;
            InputEQ_PreEQ = false;
            break;
        default:
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_FromFile[t];
            break;
        }
    }
    else
    {
        if (19 < Idx)
        {
            //R5.00 Load a file IR from a file.
            FILE_Mako_Amp_Load_Wave(DefAmp_Path[Idx]);
            for (int t = 0; t < 1024; t++) InputEQ[t] = InputEQ_FromFile[t];

            //R5.00 Setup some vars based on PRE AMP or POST AMP option.
            InputEQ_PreEQ = DefAmp_PreGain[Idx];
            if (InputEQ_PreEQ)
            {
                switch (int(DefAmp_GainSetting[Idx]))
                {
                case 0: InputEQ_GainRange = 200; InputEQ_IRGain = .7f; break;
                case 1: InputEQ_GainRange = 50000; InputEQ_IRGain = .03f; break;
                case 2: InputEQ_GainRange = 500000; InputEQ_IRGain = .03f; break;
                }
                InputEQ_IRGain = InputEQ_IRGain * (1.0f - (InputEQ_VOffset * .01f));
            }
            else
            {
                switch (int(DefAmp_GainSetting[Idx]))
                {
                case 0: InputEQ_GainRange = 20; InputEQ_IRGain = .7f; break;
                case 1: InputEQ_GainRange = 500; InputEQ_IRGain = .3f; break;
                case 2: InputEQ_GainRange = 5000; InputEQ_IRGain = .3f; break;
                }
            }
            InputEQ_IRGain = InputEQ_IRGain * (1.0f - (InputEQ_VOffset * .008f));
        }

    }

    //R5.00 Adjust PreCalc gain.
    Amp_Pre_Gain = 1.0f + (*Setting[e_AmpGain] * *Setting[e_AmpGain] * InputEQ_GainRange);

    //R4.00 Clear the IR buffers or we get clicks.
    for (int t = 0; t < 1024; t++)
    {
        InEQ_AudioBuffer[0][t] = 0.0f;
        InEQ_AudioBuffer[1][t] = 0.0f;
    }

    //R4.00 Flag the editor it neds to update the PRE EQ sign.
    makoEditorNeedsUpdated = 1;
}

//R5.00 Load an 1024 sample IR wave file and store in InputEQ_FromFile.
void MakoDist01AudioProcessor::FILE_Mako_Amp_Load_Wave(juce::String tFile)
{
    float max = 0.0f;
    int maxIdx = 0;
    int LIS = 0;

    //R5.00 Setup JUCE variables to read the WAVE file.
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::File jFile = juce::File::File(tFile);
    formatManager.registerBasicFormats();
    auto fileBuffer = juce::AudioBuffer < float >::AudioBuffer();
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(jFile));

    //R5.00 Read the WAVE file.
    if (reader.get() != nullptr)
    {
        auto SampCount = (float)reader->lengthInSamples;
        if ((SampCount < 3000) && (reader->sampleRate < 50000))
        {
            fileBuffer.setSize((int)reader->numChannels, (int)reader->lengthInSamples);
            reader->read(&fileBuffer, 0, (int)reader->lengthInSamples, 0, true, false);

            LIS = (int)reader->lengthInSamples;
            if (1024 < LIS) LIS = 1024;           //R5.00 Limit to 1024 samples.

            //R5.00 Load data up to our end point, fill 0s after that.
            for (int t = 0; t < LIS; t++) InputEQ_FromFile[t] = fileBuffer.getSample(0, t);
            for (int t = LIS; t < 1024; t++) InputEQ_FromFile[t] = 0.0f;

            float Avg = 0.0f;
            for (int t = 0; t < 1024; t++) Avg += abs(InputEQ_FromFile[t]);
            InputEQ_VOffset = Avg;
        }
        else
        {
            //R5.00 Handle File size issues.
            //ERR_Message1 = "ERR: Invalid Amp IR file (1024 samples).";
        }
    }
    else
    {
        //R5.00 Handle File errors.
        //ERR_Message1 = "ERR: Amp IR file is missing or invalid.";
    }
}





//R4.00 The heart of MD2. This func applies an IR to incoming samples that represents
//R4.00 The amplifier preamp EQ. It also applies gain, thinning, etc.
float MakoDist01AudioProcessor::Mako_Amp_InputIR(float tSample, int channel)
{
    int T1;
    int BitMask = Amp_Qual_Max - 1;
    float V = 0.0f;
    float V2 = 0.0f;
    float tComp;
    float tS_Peak;
    float tS = tSample; 
    float Vmix;
    
    //R4.00 Get our current buffer index and store the new sample in our buffer.
    T1 = InEQB_Ring1[channel];
    InEQ_AudioBuffer[channel][T1] = tS;

    //R2.22 Apply input EQ IR to the incoming sample.
    for (int t = 0; t < Amp_Qual_Max; t++)
    {
        V += (InEQ_AudioBuffer[channel][T1] * InputEQ[t]);

        //R1.00 Increment index, mask off bits past 1023 to keep our index between 0-1023.
        T1 = (T1 + 1) & BitMask;
    }

    //R1.00 Decrement our ring buffer index and loop around at 0. 
    InEQB_Ring1[channel] = (InEQB_Ring1[channel] - 1) & BitMask;
    
    //R4.00 Store the CLEAN signal after the IR is applied so phase is correct.
    Vmix = tSample * Amp_Pre_Clean;
        
    //R4.00 Apply the Hard clipping gain.
    V2 = V * Amp_Pre_Gain;

    //R4.00 Hard Clipping.
    if (.9999f < V2) V2 = .9999f;
    else if (V2 < -.9999f) V2 = -.9999f;

    //R5.00 Apply Soft clipping.
    if (DoAmpSlope)
    {
        V = tanhf(V * Amp_Pre_Gain);            

        //R5.00 MIX clip styles.
        V2 = ((1.0f - *Setting[e_AmpSlope]) * V2) + (*Setting[e_AmpSlope] * V);
    }
       
    return (V2 * InputEQ_IRGain) + Vmix;
}

//R4.20 4x OVER SAMPLING version of amplifier, reduces aliasing.
//R4.20 The heart of MD2. This func applies an IR to incoming samples that represents
//R4.20 the amplifier preamp EQ. It also applies gain, thinning, etc.
float MakoDist01AudioProcessor::Mako_Amp_InputIR_4x(float tSample, int channel)
{
    int Index;
    int BitMask = Amp_Qual_Max - 1;
    float V = 0.0f;
    float tS = tSample;
    float tS_PostIR;
    float Vmix;

    //R4.00 Get our current buffer index and store the new sample in our buffer.
    Index = InEQB_Ring1[channel];
    InEQ_AudioBuffer[channel][Index] = tS;

    //R2.22 Apply input EQ IR to the incoming sample.
    for (int t = 0; t < Amp_Qual_Max; t++)
    {
        V += (InEQ_AudioBuffer[channel][Index] * InputEQ[t]);

        //R1.00 Increment index, mask off bits past 1023 to keep our index between 0-1023.
        Index = (Index + 1) & BitMask;
    }
    tS_PostIR = V; //R4.20 Store for LastSample.

    //R1.00 Decrement our ring buffer index and loop around at 0. 
    InEQB_Ring1[channel] = (InEQB_Ring1[channel] - 1) & BitMask;

    //R4.00 Store the CLEAN signal after the IR is applied so phase is correct.
    Vmix = tSample * Amp_Pre_Clean;

    //R2.00 Apply Drive.
    float V2;
    float tvDelta = (V - AmpSample_Last) * .25f;

    //R5.00 4x Over Sampling.
    for (int SampX = 1; SampX < 5; SampX++)
    {
        //R5.00 Need to interpolate between the samples here!!!
        V = AmpSample_Last + (tvDelta * SampX);

        //R5.00 Apply the Hard clipping gain.
        V2 = V * Amp_Pre_Gain;

        //R4.00 Hard Clipping.
        if (.9999f < V2)
            V2 = .9999f;
        else if (V2 < -.9999f)
            V2 = -.9999f;
        
        //R5.00 Save CPU cycles if not using SOFT slope.
        if (DoAmpSlope)
        {
            //R5.00 Apply Soft clipping.
            V = tanhf(V * Amp_Pre_Gain);

            //R5.00 MIX Hard and Soft clipping styles.
            V2 = ((1.0f - *Setting[e_AmpSlope]) * V2) + (*Setting[e_AmpSlope] * V);
        }
            
        //R5.00 4x Over Sampling filter.
        V2 = Filter_Calc_BiQuad(V2, channel, &fil_AmpOverSamp);        
    }

    //R5.00 Store the last filtered (IR) dry sample to interpolate with.
    AmpSample_Last = tS_PostIR;

    return (V2 * InputEQ_IRGain) + Vmix;
}


//R5.00 Empty function for when AMP is bypassed/off.
float MakoDist01AudioProcessor::Mako_Amp_Off(float tSample, int channel)
{
    return tSample * (*Setting[e_AmpGain] * 5.0f);
}


//R2.10 Added STANDARD TUNER.
void MakoDist01AudioProcessor::Mako_Tuner(float tS)
{
    float tSTune = 0.0;
    float Max = 0.0f;
    int Max_Idx = 0;

    //R2.10 Loop thru the six standard strings/notes.
    for (int t = 0; t <6; t++)
    {
        tSTune = Filter_Calc_BiQuad(tS, 0, &tp_Tune[t]);
        
        Tune_Max[t] = (Tune_Max[t] * .999f) + (abs(tSTune) * .001f);

        if (Tune_Cross[t] < 11)
        {
            if ((Tune_Last[t] < 0.0f) && (0.0f < tSTune)) Tune_Cross[t]++;
            if (0 < Tune_Cross[t]) Tune_Count[t]++;
        }
        else
        {
            //110.000-436.36  122.448-392.00
            Tune_Avg[t] = Tune_Count[t] * .1f;// (Tune_Avg[t] * .9f) + ((Tune_Count[t] * .1f) * .1f);
            Tune_Count[t] = 0;
            Tune_Cross[t] = 0;
        }
        Tune_Last[t] = tSTune;
    }

    //R2.10 Find the loudest string/Note.
    for (int t = 0; t < 6; t++)
    {
        if (Max < Tune_Max[t])
        {
            Max = Tune_Max[t];
            Max_Idx = t;
        }
    }

    //R2.10 If we have a loud enough signal, show the tuning.
    if (20 < Max)
    {
        makoDBG_Int = ((1 / Tune_Freq[Max_Idx]) * makoSampleRate) - Tune_Avg[Max_Idx];
        sprintf(Tune_Disp1, "Tune: %c %d", Tune_Note[Max_Idx], makoDBG_Int);        
    }
    else
    {
        Tune_Disp1[0] = 0;
    }

}



//==============================================================================
// This creates new instances of the plugin..
juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new MakoDist01AudioProcessor();
}

void MakoDist01AudioProcessor::Setup_Mod1_FunctionPointer(int Mode)
{
    
    switch (Mode)
    {
    case opt1: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_Chorus1; break;
    case opt2: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_Tremolo1; break;
    case opt3: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_ModWahA1; break;
    case opt4: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_Phaser1; break;
    case opt5: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_AutoWah1; break;
    case opt6: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_OctaWaver1; break;
    case opt7: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_Organa1; break;
    case opt8: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_Flange1; break;
    case opt9: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_Fiffy; break;
    case opt10: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_UniChorus; break;
    case opt11: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_WideLoad; break;
    case opt12: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_MoPhoSyn; break;
    case opt13: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_MoMoSyn; break;
    case opt14: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_SammySyn; break;
    case opt15: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_HarpySyn; break;
    case opt16: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_RotoBox; break;
    case opt17: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_MiniEcho; break;
    case opt18: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_MiniVerb; break;
    case opt19: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_AmbienceA; break;
    case opt20: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_AmbienceB; break;
    case opt21: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_ModWahB1; break;
    case opt22: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_ModWahC1; break;
    case opt23: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_VideoGame1; break;
    case opt24: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_DoubleChorus1; break;
    default: this->fptr_Mod1_Audio = &MakoDist01AudioProcessor::Mako_FX_None; break;
    }
    
}

void MakoDist01AudioProcessor::Setup_Mod2_FunctionPointer(int Mode)
{
    
    switch (Mode)
    {
    case opt1: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_Chorus2; break;
    case opt2: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_Tremolo2; break;
    case opt3: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_ModWahA2; break;
    case opt4: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_Phaser2; break;
    case opt5: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_AutoWah2; break;
    case opt6: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_OctaWaver2; break;
    case opt7: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_Organa2; break;
    case opt8: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_Flange2; break;
    case opt9: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_Fiffy2; break;
    case opt10: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_UniChorus2; break;
    case opt11: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_WideLoad2; break;
    case opt12: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_MoPhoSyn2; break;
    case opt13: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_MoMoSyn2; break;
    case opt14: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_SammySyn2; break;
    case opt15: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_HarpySyn2; break;
    case opt16: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_RotoBox2; break;
    case opt17: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_MiniEcho2; break;
    case opt18: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_MiniVerb2; break;
    case opt19: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_AmbienceA2; break;
    case opt20: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_AmbienceB2; break;
    case opt21: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_ModWahB2; break;
    case opt22: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_ModWahC2; break;
    case opt23: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_VideoGame2; break;
    case opt24: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_DoubleChorus2; break;
    default: this->fptr_Mod2_Audio = &MakoDist01AudioProcessor::Mako_FX_None; break;
    }
    
}

//R5.00 Initialize the oscillation buffers and vars for MOD 1.
void MakoDist01AudioProcessor::Setup_Mod1(int Mode)
{
    switch (Mode)
    {
    case opt1: //R5.00 Chorus.
        Setup_Mod1_Chorus();
        Mod1_Var[0][0] = Mod1_B_Rate_Up * (.5f + (4.0f * *Setting[e_Mod1Depth]));
        Mod1_Var[0][1] = -Mod1_Var[0][0];         
        break;
    case opt2: //R5.00 Tremolo.
        Setup_Mod1_Tremolo();
        Mod1_Wave[0] = .0f;
        Mod1_Wave[1] = .0f;
        Mod1_Var[0][0] = Mod1_B_Rate_Up * *Setting[e_Mod1Rate] * 20.0f;
        Mod1_Var[0][1] = -Mod1_Var[0][0];        
        break;
    case opt3: //R5.00 Mod Filter A ModWahA
        Setup_Mod1_ModFilter(); 
        Mod1_Var[1][0] = Mod1_B_Rate_Up * *Setting[e_Mod1Rate] * 20.0f;
        Mod1_Var[1][1] = -Mod1_Var[1][0];
        break;
    case opt4: Setup_Mod1_Chorus(); break;
    case opt5: //R5.00 Autowah
        Setup_Mod1_Chorus();
        Mod1_Var[0][0] = 20.0f + *Setting[e_Mod1LP] * 480.0f;
        Mod1_Var[0][1] = 100.0f + *Setting[e_Mod1Depth] * 18000.0f;
        Mod1_Var[1][0] = .2f + (*Setting[e_Mod1Rate] * 10.0f);
        break;
    case opt6: //R5.00 Octawaver
        Setup_Mod1_Pitch(); 
        Mod1_iVar[0][0] = 100 + (*Setting[e_Mod1Rate] * 10000);
        Mod1_iVar[0][1] = 100 + (*Setting[e_Mod1Rate] * 10000);
        break;  
    case opt7: //R5.00 Organa
        Setup_Mod1_Chorus();
        Mod1_B_Rate1[0] = .5f;
        Mod1_B_Rate1[1] = .5f;
        Mod1_B_Rate2[0] = 1.0f;
        Mod1_B_Rate2[1] = 1.0f;
        break; 
    case opt8: Setup_Mod1_Flange(); break;
    case opt9: //R5.00 Fiffy
        Setup_Mod1_Pitch(); 
        Mod1_iVar[0][0] = 100 + (*Setting[e_Mod1Rate] * 10000); 
        Mod1_iVar[0][1] = 100 + (*Setting[e_Mod1Rate] * 10000); 
        break;
    case opt10: Setup_Mod1_UniChorus(); break;
    case opt11: Setup_Mod1_WideLoad(); break; 
    case opt12: Setup_Mod1_Chorus(); break;
    case opt13: Setup_Mod1_Chorus(); break;
    case opt14: Setup_Mod1_Chorus(); break;
    case opt15: Setup_Mod1_Chorus(); break;
    case opt16: //R5.00 Rotobox 
        Setup_Mod1_Tremolo(); 
        Mod1_Wave[0] = .0f;
        Mod1_Wave[1] = .0f;
        Mod1_Var[0][0] = makoSampleRateInv * *Setting[e_Mod1Rate] * 30.0f;
        Mod1_Var[0][1] = makoSampleRateInv * *Setting[e_Mod1Rate] * -30.0f;
        break; 
    case opt17: //R5.00 MINI ECHO
        Mod1_BufferEnd[0] = *Setting[e_Mod1Depth] * 32700;
        Mod1_BufferEnd[1] = *Setting[e_Mod1Depth] * (32700 - (16350 * *Setting[e_Mod1Rate]));
        break;
    case opt18: Setup_Mod1_MiniVerb();  break;  //R5.00 MINI VERB
    case opt19: Setup_Mod1_AmbienceA(); break;  //R5.00 AMBIENCE A
    case opt20: Setup_Mod1_AmbienceB(); break;  //R5.00 AMBIENCE B        
    case opt21: //R5.00 Mod Filter B ModWahB
        Setup_Mod1_ModFilterB();          
        break; 
    case opt22: Setup_Mod1_ModFilterB(); break; //R5.00 Mod Filter C ModWahC
    case opt23: Setup_Mod1_Pitch(); Setup_Mod1_VideoGame(); break; //R5.00 Video game
    case opt24: //R5.00 Double Chorus.
        Setup_Mod1_Chorus();
        Mod1_Var[0][0] = Mod1_B_Rate_Up * (.5f + (4.0f * *Setting[e_Mod1Depth]));
        Mod1_Var[0][1] = -Mod1_Var[0][0];
        Mod1_Var[0][0] = (1.0f + (Mod1_Var[0][0] * *Setting[e_Mod1Rate])); //R5.00 Rate 1
        Mod1_Var[0][1] = (1.0f + (Mod1_Var[0][1] * *Setting[e_Mod1Rate]));
        Mod1_B_Rate1[0] = Mod1_Var[0][0];
        Mod1_B_Rate1[1] = Mod1_Var[0][1];

        Mod1_Var[1][0] = Mod1_B_Rate_Up * (.5f + (4.0f * *Setting[e_Mod1Depth]));
        Mod1_Var[1][1] = -Mod1_Var[1][0];
        Mod1_Var[1][0] = (1.0f + (Mod1_Var[1][0] * *Setting[e_Mod1LP]));  //R5.00 Rate 2
        Mod1_Var[1][1] = (1.0f + (Mod1_Var[1][1] * *Setting[e_Mod1LP]));
        Mod1_B_Rate2[0] = Mod1_Var[1][0];
        Mod1_B_Rate2[1] = Mod1_Var[1][1];
        break;
    }

    if (*Setting[e_Mod1Bal] < .5f)
    {
        Mod1_BalLR[0] = 1.0f;
        Mod1_BalLR[1] = *Setting[e_Mod1Bal] * 2;
    }
    else
    {
        Mod1_BalLR[0] = 1.0f - ((*Setting[e_Mod1Bal] - .5f) * 2.0f);
        Mod1_BalLR[1] = 1.0f;
    }
}

//R5.00 Initialize the oscillation buffers and vars for MOD 2.
void MakoDist01AudioProcessor::Setup_Mod2(int Mode)
{
    switch (Mode)
    {
    case opt1: //R5.00 Chorus
        Setup_Mod2_Chorus();
        Mod2_Var[0][0] = Mod2_B_Rate_Up * (.5f + (4.0f * *Setting[e_Mod2Depth]));
        Mod2_Var[0][1] = -Mod2_Var[0][0];       
        break;
    case opt2: //R5.00 Tremolo
        Setup_Mod2_Tremolo(); 
        Mod2_Wave[0] = .0f;
        Mod2_Wave[1] = .0f;
        Mod2_Var[0][0] = Mod2_B_Rate_Up * *Setting[e_Mod2Rate] * 20.0f;
        Mod2_Var[0][1] = -Mod2_Var[0][0];
        break;
    case opt3: //R5.00 Mod Filter A AutoWahA
        Setup_Mod2_ModFilter();
        Mod2_Var[1][0] = Mod2_B_Rate_Up * *Setting[e_Mod2Rate] * 20.0f;
        Mod2_Var[1][1] = -Mod2_Var[1][0];
        break; 
    case opt4: Setup_Mod2_Chorus(); break;
    case opt5: //R5.00 Autowah
        Setup_Mod2_Chorus();
        Mod2_Var[0][0] = 20.0f + *Setting[e_Mod2LP] * 480.0f;
        Mod2_Var[0][1] = 100.0f + *Setting[e_Mod2Depth] * 18000.0f;
        Mod2_Var[1][0] = .2f + (*Setting[e_Mod2Rate] * 10.0f);
        break;
    case opt6: //R5.00 Octawaver
        Setup_Mod2_Pitch(); 
        Mod2_iVar[0][0] = 100 + (*Setting[e_Mod2Rate] * 10000);
        Mod2_iVar[0][1] = 100 + (*Setting[e_Mod2Rate] * 10000);
        break;  
    case opt7: 
        Setup_Mod2_Chorus(); 
        Mod2_B_Rate[0] = .5f;
        Mod2_B_Rate[1] = .5f;
        Mod2_B_Rate1[0] = 1.0f;
        Mod2_B_Rate1[1] = 1.0f;
        break; //R5.00 Organa
    case opt8: Setup_Mod2_Flange(); break;
    case opt9: //R5.00 Fiffy
        Setup_Mod2_Pitch(); 
        Mod2_iVar[0][0] = 100 + (*Setting[e_Mod2Rate] * 10000);
        Mod2_iVar[0][1] = 100 + (*Setting[e_Mod2Rate] * 10000);
        break;
    case opt10: Setup_Mod2_UniChorus(); break;
    case opt11: Setup_Mod2_WideLoad(); break;
    case opt12: Setup_Mod2_Chorus(); break;
    case opt13: Setup_Mod2_Chorus(); break;
    case opt14: Setup_Mod2_Chorus(); break;
    case opt15: Setup_Mod2_Chorus(); break;
    case opt16: //R5.00 Rotobox 
        Setup_Mod2_Tremolo();
        Mod1_Wave[0] = .0f;
        Mod1_Wave[1] = .0f;
        Mod2_Var[0][0] = makoSampleRateInv * *Setting[e_Mod2Rate] * 30.0f;
        Mod2_Var[0][1] = makoSampleRateInv * *Setting[e_Mod2Rate] * -30.0f;
        break;
    case opt17: //R5.00 MINI ECHO
        Mod2_BufferEnd[0] = *Setting[e_Mod2Depth] * (32700 - (16350 * *Setting[e_Mod2Rate]));
        Mod2_BufferEnd[1] = *Setting[e_Mod2Depth] * 32700;        
        break;
    case opt18: Setup_Mod2_MiniVerb();  break;  //R5.00 MINI VERB
    case opt19: Setup_Mod2_AmbienceA(); break;  //R5.00 AMBIENCE A
    case opt20: Setup_Mod2_AmbienceB(); break;  //R5.00 AMBIENCE B        
    case opt21: Setup_Mod2_ModFilterB(); break; //R5.00 Mod Filter B ModWahB
    case opt22: Setup_Mod2_ModFilterB(); break; //R5.00 Mod Filter C ModWahC
    case opt23: Setup_Mod2_Pitch(); Setup_Mod2_VideoGame(); break; //R5.00 Video game
    case opt24: //R5.00 Double Chorus.
        Setup_Mod2_Chorus();
        Mod2_Var[0][0] = Mod2_B_Rate_Up * (.5f + (4.0f * *Setting[e_Mod2Depth]));
        Mod2_Var[0][1] = -Mod2_Var[0][0];
        Mod2_Var[0][0] = (1.0f + (Mod2_Var[0][0] * *Setting[e_Mod2Rate])); //R5.00 Rate 1
        Mod2_Var[0][1] = (1.0f + (Mod2_Var[0][1] * *Setting[e_Mod2Rate]));
        Mod2_B_Rate1[0] = Mod2_Var[0][0];
        Mod2_B_Rate1[1] = Mod2_Var[0][1];

        Mod2_Var[1][0] = Mod2_B_Rate_Up * (.5f + (4.0f * *Setting[e_Mod2Depth]));
        Mod2_Var[1][1] = -Mod2_Var[1][0];
        Mod2_Var[1][0] = (1.0f + (Mod2_Var[1][0] * *Setting[e_Mod2LP])); //R5.00 Rate 2
        Mod2_Var[1][1] = (1.0f + (Mod2_Var[1][1] * *Setting[e_Mod2LP]));
        Mod2_B_Rate2[0] = Mod2_Var[1][0];
        Mod2_B_Rate2[1] = Mod2_Var[1][1];
        break;
    }

    if (*Setting[e_Mod2Bal] < .5f)
    {
        Mod2_BalLR[0] = 1.0f;
        Mod2_BalLR[1] = *Setting[e_Mod2Bal] * 2;
    }
    else
    {
        Mod2_BalLR[0] = 1.0f - ((*Setting[e_Mod2Bal] - .5f) * 2.0f);
        Mod2_BalLR[1] = 1.0f;
    }
}

//R5.00 Setup the oscillation vars for CHORUS 1.
void MakoDist01AudioProcessor::Setup_Mod1_Chorus()
{
    Mod1_B_Rate_Up = makoSampleRateInv;     //R1.00 RATE How fast we traverse thru the modulation indexes.
    Mod1_B_Rate_Down = -makoSampleRateInv;
    Mod1_B_Rate1[0] = Mod1_B_Rate_Up;
    Mod1_B_Rate1[1] = Mod1_B_Rate_Up;
    Mod1_B_Rate2[0] = Mod1_B_Rate_Up;
    Mod1_B_Rate2[1] = Mod1_B_Rate_Up;
    Mod1_B_Offset1[0] = 800.0f; Mod1_B_Offset1[1] = 1000.0f;                                  //R5.00 Spread out offsets for Stereo effect.
    Mod1_B_Offset2[0] = 800.0f; Mod1_B_Offset2[1] = 1000.0f;
    Mod1_B_Offset_Min[0] = 280.0f + (*Setting[e_Mod1LP] * 200.0f);                            //R5.00 Chorus buffer start position 280 - 480.
    Mod1_B_Offset_Min[1] = 280.0f + (*Setting[e_Mod1LP] * 200.0f);
    Mod1_B_Offset_Max[0] = Mod1_B_Offset_Min[0] + 200.0f + (*Setting[e_Mod1Depth] * 2200.0f); //R5.00 Chorus buffer End position 480 - 2880.
    Mod1_B_Offset_Max[1] = Mod1_B_Offset_Min[1] + 200.0f + (*Setting[e_Mod1Depth] * 2200.0f);
}

//R5.00 Setup the oscillation vars for CHORUS 2.
void MakoDist01AudioProcessor::Setup_Mod2_Chorus()
{
    Mod2_B_Rate_Up = makoSampleRateInv;     //R1.00 RATE How fast we traverse thru the modulation indexes.
    Mod2_B_Rate_Down = -makoSampleRateInv;
    Mod2_B_Rate[0] = Mod2_B_Rate_Up;
    Mod2_B_Rate[1] = Mod2_B_Rate_Up;
    Mod2_B_Offset1[0] = 800.0f; Mod2_B_Offset1[1] = 1000.0f;                                    //R5.00 Spread out offsets for Stereo effect.
    Mod2_B_Offset2[0] = 800.0f; Mod2_B_Offset2[1] = 1000.0f;
    Mod2_B_Offset_Min[0] = 280.0f + (*Setting[e_Mod2LP] * 200.0f);                            //R5.00 Chorus buffer start position 280 - 480.
    Mod2_B_Offset_Min[1] = 280.0f + (*Setting[e_Mod2LP] * 200.0f);
    Mod2_B_Offset_Max[0] = Mod2_B_Offset_Min[0] + 200.0f + (*Setting[e_Mod2Depth] * 2200.0f); //R5.00 Chorus buffer End position 480 - 2880.
    Mod2_B_Offset_Max[1] = Mod2_B_Offset_Min[1] + 200.0f + (*Setting[e_Mod2Depth] * 2200.0f);
}

//R5.00 Setup for MOD1 UniChorus effect.
void MakoDist01AudioProcessor::Setup_Mod1_UniChorus()
{
    Setup_Mod1_Chorus();
    Mod1_B_Offset_Max[0] = 500 + (*Setting[e_Mod1Depth] * 3500);
    Mod1_Var[0][0] = *Setting[e_Mod1Rate] * 0.015625f; Mod1_Var[0][1] = Mod1_Var[0][0];
    Mod1_Var[1][0] = .1f + *Setting[e_Mod1LP] * .9f; Mod1_Var[1][1] = Mod1_Var[1][0];
}

//R5.00 Setup for MOD2 UniChorus effect.
void MakoDist01AudioProcessor::Setup_Mod2_UniChorus()
{
    Setup_Mod2_Chorus();
    Mod2_B_Offset_Max[0] = 500 + (*Setting[e_Mod2Depth] * 3500);
    Mod2_Var[0][0] = *Setting[e_Mod2Rate] * 0.015625f; Mod2_Var[0][1] = Mod2_Var[0][0] * .5f;
    Mod2_Var[1][0] = .1f + *Setting[e_Mod2LP] * .9f; Mod2_Var[1][1] = Mod2_Var[1][0];

}

//R5.00 Setup the oscillation vars for FLANGE 1.
void MakoDist01AudioProcessor::Setup_Mod1_Flange()
{    
    Mod1_B_Offset1[0] = 0.0f;
    Mod1_B_Offset1[1] = 0.0f;
    Mod1_B_Offset_Min[0] = 35.0f;
    Mod1_B_Offset_Min[1] = Mod1_B_Offset_Min[0];
    Mod1_Var[0][0] = Mod1_B_Rate_Up * 200.0f;
    Mod1_Var[0][1] = Mod1_B_Rate_Down * 200.0f;
    Mod1_B_Offset_Max[0] = (400 * *Setting[e_Mod1Depth]);
    Mod1_B_Offset_Max[1] = (400 * *Setting[e_Mod1Depth]);
}

void MakoDist01AudioProcessor::Setup_Mod2_Flange()
{
    Mod2_B_Offset1[0] = 0.0f;
    Mod2_B_Offset1[1] = 0.0f;
    Mod2_B_Offset_Min[0] = 35.0f;
    Mod2_B_Offset_Min[1] = Mod2_B_Offset_Min[0];
    Mod2_Var[0][0] = Mod2_B_Rate_Up * 200.0f;
    Mod2_Var[0][1] = Mod2_B_Rate_Down * 200.0f;
    Mod2_B_Offset_Max[0] = (400 * *Setting[e_Mod2Depth]);
    Mod2_B_Offset_Max[1] = (400 * *Setting[e_Mod2Depth]);
}

void MakoDist01AudioProcessor::Setup_Mod1_Tremolo()
{
    Setup_Mod1_Chorus();

    Mod1_Wave[0] = 0.0f;
    Mod1_Wave[1] = .1f;
    Mod1_Wave_Ramp[0] = Mod1_B_Rate_Up * *Setting[e_Mod1Rate] * 20.0f;
    Mod1_Wave_Ramp[1] = Mod1_Wave_Ramp[0];
}

void MakoDist01AudioProcessor::Setup_Mod2_Tremolo()
{
    Setup_Mod2_Chorus();

    Mod2_Wave[0] = 0.0f;
    Mod2_Wave[1] = .1f;
    Mod2_Wave_Ramp[0] = Mod2_B_Rate_Up * *Setting[e_Mod2Rate] * 20.0f;
    Mod2_Wave_Ramp[1] = Mod2_Wave_Ramp[0];
}

void MakoDist01AudioProcessor::Setup_Mod1_ModFilter()
{
    Setup_Mod1_Chorus();

    Mod1_Wave[0] = .0f;
    Mod1_Wave[1] = .5f;
    Mod1_Wave_Ramp[0] = Mod1_B_Rate_Up * *Setting[e_Mod1Rate] * 20.0f;
    Mod1_Wave_Ramp[1] = Mod1_Wave_Ramp[0];
}

void MakoDist01AudioProcessor::Setup_Mod2_ModFilter()
{
    Setup_Mod2_Chorus();

    Mod2_Wave[0] = 0.0f;
    Mod2_Wave[1] = .5f;
    Mod2_Wave_Ramp[0] = Mod2_B_Rate_Up * *Setting[e_Mod2Rate] * 20.0f;
    Mod2_Wave_Ramp[1] = Mod2_Wave_Ramp[0];
}

void MakoDist01AudioProcessor::Setup_Mod1_ModFilterB()
{
    Mod1_B_Idx2[0] = 0; Mod1_B_Idx2[1] = 0;
    Mod1_Var[0][0] = *Setting[e_Mod1Rate] * (makoSampleRateInv * 15.0f); Mod1_Var[0][1] = Mod1_Var[0][0];
    Mod1_Var[1][0] = pow(10.0, (*Setting[e_Mod1Depth] * -24.0f) / 20.0);
}

void MakoDist01AudioProcessor::Setup_Mod2_ModFilterB()
{
    Mod2_B_Idx2[0] = 0; Mod2_B_Idx2[1] = 0;
    Mod2_Var[0][0] = *Setting[e_Mod2Rate] * (makoSampleRateInv * 15.0f); Mod2_Var[0][1] = Mod2_Var[0][0];    
    Mod2_Var[1][0] = pow(10.0, (*Setting[e_Mod2Depth] * -24.0f) / 20.0);
}

//R5.00 Mod setup for FIFFY and OCTAWAVER.
void MakoDist01AudioProcessor::Setup_Mod1_Pitch()
{
    Mod1_Var[0][0] = .25f;
    Mod1_Var[0][1] = .25f;
    Mod1_iVar[0][1] = 1000;
    Mod1_iVar[1][1] = 1000;
    Mod1_B_Idx2[0] = 0.0f;
    Mod1_B_Idx2[1] = 0.0f; // + *Setting[e_Mod1Depth] * 1000.0f;
}

//R5.00 Mod setup for FIFFY and OCTAWAVER.
void MakoDist01AudioProcessor::Setup_Mod2_Pitch()
{
    Mod2_Var[0][0] = .25f;
    Mod2_Var[0][1] = .25f;
    Mod2_iVar[0][1] = 1000;
    Mod2_iVar[1][1] = 1000;
    Mod2_B_Idx2[0] = 0.0f;
    Mod2_B_Idx2[1] = 0.0f; // +*Setting[e_Mod2Depth] * 1000.0f;
}

//R5.00 Video game Def setup.
void MakoDist01AudioProcessor::Setup_Mod1_VideoGame()
{
    int Mode = *Setting[e_Mod1Depth] * 10;
    float Rate = 1.0f - *Setting[e_Mod1Rate];

    switch (Mode)
    {
    case 0:
        VideoGameDef1.cnt = 3;  
        VideoGameDef1.Rate[0] = .5f; VideoGameDef1.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[1] = .25f; VideoGameDef1.Depth[1] = 100 + (Rate * 4000);
        VideoGameDef1.Rate[2] = .375f; VideoGameDef1.Depth[2] = 100 + (Rate * 4000);
        VideoGameDef1.Rate[3] = .25f; VideoGameDef1.Depth[3] = 100 + (Rate * 8000);
        break;
    case 1:
        VideoGameDef1.cnt = 3;
        VideoGameDef1.Rate[0] = .25f; VideoGameDef1.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[1] = .75f; VideoGameDef1.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[2] = .5f; VideoGameDef1.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[3] = .375f; VideoGameDef1.Depth[3] = 100 + (Rate * 8000);
        break;
    case 2:
        VideoGameDef1.cnt = 7;
        VideoGameDef1.Rate[0] = .25f; VideoGameDef1.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[1] = .375f; VideoGameDef1.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[2] = .5f; VideoGameDef1.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[3] = .625f; VideoGameDef1.Depth[3] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[4] = .75f; VideoGameDef1.Depth[4] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[5] = .875f; VideoGameDef1.Depth[5] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[6] = .5f; VideoGameDef1.Depth[6] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[7] = .25f; VideoGameDef1.Depth[7] = 100 + (Rate * 8000);
        break;
    case 3:
        VideoGameDef1.cnt = 7;
        VideoGameDef1.Rate[0] = .5f; VideoGameDef1.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[1] = .5613f; VideoGameDef1.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[2] = .6299f; VideoGameDef1.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[3] = .6675f; VideoGameDef1.Depth[3] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[4] = .7492f; VideoGameDef1.Depth[4] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[5] = .8409f; VideoGameDef1.Depth[5] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[6] = .9439f; VideoGameDef1.Depth[6] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[7] = .99f; VideoGameDef1.Depth[7] = 100 + (Rate * 8000);
        break;
    case 4:
        //.75  = E
        //.625 = B
        //.5   = E
        //.475 = F
        //.45  = F#
        //.4   = G
        //.375 = G#
        //.35  = G# +
        //.325 = A
        //.3   = Bb
        //.25  = B
        //.2   = C
        //.1   = D
        VideoGameDef1.cnt = 5;
        VideoGameDef1.Rate[0] = .2f; VideoGameDef1.Depth[0] = 100 + (Rate * 2000);
        VideoGameDef1.Rate[1] = .325f; VideoGameDef1.Depth[1] = 100 + (Rate * 2000);
        VideoGameDef1.Rate[2] = .25f; VideoGameDef1.Depth[2] = 100 + (Rate * 2000);
        VideoGameDef1.Rate[3] = .4f; VideoGameDef1.Depth[3] = 100 + (Rate * 2000);
        VideoGameDef1.Rate[4] = .325f; VideoGameDef1.Depth[4] = 100 + (Rate * 2000);
        VideoGameDef1.Rate[5] = .475f; VideoGameDef1.Depth[5] = 100 + (Rate * 8000);
        //VideoGameDef1.Rate[6] = .9439f; VideoGameDef1.Depth[6] = 100 + (Rate * 8000);
        //VideoGameDef1.Rate[7] = .99f; VideoGameDef1.Depth[7] = 100 + (Rate * 8000);
        break;
    case 5:
        VideoGameDef1.cnt = 5;
        VideoGameDef1.Rate[0] = .5f; VideoGameDef1.Depth[0] = 100 + (Rate * 4000);
        VideoGameDef1.Rate[1] = .75; VideoGameDef1.Depth[1] = 100 + (Rate * 200);
        VideoGameDef1.Rate[2] = .5f; VideoGameDef1.Depth[2] = 100 + (Rate * 4000);
        VideoGameDef1.Rate[3] = .75f; VideoGameDef1.Depth[3] = 100 + (Rate * 200);
        VideoGameDef1.Rate[4] = .5f; VideoGameDef1.Depth[4] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[5] = .75f; VideoGameDef1.Depth[5] = 100 + (Rate * 200);
        //VideoGameDef1.Rate[6] = .9439f; VideoGameDef1.Depth[6] = 100 + (Rate * 8000);
        //VideoGameDef1.Rate[7] = .99f; VideoGameDef1.Depth[7] = 100 + (Rate * 8000);
        break;
    case 6:
        VideoGameDef1.cnt = 5;
        VideoGameDef1.Rate[0] = .5f; VideoGameDef1.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[1] = .75f; VideoGameDef1.Depth[1] = 100 + (Rate * 40);
        VideoGameDef1.Rate[2] = .25f; VideoGameDef1.Depth[2] = 100 + (Rate * 4000);
        VideoGameDef1.Rate[3] = .75f; VideoGameDef1.Depth[3] = 100 + (Rate * 40);
        VideoGameDef1.Rate[4] = .25f; VideoGameDef1.Depth[4] = 100 + (Rate * 4000);
        VideoGameDef1.Rate[5] = .75f; VideoGameDef1.Depth[5] = 100 + (Rate * 40);
        break;
    case 7:
        VideoGameDef1.cnt = 7;
        VideoGameDef1.Rate[0] = .500f; VideoGameDef1.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[1] = .325f; VideoGameDef1.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[2] = .250f; VideoGameDef1.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[3] = .325f; VideoGameDef1.Depth[3] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[4] = .500f; VideoGameDef1.Depth[4] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[5] = .250f; VideoGameDef1.Depth[5] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[6] = .325f; VideoGameDef1.Depth[6] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[7] = .250f; VideoGameDef1.Depth[7] = 100 + (Rate * 8000);
        break;
    case 8:
        VideoGameDef1.cnt = 7;
        VideoGameDef1.Rate[0] = .250f; VideoGameDef1.Depth[0] = 100 + (Rate * 2000);
        VideoGameDef1.Rate[1] = .500f; VideoGameDef1.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[2] = .250f; VideoGameDef1.Depth[2] = 100 + (Rate * 2000);
        VideoGameDef1.Rate[3] = .325f; VideoGameDef1.Depth[3] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[4] = .250f; VideoGameDef1.Depth[4] = 100 + (Rate * 2000);
        VideoGameDef1.Rate[5] = .325f; VideoGameDef1.Depth[5] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[6] = .250f; VideoGameDef1.Depth[6] = 100 + (Rate * 2000);
        VideoGameDef1.Rate[7] = .500f; VideoGameDef1.Depth[7] = 100 + (Rate * 8000);
        break;
    case 9:
        VideoGameDef1.cnt = 7;
        VideoGameDef1.Rate[0] = .50f; VideoGameDef1.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[1] = .1f; VideoGameDef1.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[2] = .50f; VideoGameDef1.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[3] = .1f; VideoGameDef1.Depth[3] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[4] = .25f; VideoGameDef1.Depth[4] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[5] = .1f; VideoGameDef1.Depth[5] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[6] = .25f; VideoGameDef1.Depth[6] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[7] = .1f; VideoGameDef1.Depth[7] = 100 + (Rate * 8000);
        break;
    default:
        VideoGameDef1.cnt = 3;
        VideoGameDef1.Rate[0] = .5f; VideoGameDef1.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[1] = .25f; VideoGameDef1.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[2] = .375f; VideoGameDef1.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef1.Rate[3] = .5f; VideoGameDef1.Depth[3] = 100 + (Rate * 8000);
        break;
    }
    
}

void MakoDist01AudioProcessor::Setup_Mod2_VideoGame()
{
    int Mode = *Setting[e_Mod2Depth] * 10;
    float Rate = 1.0f - *Setting[e_Mod2Rate];

    switch (Mode)
    {
    case 0:
        VideoGameDef2.cnt = 3;
        VideoGameDef2.Rate[0] = .5f; VideoGameDef2.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[1] = .25f; VideoGameDef2.Depth[1] = 100 + (Rate * 4000);
        VideoGameDef2.Rate[2] = .375f; VideoGameDef2.Depth[2] = 100 + (Rate * 4000);
        VideoGameDef2.Rate[3] = .25f; VideoGameDef2.Depth[3] = 100 + (Rate * 8000);
        break;
    case 1:
        VideoGameDef2.cnt = 3;
        VideoGameDef2.Rate[0] = .25f; VideoGameDef2.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[1] = .75f; VideoGameDef2.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[2] = .5f; VideoGameDef2.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[3] = .375f; VideoGameDef2.Depth[3] = 100 + (Rate * 8000);
        break;
    case 2:
        VideoGameDef2.cnt = 7;
        VideoGameDef2.Rate[0] = .25f; VideoGameDef2.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[1] = .375f; VideoGameDef2.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[2] = .5f; VideoGameDef2.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[3] = .625f; VideoGameDef2.Depth[3] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[4] = .75f; VideoGameDef2.Depth[4] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[5] = .875f; VideoGameDef2.Depth[5] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[6] = .5f; VideoGameDef2.Depth[6] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[7] = .25f; VideoGameDef2.Depth[7] = 100 + (Rate * 8000);
        break;
    case 3:
        VideoGameDef2.cnt = 7;
        VideoGameDef2.Rate[0] = .5f; VideoGameDef2.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[1] = .5613f; VideoGameDef2.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[2] = .6299f; VideoGameDef2.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[3] = .6675f; VideoGameDef2.Depth[3] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[4] = .7492f; VideoGameDef2.Depth[4] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[5] = .8409f; VideoGameDef2.Depth[5] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[6] = .9439f; VideoGameDef2.Depth[6] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[7] = .99f; VideoGameDef2.Depth[7] = 100 + (Rate * 8000);
        break;
    case 4:
        //.75  = E
        //.625 = B
        //.5   = E
        //.475 = F
        //.45  = F#
        //.4   = G
        //.375 = G#
        //.35  = G# +
        //.325 = A
        //.3   = Bb
        //.25  = B
        //.2   = C
        //.1   = D
        VideoGameDef2.cnt = 5;
        VideoGameDef2.Rate[0] = .2f; VideoGameDef2.Depth[0] = 100 + (Rate * 2000);
        VideoGameDef2.Rate[1] = .325f; VideoGameDef2.Depth[1] = 100 + (Rate * 2000);
        VideoGameDef2.Rate[2] = .25f; VideoGameDef2.Depth[2] = 100 + (Rate * 2000);
        VideoGameDef2.Rate[3] = .4f; VideoGameDef2.Depth[3] = 100 + (Rate * 2000);
        VideoGameDef2.Rate[4] = .325f; VideoGameDef2.Depth[4] = 100 + (Rate * 2000);
        VideoGameDef2.Rate[5] = .475f; VideoGameDef2.Depth[5] = 100 + (Rate * 8000);
        //VideoGameDef2.Rate[6] = .9439f; VideoGameDef2.Depth[6] = 100 + (Rate * 8000);
        //VideoGameDef2.Rate[7] = .99f; VideoGameDef2.Depth[7] = 100 + (Rate * 8000);
        break;
    case 5:
        VideoGameDef2.cnt = 5;
        VideoGameDef2.Rate[0] = .5f; VideoGameDef2.Depth[0] = 100 + (Rate * 4000);
        VideoGameDef2.Rate[1] = .75; VideoGameDef2.Depth[1] = 100 + (Rate * 200);
        VideoGameDef2.Rate[2] = .5f; VideoGameDef2.Depth[2] = 100 + (Rate * 4000);
        VideoGameDef2.Rate[3] = .75f; VideoGameDef2.Depth[3] = 100 + (Rate * 200);
        VideoGameDef2.Rate[4] = .5f; VideoGameDef2.Depth[4] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[5] = .75f; VideoGameDef2.Depth[5] = 100 + (Rate * 200);
        //VideoGameDef2.Rate[6] = .9439f; VideoGameDef2.Depth[6] = 100 + (Rate * 8000);
        //VideoGameDef2.Rate[7] = .99f; VideoGameDef2.Depth[7] = 100 + (Rate * 8000);
        break;
    case 6:
        VideoGameDef2.cnt = 5;
        VideoGameDef2.Rate[0] = .5f; VideoGameDef2.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[1] = .75f; VideoGameDef2.Depth[1] = 100 + (Rate * 40);
        VideoGameDef2.Rate[2] = .25f; VideoGameDef2.Depth[2] = 100 + (Rate * 4000);
        VideoGameDef2.Rate[3] = .75f; VideoGameDef2.Depth[3] = 100 + (Rate * 40);
        VideoGameDef2.Rate[4] = .25f; VideoGameDef2.Depth[4] = 100 + (Rate * 4000);
        VideoGameDef2.Rate[5] = .75f; VideoGameDef2.Depth[5] = 100 + (Rate * 40);
        break;
    case 7:
        VideoGameDef2.cnt = 7;
        VideoGameDef2.Rate[0] = .500f; VideoGameDef2.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[1] = .325f; VideoGameDef2.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[2] = .250f; VideoGameDef2.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[3] = .325f; VideoGameDef2.Depth[3] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[4] = .500f; VideoGameDef2.Depth[4] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[5] = .250f; VideoGameDef2.Depth[5] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[6] = .325f; VideoGameDef2.Depth[6] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[7] = .250f; VideoGameDef2.Depth[7] = 100 + (Rate * 8000);
        break;
    case 8:
        VideoGameDef2.cnt = 7;
        VideoGameDef2.Rate[0] = .250f; VideoGameDef2.Depth[0] = 100 + (Rate * 2000);
        VideoGameDef2.Rate[1] = .500f; VideoGameDef2.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[2] = .250f; VideoGameDef2.Depth[2] = 100 + (Rate * 2000);
        VideoGameDef2.Rate[3] = .325f; VideoGameDef2.Depth[3] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[4] = .250f; VideoGameDef2.Depth[4] = 100 + (Rate * 2000);
        VideoGameDef2.Rate[5] = .325f; VideoGameDef2.Depth[5] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[6] = .250f; VideoGameDef2.Depth[6] = 100 + (Rate * 2000);
        VideoGameDef2.Rate[7] = .500f; VideoGameDef2.Depth[7] = 100 + (Rate * 8000);
        break;
    case 9:
        VideoGameDef2.cnt = 7;
        VideoGameDef2.Rate[0] = .50f; VideoGameDef2.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[1] = .1f; VideoGameDef2.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[2] = .50f; VideoGameDef2.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[3] = .1f; VideoGameDef2.Depth[3] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[4] = .25f; VideoGameDef2.Depth[4] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[5] = .1f; VideoGameDef2.Depth[5] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[6] = .25f; VideoGameDef2.Depth[6] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[7] = .1f; VideoGameDef2.Depth[7] = 100 + (Rate * 8000);
        break;
    default:
        VideoGameDef2.cnt = 3;
        VideoGameDef2.Rate[0] = .5f; VideoGameDef2.Depth[0] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[1] = .25f; VideoGameDef2.Depth[1] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[2] = .375f; VideoGameDef2.Depth[2] = 100 + (Rate * 8000);
        VideoGameDef2.Rate[3] = .5f; VideoGameDef2.Depth[3] = 100 + (Rate * 8000);
        break;
    }
}

void MakoDist01AudioProcessor::Setup_Mod1_WideLoad()
{
    Setup_Mod1_Chorus();
    float tGain = (-1.0f + (2.0f * (*Setting[e_Mod1Rate])));
    Filter_BP_Coeffs(tGain * 6.0f, 500.0f, .35f, &filMod1[0]);
    Filter_BP_Coeffs(-tGain * 6.0f, 500.0f, .35f, &filMod1[1]);
}

void MakoDist01AudioProcessor::Setup_Mod2_WideLoad()
{
    Setup_Mod2_Chorus();
    float tGain = (-1.0f + (2.0f * (*Setting[e_Mod2Rate])));
    Filter_BP_Coeffs(tGain * 6.0f, 500.0f, .35f, &filMod2[0]);
    Filter_BP_Coeffs(-tGain * 6.0f, 500.0f, .35f, &filMod2[1]);
}

void MakoDist01AudioProcessor::Setup_Mod1_MiniVerb()
{
    Mod1_BufferEnd[0] = *Setting[e_Mod1Depth] * 32000;
    Mod1_iVar[0][0] = .06f * Mod1_BufferEnd[0];
    Mod1_iVar[0][1] = .09f * Mod1_BufferEnd[0];
    Mod1_iVar[0][2] = .17f * Mod1_BufferEnd[0];
    Mod1_iVar[0][3] = .32f * Mod1_BufferEnd[0];
    Mod1_iVar[0][4] = .45f * Mod1_BufferEnd[0];
    Mod1_iVar[0][5] = .59f * Mod1_BufferEnd[0];
    Mod1_iVar[0][6] = .75f * Mod1_BufferEnd[0];
    Mod1_iVar[0][7] = .98f * Mod1_BufferEnd[0];
    for (int t = 0; t < 8; t++)
        Mod1_iVar[1][t] = Mod1_iVar[0][t] + 500;
    Mod1_BufferEnd[1] = Mod1_BufferEnd[0] + 500;
}

void MakoDist01AudioProcessor::Setup_Mod2_MiniVerb()
{
    Mod2_BufferEnd[1] = *Setting[e_Mod2Depth] * 32000;
    Mod2_iVar[1][0] = .06f * Mod2_BufferEnd[1];
    Mod2_iVar[1][1] = .09f * Mod2_BufferEnd[1];
    Mod2_iVar[1][2] = .17f * Mod2_BufferEnd[1];
    Mod2_iVar[1][3] = .32f * Mod2_BufferEnd[1];
    Mod2_iVar[1][4] = .45f * Mod2_BufferEnd[1];
    Mod2_iVar[1][5] = .59f * Mod2_BufferEnd[1];
    Mod2_iVar[1][6] = .75f * Mod2_BufferEnd[1];
    Mod2_iVar[1][7] = .98f * Mod2_BufferEnd[1];
    for (int t = 0; t < 8; t++)
        Mod2_iVar[0][t] = Mod2_iVar[1][t] + 500;
    Mod2_BufferEnd[0] = Mod2_BufferEnd[1] + 500;
}

void MakoDist01AudioProcessor::Setup_Mod1_AmbienceA()
{
    Mod1_BufferEnd[0] = *Setting[e_Mod1Depth] * 32000;
    Mod1_iVar[0][0] = .06f * Mod1_BufferEnd[0];
    Mod1_iVar[0][1] = .09f * Mod1_BufferEnd[0];
    Mod1_iVar[0][2] = .17f * Mod1_BufferEnd[0];
    Mod1_iVar[0][3] = .32f * Mod1_BufferEnd[0];
    Mod1_iVar[0][4] = .45f * Mod1_BufferEnd[0];
    Mod1_iVar[0][5] = .59f * Mod1_BufferEnd[0];
    Mod1_iVar[0][6] = .75f * Mod1_BufferEnd[0];
    Mod1_iVar[0][7] = .98f * Mod1_BufferEnd[0];
    for (int t = 0; t < 8; t++)
        Mod1_iVar[1][t] = Mod1_iVar[0][t] + 500;
    Mod1_BufferEnd[1] = Mod1_BufferEnd[0] + 500;
}

void MakoDist01AudioProcessor::Setup_Mod2_AmbienceA()
{
    Mod2_BufferEnd[1] = *Setting[e_Mod2Depth] * 32000;
    Mod2_iVar[1][0] = .06f * Mod2_BufferEnd[1];
    Mod2_iVar[1][1] = .09f * Mod2_BufferEnd[1];
    Mod2_iVar[1][2] = .17f * Mod2_BufferEnd[1];
    Mod2_iVar[1][3] = .32f * Mod2_BufferEnd[1];
    Mod2_iVar[1][4] = .45f * Mod2_BufferEnd[1];
    Mod2_iVar[1][5] = .59f * Mod2_BufferEnd[1];
    Mod2_iVar[1][6] = .75f * Mod2_BufferEnd[1];
    Mod2_iVar[1][7] = .98f * Mod2_BufferEnd[1];
    for (int t = 0; t < 8; t++)
        Mod2_iVar[0][t] = Mod2_iVar[1][t] + 500;
    Mod2_BufferEnd[0] = Mod2_BufferEnd[1] + 500;
}

void MakoDist01AudioProcessor::Setup_Mod1_AmbienceB()
{
    Mod1_BufferEnd[0] = *Setting[e_Mod1Depth] * 32000;
    Mod1_iVar[0][0] = .09f * Mod1_BufferEnd[0];
    Mod1_iVar[0][1] = .32f * Mod1_BufferEnd[0];
    Mod1_iVar[0][2] = .59f * Mod1_BufferEnd[0];
    Mod1_iVar[0][3] = .98f * Mod1_BufferEnd[0];
    Mod1_iVar[1][0] = .13f * Mod1_BufferEnd[0];
    Mod1_iVar[1][1] = .27f * Mod1_BufferEnd[0];
    Mod1_iVar[1][2] = .45f * Mod1_BufferEnd[0];
    Mod1_iVar[1][3] = .92f * Mod1_BufferEnd[0];    
    Mod1_BufferEnd[1] = Mod1_BufferEnd[0];     
}

void MakoDist01AudioProcessor::Setup_Mod2_AmbienceB()
{
    Mod2_BufferEnd[1] = *Setting[e_Mod2Depth] * 32000;
    Mod2_iVar[1][0] = .09f * Mod2_BufferEnd[1];
    Mod2_iVar[1][1] = .32f * Mod2_BufferEnd[1];
    Mod2_iVar[1][2] = .59f * Mod2_BufferEnd[1];
    Mod2_iVar[1][3] = .98f * Mod2_BufferEnd[1];
    Mod2_iVar[0][0] = .13f * Mod2_BufferEnd[1];
    Mod2_iVar[0][1] = .27f * Mod2_BufferEnd[1];
    Mod2_iVar[0][2] = .45f * Mod2_BufferEnd[1];
    Mod2_iVar[0][3] = .92f * Mod2_BufferEnd[1];
    Mod2_BufferEnd[1] = Mod2_BufferEnd[1];
}

void MakoDist01AudioProcessor::F10_Phaser_Init()
{
    f10a_coeffs.a1 = 1.0f;
    f10a_coeffs.a2 = 0.0f;
    f10a_coeffs.b2 = 0.0f;

    f10b_coeffs.a1 = 1.0f;
    f10b_coeffs.a2 = 0.0f;
    f10b_coeffs.b2 = 0.0f;

    f10c_coeffs.a1 = 1.0f;
    f10c_coeffs.a2 = 0.0f;
    f10c_coeffs.b2 = 0.0f;

    f10d_coeffs.a1 = 1.0f;
    f10d_coeffs.a2 = 0.0f;
    f10d_coeffs.b2 = 0.0f;

    f10e_coeffs.a1 = 1.0f;
    f10e_coeffs.a2 = 0.0f;
    f10e_coeffs.b2 = 0.0f;

    f10f_coeffs.a1 = 1.0f;
    f10f_coeffs.a2 = 0.0f;
    f10f_coeffs.b2 = 0.0f;
}

void MakoDist01AudioProcessor::F10_Phaser2_Init()
{
    fM2_10a_coeffs.a1 = 1.0f;
    fM2_10a_coeffs.a2 = 0.0f;
    fM2_10a_coeffs.b2 = 0.0f;

    fM2_10b_coeffs.a1 = 1.0f;
    fM2_10b_coeffs.a2 = 0.0f;
    fM2_10b_coeffs.b2 = 0.0f;

    fM2_10c_coeffs.a1 = 1.0f;
    fM2_10c_coeffs.a2 = 0.0f;
    fM2_10c_coeffs.b2 = 0.0f;

    fM2_10d_coeffs.a1 = 1.0f;
    fM2_10d_coeffs.a2 = 0.0f;
    fM2_10d_coeffs.b2 = 0.0f;    
}

//R1.00 FILTERS USED FOR PHASER 1.
void MakoDist01AudioProcessor::F10a_Phaser_coeffs(float fc)
{
    //R1.00 Will Pirkle Book
    //float alphaNumerator = tanf((pi * fc) / makoSampleRate) - 1.0;
    //float alphaDenominator = tanf((pi * fc) / makoSampleRate) + 1.0;
    //float alpha = alphaNumerator / alphaDenominator;
    //f10a_coeffs.a0 = alpha;
    //f10a_coeffs.a1 = 1.0;
    //f10a_coeffs.a2 = 0.0;
    //f10a_coeffs.b1 = alpha;
    //f10a_coeffs.b2 = 0.0;
    float fac = tanf((pi * fc) * makoSampleRateInv);
    f10a_coeffs.a0 = (fac - 1.0f) / (fac + 1.0f);
    f10a_coeffs.b1 = f10a_coeffs.a0;

}

void MakoDist01AudioProcessor::F10b_Phaser_coeffs(float fc)
{
    float fac = tanf((pi * fc) * makoSampleRateInv);
    f10b_coeffs.a0 = (fac - 1.0f) / (fac + 1.0f);
    f10b_coeffs.b1 = f10b_coeffs.a0;
}

void MakoDist01AudioProcessor::F10c_Phaser_coeffs(float fc)
{
    float fac = tanf((pi * fc) * makoSampleRateInv);
    f10c_coeffs.a0 = (fac - 1.0f) / (fac + 1.0f);
    f10c_coeffs.b1 = f10c_coeffs.a0;
}

void MakoDist01AudioProcessor::F10d_Phaser_coeffs(float fc)
{
    float fac = tanf((pi * fc) * makoSampleRateInv);
    f10d_coeffs.a0 = (fac - 1.0f) / (fac + 1.0f);
    f10d_coeffs.b1 = f10d_coeffs.a0;
}


void MakoDist01AudioProcessor::F10e_Phaser_coeffs(float fc)
{
    float fac = tanf((pi * fc) * makoSampleRateInv);
    f10e_coeffs.a0 = (fac - 1.0f) / (fac + 1.0f);
    f10e_coeffs.b1 = f10e_coeffs.a0;
}

void MakoDist01AudioProcessor::F10f_Phaser_coeffs(float fc)
{
    float fac = tanf((pi * fc) * makoSampleRateInv);
    f10f_coeffs.a0 = (fac - 1.0f) / (fac + 1.0f);
    f10f_coeffs.b1 = f10f_coeffs.a0;
}


//R1.00 FILTERS USED FOR PHASER 2.
void MakoDist01AudioProcessor::F10a_Phaser2_coeffs(float fc)
{
    float fac = tanf((pi * fc) * makoSampleRateInv);
    fM2_10a_coeffs.a0 = (fac - 1.0f) / (fac + 1.0f);
    fM2_10a_coeffs.b1 = fM2_10a_coeffs.a0;
}

void MakoDist01AudioProcessor::F10b_Phaser2_coeffs(float fc)
{
    float fac = tanf((pi * fc) * makoSampleRateInv);
    fM2_10b_coeffs.a0 = (fac - 1.0f) / (fac + 1.0f);
    fM2_10b_coeffs.b1 = fM2_10b_coeffs.a0;
}

void MakoDist01AudioProcessor::F10c_Phaser2_coeffs(float fc)
{
    float fac = tanf((pi * fc) * makoSampleRateInv);
    fM2_10c_coeffs.a0 = (fac - 1.0f) / (fac + 1.0f);
    fM2_10c_coeffs.b1 = fM2_10c_coeffs.a0;
}

void MakoDist01AudioProcessor::F10d_Phaser2_coeffs(float fc)
{
    float fac = tanf((pi * fc) * makoSampleRateInv);
    fM2_10d_coeffs.a0 = (fac - 1.0f) / (fac + 1.0f);
    fM2_10d_coeffs.b1 = fM2_10d_coeffs.a0;
}


//***************************************************************************************************************
//R4.00 GENERIC FILTERS
//***************************************************************************************************************
//R4.00 This func applies the filter to a sample using coefficients calculated else where.
float MakoDist01AudioProcessor::Filter_Calc_BiQuad(float tSample, int channel, tp_filter* fn)
{
    float tS = tSample;

    fn->xn0[channel] = tS;
    tS = fn->a0 * fn->xn0[channel] + fn->a1 * fn->xn1[channel] + fn->a2 * fn->xn2[channel] - fn->b1 * fn->yn1[channel] - fn->b2 * fn->yn2[channel];
    fn->xn2[channel] = fn->xn1[channel]; fn->xn1[channel] = fn->xn0[channel]; fn->yn2[channel] = fn->yn1[channel]; fn->yn1[channel] = tS;

    return tS;
}

//R4.00 This version reduces calcs for when the filter is not being applied but the buffers should still be updated.
float MakoDist01AudioProcessor::Filter_Calc_BiQuad_Bypass(bool DoCalcs, float tSample, int channel, tp_filter* fn)
{
    float tS = tSample;

    fn->xn0[channel] = tS;
    if (DoCalcs) tS = fn->a0 * fn->xn0[channel] + fn->a1 * fn->xn1[channel] + fn->a2 * fn->xn2[channel] - fn->b1 * fn->yn1[channel] - fn->b2 * fn->yn2[channel];
    fn->xn2[channel] = fn->xn1[channel]; fn->xn1[channel] = fn->xn0[channel]; fn->yn2[channel] = fn->yn1[channel]; fn->yn1[channel] = tS;

    return tS;
}

//R4.00 Second order parametric/peaking boost filter with constant-Q
void MakoDist01AudioProcessor::Filter_BP_Coeffs(float Gain_dB, float Fc, float Q, tp_filter* fn)
{
    float K = pi2 * (Fc * .5f) * makoSampleRateInv;
    fn->K = K;
    float K2 = K * K;
    float V0 = pow(10.0, Gain_dB / 20.0);
    float GF = (V0 * K) / Q;
    float KQ = K / Q;

    float a = (1.0f + GF) + K2;
    float b = 2.0f * (K2 - 1.0f);
    float g = (1.0f - GF) + K2;
    float d = (1.0f - KQ) + K2;
    float dd = 1.0f / (1.0f + KQ + K2);

    fn->a0 = a * dd;
    fn->a1 = b * dd;
    fn->a2 = g * dd;
    fn->b1 = b * dd;
    fn->b2 = d * dd;
    fn->c0 = 1.0f;
    fn->d0 = 0.0f;
}

void MakoDist01AudioProcessor::Filter_BP_Coeffs_Fast(float Gain_Actual, float Fc, float Q, tp_filter* fn)
{
    float K = pi2 * (Fc * .5f) * makoSampleRateInv;
    //fn->K = K;
    float K2 = K * K;
    float V0 = Gain_Actual; // pow(10.0, Gain_dB / 20.0);
    float KQ = K / Q;
    float GF = V0 * KQ; // (V0 * K) / Q;
    
    float dd = 1.0f / (1.0f + KQ + K2);
    fn->a0 = dd * ((1.0f + GF) + K2);
    fn->a1 = dd * (2.0f * (K2 - 1.0f));
    fn->b1 = fn->a1;
    fn->a2 = dd * ((1.0f - GF) + K2);
    fn->b2 = dd * ((1.0f - KQ) + K2);
    fn->c0 = 1.0f;
    fn->d0 = 0.0f;
}



//R4.00 Optimized for speed when being called continuously.
void MakoDist01AudioProcessor::Filter_BP_Coeffs_GainOnly(float Gain_dB, float Fc, float Q, tp_filter* fn)
{
    //R4.00 Second order parametric/peaking boost filter with constant-Q
    float K2 = fn->K * fn->K;
    float V0 = pow(10.0, Gain_dB / 20.0);
    float GF = (V0 * fn->K) / Q;
    float KQ = fn->K / Q;

    float a = (1.0f + GF) + K2;
    float g = (1.0f - GF) + K2;
    float dd = 1.0f / (1.0f + KQ + K2);

    fn->a0 = a * dd;
    fn->a2 = g * dd;    
}

//R4.00 Second order LOW PASS filter. 
void MakoDist01AudioProcessor::Filter_LP_Coeffs(float fc, tp_filter* fn)
{ 
    float c = 1.0f / (tanf(pi * fc * makoSampleRateInv));
    fn->a0 = 1.0f / (1.0f + sqrt2 * c + (c * c));
    fn->a1 = 2.0f * fn->a0;
    fn->a2 = fn->a0;
    fn->b1 = 2.0f * fn->a0 * (1.0f - (c * c));
    fn->b2 = fn->a0 * (1.0f - sqrt2 * c + (c * c));
}

//R5.00 LOW PASS filter used to filter harmonics in 4X Over Samapling routine.. 
void MakoDist01AudioProcessor::Filter_LP_Coeffs_4xOS(float fc, tp_filter* fn)
{
    float c = 1.0f / (tanf(pi * fc / (makoSampleRate * 4)));     //R5.00 4x sample Rate.
    fn->a0 = 1.0f / (1.0f + sqrt2 * c + (c * c));
    fn->a1 = 2.0f * fn->a0;
    fn->a2 = fn->a0;
    fn->b1 = 2.0f * fn->a0 * (1.0f - (c * c));
    fn->b2 = fn->a0 * (1.0f - sqrt2 * c + (c * c));
}

//F4.00 Second order butterworth High Pass.
void MakoDist01AudioProcessor::Filter_HP_Coeffs(float fc, tp_filter* fn)
{    
    float c = tanf(pi * fc * makoSampleRateInv);
    fn->a0 = 1.0f / (1.0f + sqrt2 * c + (c * c));
    fn->a1 = -2.0f * fn->a0;
    fn->a2 = fn->a0;
    fn->b1 = 2.0f * fn->a0 * ((c * c) - 1.0f);
    fn->b2 = fn->a0 * (1.0f - sqrt2 * c + (c * c));
}

//R5.00 Shelf Low Pass filter.
void MakoDist01AudioProcessor::Filter_Shelf_LP_Coeffs(float Gain_dB, float fc, float Slope, tp_filter* fn)
{
    //SLOPE Typically 1.0f. .25 - 1.5 are usable. .25 creates a tilt filter.
     
    //R5.00 RBJ style filter.
    //R5.00 Fc is not at 3dB, but at center of transition.
    float A = powf(10.0f, Gain_dB / 40.0f);
    float w0 = 2.0f * pi * fc * makoSampleRateInv;
    float cw = cosf(w0);
    float sw = sinf(w0);    
    float alpha = (sw / 2.0f) * sqrtf((A + 1.0f / A) * (1.0f / Slope - 1.0f) + 2.0f);
    float beta = 2.0f * sqrtf(A) * alpha;

    float b0, b1, b2, a0, a1, a2;

    //R5.00 Calculate coefficients.
    b0 = A * ((A + 1.0f) - (A - 1.0f) * cw + beta);
    b1 = 2.0 * A * ((A - 1.0f) - (A + 1.0f) * cw);
    b2 = A * ((A + 1.0f) - (A - 1.0f) * cw - beta);
    a0 = (A + 1.0f) + (A - 1.0f) * cw + beta;
    a1 = -2.0 * ((A - 1.0f) + (A + 1.0f) * cw);
    a2 = (A + 1.0f) + (A - 1.0f) * cw - beta;

    //R5.00 Normalize coefficients.
    fn->a0 = b0 / a0;
    fn->a1 = b1 / a0;
    fn->a2 = b2 / a0;
    fn->b1 = a1 / a0;
    fn->b2 = a2 / a0;

    //R5.00 Clear filter state.
    //fn->x1 = fn->x2 = 0.0;
    //fn->y1 = fn->y2 = 0.0;

    /*
    float th = 2.0 * pi * fc / makoSampleRate;
    float m = pow(10.0, Gain_dB / 20.0);
    float b = (1.0 + m) / 4.0;
    float d = b * tanf(th / 2.0);
    float g = (1.0 - d) / (1.0 + d);
    fn->a0 = (1.0 + g) / 2.0;
    fn->a1 = -((1.0 + g) / 2.0);
    fn->a2 = 0.0;
    fn->b1 = -g;
    fn->b2 = 0.0;
    fn->c0 = m - 1.0;
    fn->d0 = 1.0;
    */

}

//R5.00 Shelf High Pass filter. 
void MakoDist01AudioProcessor::Filter_Shelf_HP_Coeffs(float Gain_dB, float fc, float Slope, tp_filter* fn)
{
    //SLOPE Typically 1.0f. .25 - 1.5 are usable. .25 creates a tilt filter.

    //R5.00 RBJ style filter.
    //R5.00 Fc is not at 3dB, but at center of transition.
    float A = powf(10.0f, Gain_dB / 40.0f);
    float w0 = 2.0f * pi * fc * makoSampleRateInv;
    float cw = cosf(w0);
    float sw = sinf(w0);
    
    float alpha = (sw / 2.0f) * sqrtf((A + 1.0f / A) * (1.0f / Slope - 1.0f) + 2.0f);
    float beta = 2.0f * sqrtf(A) * alpha;

    float b0, b1, b2, a0, a1, a2;

    //R5.00 Calc coefficients.
    b0 = A * ((A + 1.0) + (A - 1.0) * cw + beta);
    b1 = -2.0 * A * ((A - 1.0) + (A + 1.0) * cw);
    b2 = A * ((A + 1.0) + (A - 1.0) * cw - beta);
    a0 = (A + 1.0) - (A - 1.0) * cw + beta;
    a1 = 2.0 * ((A - 1.0) - (A + 1.0) * cw);
    a2 = (A + 1.0) - (A - 1.0) * cw - beta;

    //R5.00 Normalize coefficients.
    fn->a0 = b0 / a0;
    fn->a1 = b1 / a0;
    fn->a2 = b2 / a0;
    fn->b1 = a1 / a0;
    fn->b2 = a2 / a0;

    //R5.00 Clear filter state.
    //fn->x1 = fn->x2 = 0.0;
    //fn->y1 = fn->y2 = 0.0;

     /*
    float th = 2.0 * pi * fc / makoSampleRate;
    float m = pow(10.0, Gain_dB / 20.0);
    float b = 4.0 / (1.0 + m);
    float d = b * tanf(th / 2.0);
    float g = (1.0 - d) / (1.0 + d);
    fn->a0 = (1.0 - g) / 2.0;
    fn->a1 = (1.0 - g) / 2.0;
    fn->a2 = 0.0;
    fn->b1 = -g;
    fn->b2 = 0.0;
    fn->c0 = m - 1.0;
    fn->d0 = 1.0;
    */
}

//R4.00 First Order High Pass.
void MakoDist01AudioProcessor::Filter_FO_HP_Coeffs(float fc, tp_filter* fn)
{
        float th = 2.0 * pi * fc * makoSampleRateInv;
        float g = cosf(th) / (1.0 + sinf(th));
        fn->a0 = (1.0 + g) / 2.0;
        fn->a1 = -((1.0 + g) / 2.0);
        fn->a2 = 0.0f;
        fn->b1 = -g;
        fn->b2 = 0.0f;
        fn->c0 = 0.0f;
        fn->d0 = 0.0f;
}

//R4.00 First Order Low Pass.
void MakoDist01AudioProcessor::Filter_FO_LP_Coeffs(float fc, tp_filter* fn)
{
    float th = 2.0 * pi * fc * makoSampleRateInv;
    float g = cosf(th) / (1.0 + sinf(th));
    fn->a0 = (1.0 - g) / 2.0;
    fn->a1 = (1.0 - g) / 2.0;
    fn->a2 = 0.0;
    fn->b1 = -g;
    fn->b2 = 0.0;
    fn->c0 = 0.0f;
    fn->d0 = 0.0f;
}

//R2.00 01 - MAKO OD
void MakoDist01AudioProcessor::Mako_PEDAL_01_Coeffs(int idx, int id)
{
    float AsymGain = 1.0f - *Setting[id + 6];
    if (AsymGain < .5f) AsymGain = .5f;

    //R5.00 Pre Calc Gain.
    makoPedal[idx].Var1[0] = *Setting[id + 6] * 30.0f;
    makoPedal[idx].Var1[1] = *Setting[id + 6] * 30.0f * AsymGain;
    makoPedal[idx].Var3[0] = *Setting[id + 3] * *Setting[id + 3] * .5f;

    Filter_BP_Coeffs((*Setting[id + 4] - .5f) * 12.0f, 120.0f, .707f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 12.0f, 2500.0f, .35f, &makoPedal[idx].Filter2);
    Filter_BP_Coeffs((*Setting[id + 7] - .5f) * 18.0f, 500.0f, .707f, &makoPedal[idx].Filter3);

}

//R2.00 02 - DISTORTY
void MakoDist01AudioProcessor::Mako_PEDAL_02_Coeffs(int idx, int id)
{
    //R5.00 4xOS Variables.
    Filter_LP_Coeffs_4xOS(10000.0f, &makoPedal[idx].Filter8);

    //R5.00 Normal Variables.
    makoPedal[idx].Var1[0] = (1.0f + (*Setting[id + 8] * *Setting[id + 8] * 500.0f));
    makoPedal[idx].Var3[0] = *Setting[id + 3] * *Setting[id + 3] * .25f;

    Filter_BP_Coeffs(*Setting[id + 5] * 30.0f, 600.0f + (*Setting[id + 4] * 800.0f), .1f + (*Setting[id + 6] * 2.9f), &makoPedal[idx].Filter1);
    Filter_LP_Coeffs(2000.0f + (*Setting[id + 7] * 5000.0f), &makoPedal[idx].Filter2);    
}

//R2.00 03 - SPACE FUZZ
void MakoDist01AudioProcessor::Mako_PEDAL_03_Coeffs(int idx, int id)
{
    //R5.00 PreCalc some values for speed.
    makoPedal[idx].Var1[0] = *Setting[id + 3] * .25f;              //R5.00 Volume.
    makoPedal[idx].Var1[1] = (1.0f + (*Setting[id + 6] * 250.0f)); //R5.00 Gain.
    makoPedal[idx].Var3[0] = 1.0f - *Setting[id + 9];              //R5.00 Ducking. 
    makoPedal[idx].Var3[1] = Release_500mS * * Setting[id + 9];    //R5.00 Ducking off/release time.
    makoPedal[idx].Var4[0] = 1.0f - *Setting[id + 2];              //R5.00 Fizz Mix value.
    makoPedal[idx].Var4[1] = (*Setting[id + 2] - .5f) * 2.0f;      //R5.00 Fizz Double math PreCalc. 
    makoPedal[idx].Var5[0] = 1.0f - *Setting[id + 8];              //R5.00 Clean Mix value.

    //R5.00 Filters. Bass Boost, Hi Cut.
    Filter_BP_Coeffs(*Setting[id + 6] * 30.0f, 80.0f + (*Setting[id + 4] * 400.0f), .7f, &makoPedal[idx].Filter1); 
    Filter_LP_Coeffs(500.0f + (*Setting[id + 5] * 7500.0f), &makoPedal[idx].Filter2);
}

//R2.00 04 - Chimera
void MakoDist01AudioProcessor::Mako_PEDAL_04_Coeffs(int idx, int id)
{    
    //R5.00 PreCalc some gain and filters.
    makoPedal[idx].Var1[0] = 1.0f + (*Setting[id + 5] * 6.0f); //R5.00 Low Gain. Was 25
    makoPedal[idx].Var2[0] = 1.0f + (*Setting[id + 7] * 6.0f); //R5.00 High Gain.
    makoPedal[idx].Var3[0] = *Setting[id + 3] * 2.0f; //R5.00 Volume.
    Filter_LP_Coeffs(100.0f + (*Setting[id + 4] * 500.0f), &makoPedal[idx].Filter1);
    Filter_HP_Coeffs(500.0f + (*Setting[id + 6] * 2000.0f), &makoPedal[idx].Filter2);
}

//R4.00 05 - Compressor
void MakoDist01AudioProcessor::Mako_PEDAL_05_Coeffs(int idx, int id)
{    
    makoPedal[idx].Var3[1] = 1.0f + (*Setting[id + 4] * 10.0f);                          //R5.00 Drive.
    makoPedal[idx].Var4[0] = *Setting[id + 7] * *Setting[id + 7] * *Setting[id + 7];     //R5.00 Threshold.
    makoPedal[idx].Var5[0] = (1.0f + (1.0f - *Setting[id + 5]) * 20.0f);                 //R5.00 Attack.
    makoPedal[idx].Var5[1] = (1.0f + (1.0f - *Setting[id + 6]) * 10.0f);                 //R5.00 Release.
    Filter_FO_LP_Coeffs(50.0f + (*Setting[id + 9] * 2000.0f), &makoPedal[idx].Filter1);
    Filter_FO_HP_Coeffs(50.0f + (*Setting[id + 10] * 5000.0f), &makoPedal[idx].Filter2);
}

//R2.00 06 - THE ZONE
void MakoDist01AudioProcessor::Mako_PEDAL_06_Coeffs(int idx, int id)
{
    //R5.00 4xOS Variables.
    Filter_LP_Coeffs_4xOS(10000.0f, &makoPedal[idx].Filter8);

    //R5.00 Calc the GAIN and FILTERS.
    makoPedal[idx].Var1[0] = 1.0f + (*Setting[id + 8] * *Setting[id + 8] * 100.0f);
    makoPedal[idx].Var3[0] = *Setting[id + 3] * *Setting[id + 3];

    Filter_BP_Coeffs(*Setting[id + 4] * 18.0f, 100.0f, .707f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 5] - .75f) * 18.0f, 700.0f, .35f, &makoPedal[idx].Filter2);
    Filter_BP_Coeffs(*Setting[id + 7] * 18.0f, 5000.0f, .35f, &makoPedal[idx].Filter3);
    Filter_BP_Coeffs(12.0f, 300.0f + (*Setting[id + 6] * 1000.0f), .5f, &makoPedal[idx].Filter4);
    Filter_FO_HP_Coeffs(300.0f + (*Setting[id + 8] * 200.0f), &makoPedal[idx].Filter5);
}

//R5.00 07 - Synth Drive
void MakoDist01AudioProcessor::Mako_PEDAL_07_Coeffs(int idx, int id)
{
    //R5.00 PreCalc Gain 1, Gain 2.
    makoPedal[idx].Var1[0] = (.25f + *Setting[id + 6]) * 8.0f;
    makoPedal[idx].Var1[1] = *Setting[id + 7] * *Setting[id + 7] * 50.0f;
    makoPedal[idx].Var3[0] = *Setting[id + 3] * 20.0f;

    //R5.00 Calc Filters.
    Filter_BP_Coeffs((*Setting[id + 4] - .5f) * 12.0f, 120.0f, .707f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 12.0f, 2400.0f, .35f, &makoPedal[idx].Filter2);
}

//R2.00 08 - Basic Fuzz
void MakoDist01AudioProcessor::Mako_PEDAL_08_Coeffs(int idx, int id)
{    
    //R5.00 PreCalc Clean mix values.
    makoPedal[idx].Var1[0] = 1.0f - *Setting[id + 6];
    makoPedal[idx].Var1[1] = *Setting[id + 6];

    //R5.00 Calc filters.
    Filter_BP_Coeffs(*Setting[id + 4] * 30.0f, 50.0f, .707f, &makoPedal[idx].Filter1); //R5.00 Bass Boost.
    Filter_LP_Coeffs(500.0f + (*Setting[id + 7] * 7000.0f), &makoPedal[idx].Filter2);  //R5.00 Fuzz High Cut.
}

//R2.00 09 - Dist EQ 1
void MakoDist01AudioProcessor::Mako_PEDAL_09_Coeffs(int idx, int id)
{
    //R5.00 4xOS Variables.
    Filter_LP_Coeffs_4xOS(10000.0f, &makoPedal[idx].Filter8);

    //R5.00 normal variables.
    makoPedal[idx].Var1[0] = 1.0f + (*Setting[id + 9] * *Setting[id + 9] * 100.0f);
    Filter_BP_Coeffs((*Setting[id + 4] - .5f) * 24.0f, 220.0f, .35f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 24.0f, 900.0f, .35f, &makoPedal[idx].Filter2);
    Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 24.0f, 1200.0f, .35f, &makoPedal[idx].Filter3);
    Filter_BP_Coeffs((*Setting[id + 7] - .5f) * 24.0f, 2200.0f, .35f, &makoPedal[idx].Filter4);
    Filter_LP_Coeffs(2000.0f + (*Setting[id + 8] * 10000.0f), &makoPedal[idx].Filter5);
}

//R5.00 10 - OVERDRIVE EQ 1
void MakoDist01AudioProcessor::Mako_PEDAL_10_Coeffs(int idx, int id)
{   
    //R5.00 Calc the GAIN and MIX values for this pedal.
    makoPedal[idx].Var1[0] = 1.0f + (*Setting[id + 9] * *Setting[id + 9] * 50.0f); 
    makoPedal[idx].Var2[0] = 1.0f - *Setting[id + 2];
    makoPedal[idx].Var3[0] = *Setting[id + 2];

    //R5.00 Calc the FILTERS for this pedal.
    Filter_BP_Coeffs((*Setting[id + 4] - .5f) * 24.0f, 150.0f, .707f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 24.0f, 400.0f, .5f, &makoPedal[idx].Filter2);
    Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 24.0f, 800.0f, .35f, &makoPedal[idx].Filter3);
    Filter_BP_Coeffs((*Setting[id + 7] - .5f) * 24.0f, 1200.0f, .35f, &makoPedal[idx].Filter4);
    Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 24.0f, 5000.0f, .25f, &makoPedal[idx].Filter5);
}

//R2.00 11 - BRIGHT COMP
void MakoDist01AudioProcessor::Mako_PEDAL_11_Coeffs(int idx, int id)
{
    //R5.00 PreCalc for speed.
    makoPedal[idx].Var4[0] = *Setting[id + 7] * *Setting[id + 7] * *Setting[id + 7]; //Threshold.
    makoPedal[idx].Var5[0] = Release_500mS * 11.0f; //Attack
    makoPedal[idx].Var5[1] = Release_500mS * 8.5f; //Release

    //R5.00 Create a high freq (Low cut) shelf filter.
    Filter_Shelf_LP_Coeffs(-6.0f, 500.0f, 1.0f, &makoPedal[idx].Filter1);
}

//R2.00 12 - HOWLER
void MakoDist01AudioProcessor::Mako_PEDAL_12_Coeffs(int idx, int id)
{
    makoPedal[idx].Var1[0] = 1.0f + (*Setting[id + 7] * *Setting[id + 7] * 100.0f);  //Gain
    makoPedal[idx].Var1[1] = 1000.0f * (*Setting[id + 8] * *Setting[id + 8]);        //Envelope Scaling.
    makoPedal[idx].Var3[0] = *Setting[id + 3] * *Setting[id + 3] * .25f;             //Volume
    makoPedal[idx].Var3[1] = *Setting[id + 8] * 3.0f;                                //Filter Q
    makoPedal[idx].Var4[0] = *Setting[id + 5] * 30.0f;                               //Filter Gain
    makoPedal[idx].Var4[1] = (*Setting[id + 4] * 800.0f);                            //Filter Freq  
    
    Filter_BP_Coeffs(*Setting[id + 5] * 30.0f, 500.0f + (*Setting[id + 4] * 1000.0f), .1f + (*Setting[id + 8] * 3.0f), &makoPedal[idx].Filter1);
    Filter_LP_Coeffs(2000.0f + (*Setting[id + 6] * 10000.0f), &makoPedal[idx].Filter2);
}

//R2.00 13 - Distorty 2
void MakoDist01AudioProcessor::Mako_PEDAL_13_Coeffs(int idx, int id)
{
    //R5.00 4xOS Variables.
    Filter_LP_Coeffs_4xOS(10000.0f, &makoPedal[idx].Filter8);

    //R5.00 Normal variables.
    makoPedal[idx].Var1[0] = (1.0f + (*Setting[id + 8] * *Setting[id + 8] * 500.0f));
    Filter_FO_HP_Coeffs(20.0f + (*Setting[id + 4] * 500.0f), &makoPedal[idx].Filter5);
    Filter_BP_Coeffs(*Setting[id + 6] * 30.0f, 500.0f + (*Setting[id + 5] * 1000.0f), .707f, &makoPedal[idx].Filter1);
    Filter_LP_Coeffs(2000.0f + (*Setting[id + 7] * 5000.0f), &makoPedal[idx].Filter2);
    Filter_LP_Coeffs(150.0f, &makoPedal[idx].Filter3);
    Filter_HP_Coeffs(1500.0f, &makoPedal[idx].Filter4);    
}

//R2.22 14 - Dist EQ 3
void MakoDist01AudioProcessor::Mako_PEDAL_14_Coeffs(int idx, int id)
{   
    //R5.00 4xOS Variables.
    Filter_LP_Coeffs_4xOS(10000.0f, &makoPedal[idx].Filter8);

    //R5.00 Normal variables.
    makoPedal[idx].Var1[0] = 1.0f + (*Setting[id + 8] * *Setting[id + 8] * 100.0f);
    Filter_HP_Coeffs(20.0f + (*Setting[id + 4] * 500.0f), &makoPedal[idx].Filter1);
    Filter_LP_Coeffs(2000.0f + (*Setting[id + 7] * 10000.0f), &makoPedal[idx].Filter2);
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 24.0f, 500.0f, .35f, &makoPedal[idx].Filter3);
    Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 24.0f, 1500.0f, .35f, &makoPedal[idx].Filter4);
}

//R5.00 Amp Enhancer - Thump and Air for Amp Sim.
void MakoDist01AudioProcessor::Mako_PEDAL_15_Coeffs(int idx, int id)
{
    //R5.00 PreCalc some gains and filters.
    makoPedal[idx].Var4[0] = 5.0f * *Setting[id + 3];  //R5.00 Volume.
    makoPedal[idx].Var1[0] = 5.0f * *Setting[id + 5];  //R5.00 Low Gain.
    makoPedal[idx].Var2[0] = 10.0f * *Setting[id + 7]; //R5.00 High Gain.
    makoPedal[idx].Var3[0] = 4.0f * *Setting[id + 8];  //R5.00 Power Gain.    
    Filter_LP_Coeffs(50.0f + (*Setting[id + 4] * 250.0f), &makoPedal[idx].Filter1);
    Filter_HP_Coeffs(500.0f + (*Setting[id + 7] * 2500.0f), &makoPedal[idx].Filter2);
}

//R5.00 Simple OD
void MakoDist01AudioProcessor::Mako_PEDAL_16_Coeffs(int idx, int id)
{
    //R5.00 PreCalc some gains and filters.
    makoPedal[idx].Var1[0] = 1.0f + (*Setting[id + 6] * 10.0f);
    makoPedal[idx].Var3[0] = *Setting[id + 3] * *Setting[id + 3] * .5f;
    Filter_BP_Coeffs(12.0f, 100.0f + (*Setting[id + 4] * 2900.0f), .1f + (*Setting[id + 5] * 1.25f), &makoPedal[idx].Filter1);
    Filter_BP_Coeffs(*Setting[id + 8] * 24.0f, 80.0f, .5f, &makoPedal[idx].Filter2);    
}

//R5.00 70s Crunch
void MakoDist01AudioProcessor::Mako_PEDAL_17_Coeffs(int idx, int id)
{
    //R5.00 4xOS Variables.    
    Filter_LP_Coeffs_4xOS(10000.0f, &makoPedal[idx].Filter8);

    //R5.00 Normal Pedal Variables.
    makoPedal[idx].Var1[0] = (*Setting[id + 8] * *Setting[id + 8] * 100.0f);

    Filter_HP_Coeffs(150.0f, &makoPedal[idx].Filter6);

    Filter_BP_Coeffs(12.0f, 800.0f, .35f, &makoPedal[idx].Filter7);
    
    Filter_BP_Coeffs((*Setting[id + 4] - .5f) * 30.0f, 220.0f, .707f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 24.0f, 600.0f, .5f, &makoPedal[idx].Filter2);
    Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 24.0f, 1500.0f, .35f, &makoPedal[idx].Filter3);
    Filter_BP_Coeffs((*Setting[id + 7] - .5f) * 24.0f, 3000.0f, .25f, &makoPedal[idx].Filter4);
    Filter_LP_Coeffs(2000.0f + (*Setting[id + 9] * 10000.0f), &makoPedal[idx].Filter5);  
}

//R5.00 BASS BRONZER.
void MakoDist01AudioProcessor::Mako_PEDAL_18_Coeffs(int idx, int id)
{
    Filter_BP_Coeffs(12.0f * *Setting[id + 5], 50.0f + (*Setting[id + 4] * 450.0f), .35f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs(12.0f * *Setting[id + 7], 500.0f + (*Setting[id + 6] * 3500.0f), .35f, &makoPedal[idx].Filter2);
    Filter_HP_Coeffs(20.0f, &makoPedal[idx].Filter3);
}

//R4.00 Thrasher.
void MakoDist01AudioProcessor::Mako_PEDAL_19_Coeffs(int idx, int id)
{   
    //R5.00 4xOS Variables.    
    Filter_LP_Coeffs_4xOS(10000.0f, &makoPedal[idx].Filter8);

    //R5.00 Normal Pedal Variables.
    makoPedal[idx].Var1[0] = 1.0f + (*Setting[id + 9] * *Setting[id + 9] * 50.0f);
    makoPedal[idx].Var3[0] = *Setting[id + 3] * *Setting[id + 3] * .15f;

    //R4.00 Simple OD
    Filter_BP_Coeffs(18.0f, 200.0f + (*Setting[id + 5] * 2000.0f), .1f + (*Setting[id + 6] * 1.3f), &makoPedal[idx].Filter1);
    Filter_LP_Coeffs(2000.0f + (*Setting[id + 8] * 5000.0f), &makoPedal[idx].Filter2);
    Filter_FO_HP_Coeffs(350.0f, &makoPedal[idx].Filter3);

    //R4.00 Mako OD    
    Filter_BP_Coeffs((*Setting[id + 4] - .5f) * 32.0f, 150.0f, .35f, &makoPedal[idx].Filter4);
    Filter_BP_Coeffs(24.0f, 800.0f + (*Setting[id + 7] * 1000.0f), .35f, &makoPedal[idx].Filter5);
}

//R2.21 Chimera+.
void MakoDist01AudioProcessor::Mako_PEDAL_20_Coeffs(int idx, int id)
{   
    //R5.00 PreCalc some gains and filters.
    makoPedal[idx].Var1[0] = (1.0f + (*Setting[id + 5] * 10.0f)); //R5.00 Low Gain.
    makoPedal[idx].Var2[0] = (1.0f + (*Setting[id + 9] * 10.0f)); //R5.00 High Gain.
    makoPedal[idx].Var3[0] = *Setting[id + 3] * 1.5f;             //R5.00 Volume.
    Filter_FO_LP_Coeffs(100.0f + (*Setting[id + 4] * 500.0f), &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 7] - .5f) * 12.0f, 200.0f + (*Setting[id + 6] * 100.0f), .35f, &makoPedal[idx].Filter2);
    Filter_FO_HP_Coeffs(500.0f + (*Setting[id + 8] * 2000.0f), &makoPedal[idx].Filter3);
}

//R5.00 Fangorn.
void MakoDist01AudioProcessor::Mako_PEDAL_21_Coeffs(int idx, int id)
{
    //R5.00 4xOS Variables.    
    Filter_LP_Coeffs_4xOS(10000.0f, &makoPedal[idx].Filter8);

    //R5.00 Normal Pedal Variables.
    makoPedal[idx].Var1[0] = 1.0f + (*Setting[id + 9] * *Setting[id + 9] * 500.0f);
    Filter_FO_HP_Coeffs(20.0f + (*Setting[id + 4] * 500.0f), &makoPedal[idx].Filter4); 
    Filter_BP_Coeffs(*Setting[id + 7] * 30.0f, 400.0f + (*Setting[id + 6] * 1000.0f), .707f, &makoPedal[idx].Filter1);        
    Filter_BP_Coeffs(*Setting[id + 5] * 12.0f, 120.0f, .707f, &makoPedal[idx].Filter2);
    Filter_BP_Coeffs(*Setting[id + 8] * 12.0f, 4000.0f, .707f, &makoPedal[idx].Filter3);
}

//R4.00 Speaker Sim.
void MakoDist01AudioProcessor::Mako_PEDAL_22_Coeffs(int idx, int id)
{
    //15, 6, 9, 5, 12
    Filter_HP_Coeffs(20.0f + (*Setting[id + 4] * 200.0f), &makoPedal[idx].Filter4);               //R4.00 Low Cut.
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 30.0f, 120.0f, .707f, &makoPedal[idx].Filter2);   //R5.00 Was 80Hz.
    Filter_BP_Coeffs((*Setting[id + 7] - .75f) * 36.0f, 200.0f + (*Setting[id + 6] * 1500.0f), .1f, &makoPedal[idx].Filter1);  //R4.00 Mid .35
    Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 30.0f, 2000.0f, .5f, &makoPedal[idx].Filter3);    //R5.00 High (Was 2200Hz).
    Filter_LP_Coeffs(2000.0f + (*Setting[id + 9] * 10000.0f), &makoPedal[idx].Filter5);           //R4.00 high Cut.    
}

//R4.00 Amplify Sim.
void MakoDist01AudioProcessor::Mako_PEDAL_23_Coeffs(int idx, int id)
{
    //R4.00 Setup basic EQ filters.
    Filter_FO_HP_Coeffs(20.0f + (*Setting[id + 5] * 980.0f), &makoPedal[idx].Filter6);            //R4.00 Low Cut.
        
    //R5.00 Calc the 4x Over Sampling filter.
    Filter_LP_Coeffs_4xOS(10000.0f, &makoPedal[idx].Filter8);

    //R4.00 Setup the amp voicing filters. 
    switch (int(*Setting[id + 4] * 10.0f))
    {
    default: //R4.00 BlackFace
        makoPedal[idx].Var4[0] = 10.0f;
        makoPedal[idx].Var2[0] = 1.0f;
        Filter_BP_Coeffs(24.0f, 3000.0f, 1.0f, &makoPedal[idx].Filter4);    //R4.00 Mid 1.
        Filter_BP_Coeffs(10.0f, 10000.0f, 1.414f, &makoPedal[idx].Filter5); //R4.00 Mid 2.
        Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 30.0f, 80.0f, .9f, &makoPedal[idx].Filter2);     //R4.00 Bass
        Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 36.0f, 200.0f + (*Setting[id + 7] * 1800.0f), .5f, &makoPedal[idx].Filter1);  //R4.00 Mid
        Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 30.0f, 5000.0f, .35f, &makoPedal[idx].Filter3);  //R4.00 High
        break;
    case 1: //R4.00 Mako Special
        makoPedal[idx].Var4[0] = 5.0f;
        makoPedal[idx].Var2[0] = 1.0f;
        Filter_BP_Coeffs(12.0f, 100.0f, .707f, &makoPedal[idx].Filter4);   //R4.00 Mid 1.
        Filter_BP_Coeffs(24.0f, 5000.0f, .707f, &makoPedal[idx].Filter5);  //R4.00 Mid 2.
        Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 30.0f, 80.0f, .9f, &makoPedal[idx].Filter2);      //R4.00 Bass
        Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 36.0f, 200.0f + (*Setting[id + 7] * 1800.0f), .9f, &makoPedal[idx].Filter1);  //R4.00 Mid
        Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 30.0f, 2500.0f, .707f, &makoPedal[idx].Filter3); //R4.00 High
        break;
    case 2: //R4.00 Div 13
        makoPedal[idx].Var4[0] = 20.0f;
        makoPedal[idx].Var2[0] = 1.0f;
        Filter_BP_Coeffs(30.0f, 5000.0f, 1.414f, &makoPedal[idx].Filter4);  //R4.00 Mid 1.
        Filter_BP_Coeffs(-6.0f, 10000.0f, 1.414f, &makoPedal[idx].Filter5); //R4.00 Mid 2.
        Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 30.0f, 80.0f, .9f, &makoPedal[idx].Filter2);      //R4.00 Bass
        Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 36.0f, 200.0f + (*Setting[id + 7] * 1800.0f), .5f, &makoPedal[idx].Filter1);  //R4.00 Mid
        Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 30.0f, 3000.0f, .707f, &makoPedal[idx].Filter3); //R4.00 High
        break;
    case 3: //R4.00 Dumb Ole 2
        makoPedal[idx].Var4[0] = 100.0f;
        makoPedal[idx].Var2[0] = .7f;
        Filter_BP_Coeffs(6.0f, 2000.0f, .35f, &makoPedal[idx].Filter4);  //R4.00 Mid 1.        
        Filter_LP_Coeffs(3000.0f, &makoPedal[idx].Filter5);              //R4.00 Mid 2.
        Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 30.0f, 80.0f, .9f, &makoPedal[idx].Filter2);      //R4.00 Bass
        Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 36.0f, 200.0f + (*Setting[id + 7] * 1800.0f), .5f, &makoPedal[idx].Filter1);  //R4.00 Mid
        Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 30.0f, 2000.0f, .35f, &makoPedal[idx].Filter3); //R4.00 High
        break;
    case 4: //R4.00 Rev Green
        makoPedal[idx].Var4[0] = 250.0f;
        makoPedal[idx].Var2[0] = .6f;
        Filter_BP_Coeffs(30.0f, 3000.0f, .707f, &makoPedal[idx].Filter4);   //R4.00 Mid 1.
        Filter_BP_Coeffs(-12.0f, 1500.0f, 1.414, &makoPedal[idx].Filter5);  //R4.00 Mid 2.
        Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 30.0f, 120.0f, 1.414f, &makoPedal[idx].Filter2); //R4.00 Bass
        Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 36.0f, 200.0f + (*Setting[id + 7] * 1800.0f), .707f, &makoPedal[idx].Filter1);  //R4.00 Mid
        Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 30.0f, 2200.0f, .35f, &makoPedal[idx].Filter3); //R4.00 High
        break;
    case 5: //R4.00 Solo 100
        makoPedal[idx].Var4[0] = 50.0f;
        makoPedal[idx].Var2[0] = .6f;
        Filter_BP_Coeffs(32.0f, 1000.0f, .6f, &makoPedal[idx].Filter4);    //R4.00 Mid 1.
        Filter_BP_Coeffs(-3.0f, 2500.0f, .707f, &makoPedal[idx].Filter5);  //R4.00 Mid 2.
        Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 30.0f, 80.0f, .9f, &makoPedal[idx].Filter2);      //R4.00 Bass
        Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 36.0f, 200.0f + (*Setting[id + 7] * 1800.0f), .35f, &makoPedal[idx].Filter1);  //R4.00 Mid
        Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 30.0f, 3200.0f, .707f, &makoPedal[idx].Filter3); //R4.00 High
        break;    
    case 6: //R4.00 Carve Legal
        makoPedal[idx].Var4[0] = 1000.0f;
        makoPedal[idx].Var2[0] = .65f;
        Filter_BP_Coeffs(12.0f, 800.0f, 1.414f, &makoPedal[idx].Filter4);    //R4.00 Mid 1.
        Filter_BP_Coeffs(-12.0f, 10000.0f, 1.414f, &makoPedal[idx].Filter5); //R4.00 Mid 2.
        Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 30.0f, 120.0f, .707f, &makoPedal[idx].Filter2);   //R4.00 Bass
        Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 36.0f, 200.0f + (*Setting[id + 7] * 1800.0f), .5f, &makoPedal[idx].Filter1);  //R4.00 Mid
        Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 30.0f, 3300.0f, .707f, &makoPedal[idx].Filter3); //R4.00 High
        break;
    case 7: //R4.00 Bogo Sheba
        makoPedal[idx].Var4[0] = 100.0f;
        makoPedal[idx].Var2[0] = .6f;
        Filter_BP_Coeffs(36.0f, 1200.0f, .5f, &makoPedal[idx].Filter4);   //R4.00 Mid 1.
        Filter_LP_Coeffs(4000.0f, &makoPedal[idx].Filter5);               //R4.00 Mid 2.
        Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 30.0f, 120.0f, .707f, &makoPedal[idx].Filter2);   //R4.00 Bass
        Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 36.0f, 200.0f + (*Setting[id + 7] * 1800.0f), .707f, &makoPedal[idx].Filter1);  //R4.00 Mid
        Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 30.0f, 3000.0f, .707f, &makoPedal[idx].Filter3); //R4.00 High
        break;    
    case 8: //R4.00 Crank Me
        makoPedal[idx].Var4[0] = 500.0f; 
        makoPedal[idx].Var2[0] = .6f;
        Filter_BP_Coeffs(18.0f, 600.0f, .5f, &makoPedal[idx].Filter4);
        Filter_BP_Coeffs(30.0f, 7500.0f, .35f, &makoPedal[idx].Filter5);
        Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 30.0f, 150.0f, .9f, &makoPedal[idx].Filter2);      //R4.00 Bass
        Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 36.0f, 200.0f + (*Setting[id + 7] * 1800.0f), .707f, &makoPedal[idx].Filter1);  //R4.00 Mid
        Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 36.0f, 3000.0f, .5f, &makoPedal[idx].Filter3); //R4.00 High
        break;    
    case 9: //R4.00 EVH Blue
        makoPedal[idx].Var4[0] = 500.0f;
        makoPedal[idx].Var2[0] = .6f;
        Filter_BP_Coeffs(30.0f, 1400.0f, .5f, &makoPedal[idx].Filter4);  //R4.00 Mid 1.
        Filter_LP_Coeffs(3000.0f, &makoPedal[idx].Filter5);              //R4.00 Mid 2.
        Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 30.0f, 120.0f, .9f, &makoPedal[idx].Filter2);      //R4.00 Bass
        Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 36.0f, 200.0f + (*Setting[id + 7] * 1800.0f), .707f, &makoPedal[idx].Filter1);  //R4.00 Mid
        Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 30.0f, 3000.0f, .707f, &makoPedal[idx].Filter3); //R4.00 High
        break;    
    }

    //R5.00 PreCalc Gain.
    makoPedal[idx].Var1[0] = (1.0f + (*Setting[id + 10] * *Setting[id + 10] * makoPedal[idx].Var4[0]));

}

//R4.00 6 Band EQ
void MakoDist01AudioProcessor::Mako_PEDAL_24_Coeffs(int idx, int id)
{    
    Filter_BP_Coeffs((*Setting[id + 4] - .5f) * 24.0f, 100.0f, .707f, &makoPedal[idx].Filter1);  //R4.00 Bass
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 24.0f, 400.0f, .707f, &makoPedal[idx].Filter2);  //R4.00 Low Mid
    Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 24.0f, 700.0f, .707f, &makoPedal[idx].Filter3);  //R4.00 Mid 1
    Filter_BP_Coeffs((*Setting[id + 7] - .5f) * 24.0f, 1200.0f, .707f, &makoPedal[idx].Filter4); //R4.00 Mid 2
    Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 24.0f, 1800.0f, .707f, &makoPedal[idx].Filter5); //R4.00 High
    Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 24.0f, 3600.0f, .707f, &makoPedal[idx].Filter6); //R4.00 Presence
}

//R4.00 5 Band EQ
void MakoDist01AudioProcessor::Mako_PEDAL_25_Coeffs(int idx, int id)
{
    //Filter_Shelf_LP_Coeffs((*Setting[id + 4] - .5f) * 24.0f, 250.0f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 4] - .5f) * 24.0f, 150.0f, .35f, &makoPedal[idx].Filter1);  //R4.00 Bass
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 24.0f, 500.0f, .35f, &makoPedal[idx].Filter2);  //R4.00 Low Mid
    Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 24.0f, 1000.0f, .35f, &makoPedal[idx].Filter3); //R4.00 Mid 1
    Filter_BP_Coeffs((*Setting[id + 7] - .5f) * 24.0f, 2000.0f, .35f, &makoPedal[idx].Filter4); //R4.00 Mid 2
    Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 24.0f, 4000.0f, .35f, &makoPedal[idx].Filter5); //R4.00 High
    //Filter_Shelf_HP_Coeffs((*Setting[id + 8] - .5f) * 24.0f, 1500.0f, &makoPedal[idx].Filter5);
}

//R4.00 Stereo EQ
void MakoDist01AudioProcessor::Mako_PEDAL_26_Coeffs(int idx, int id)
{
    Filter_BP_Coeffs((*Setting[id + 4] - .5f) * 24.0f, 150.0f, .35f, &makoPedal[idx].Filter1);   //R4.00 L Bass
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 24.0f, 500.0f, .35f, &makoPedal[idx].Filter2);   //R4.00 L Mid
    Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 24.0f, 1500.0f, .35f, &makoPedal[idx].Filter3);  //R4.00 L Treb
    
    Filter_BP_Coeffs((*Setting[id + 7] - .5f) * 24.0f, 150.0f, .35f, &makoPedal[idx].Filter4);   //R4.00 R Bass
    Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 24.0f, 500.0f, .35f, &makoPedal[idx].Filter5);   //R4.00 R Mid
    Filter_BP_Coeffs((*Setting[id + 9] - .5f) * 24.0f, 1500.0f, .35f, &makoPedal[idx].Filter6);  //R4.00 R Treb
   
    //R5.00 Setup Balance.
    if (*Setting[id + 10] < .5f)
    {
        makoPedal[idx].Var1[0] = 1.0f;  (.5f - *Setting[id + 10]);
        makoPedal[idx].Var1[1] = *Setting[id + 10] * 2.0f;
    }
    else
    {
        makoPedal[idx].Var1[0] = 1.0f - ((*Setting[id + 10] - .5f) * 2.0f);;
        makoPedal[idx].Var1[1] = 1.0f;
    }

}

//R4.00 PARA EQ
void MakoDist01AudioProcessor::Mako_PEDAL_27_Coeffs(int idx, int id)
{
    //R4.00 Bass, Mid, Treble
    Filter_BP_Coeffs((*Setting[id + 4] - .5f) * 24.0f, 150.0f, .35f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 24.0f, 200.0f + (*Setting[id + 6] * 2000.0f), .1f + (*Setting[id + 7] * 1.9f), &makoPedal[idx].Filter2); 
    Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 24.0f, 1000.0f + (*Setting[id + 9] * 5000.0f), .1f + (*Setting[id + 10] * 1.9f), &makoPedal[idx].Filter3);
}

//R4.00 TREBLE BOOST
void MakoDist01AudioProcessor::Mako_PEDAL_28_Coeffs(int idx, int id)
{   
    float tF = 500.0f + (*Setting[id + 5] * 10000.0f);
    Filter_Shelf_HP_Coeffs(*Setting[id + 4] * 24.0f, tF * .5f, 1.0f, &makoPedal[idx].Filter1);
}

//R4.00 GATES OF HELL
void MakoDist01AudioProcessor::Mako_PEDAL_29_Coeffs(int idx, int id)
{
    //R4.00 Precalc some LIMITs to speed up processing.
    makoPedal[idx].Var3[0] = *Setting[id + 5] * *Setting[id + 5] * *Setting[id + 5];
    makoPedal[idx].Var4[0] = *Setting[id + 6] * *Setting[id + 6] * *Setting[id + 6];    
}

//R5.00 BRONZER.
void MakoDist01AudioProcessor::Mako_PEDAL_30_Coeffs(int idx, int id)
{
    Filter_BP_Coeffs(12.0f * *Setting[id + 5], 50.0f + (*Setting[id + 4] * 450.0f), .35f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs(12.0f * *Setting[id + 7], 500.0f + (*Setting[id + 6] * 3500.0f), .35f, &makoPedal[idx].Filter2);
    Filter_HP_Coeffs(20.0f, &makoPedal[idx].Filter3);
}

//R5.00 SWELL ATTACK
void MakoDist01AudioProcessor::Mako_PEDAL_31_Coeffs(int idx, int id)
{

}

//R5.00 OVERDRIVE EQ 2
void MakoDist01AudioProcessor::Mako_PEDAL_32_Coeffs(int idx, int id)
{
    //R5.00 Calc the GAIN and MIX values for this pedal.
    makoPedal[idx].Var1[0] = 1.0f + (*Setting[id + 9] * *Setting[id + 9] * 50.0f);
    makoPedal[idx].Var2[0] = 1.0f - *Setting[id + 2];
    makoPedal[idx].Var3[0] = *Setting[id + 2];

    //R5.00 Calc the FILTERS for this pedal.
    Filter_BP_Coeffs((*Setting[id + 4] - .5f) * 24.0f, 80.0f, .707f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 24.0f, 200.0f, .707f, &makoPedal[idx].Filter2);
    Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 24.0f, 400.0f, .5f, &makoPedal[idx].Filter3);
    Filter_BP_Coeffs((*Setting[id + 7] - .5f) * 24.0f, 800.0f, .35f, &makoPedal[idx].Filter4);
    Filter_BP_Coeffs((*Setting[id + 8] - .5f) * 24.0f, 2400.0f, .25f, &makoPedal[idx].Filter5);
}

//R5.00 LAME DUCK
void MakoDist01AudioProcessor::Mako_PEDAL_33_Coeffs(int idx, int id)
{
    //R5.00 Reset our Amplitude tracker.
    makoPedal[idx].Var2[0] = 0.0f;
    makoPedal[idx].Var2[1] = 0.0f;
    
    //R5.00 PreCalc some variables and filters.
    makoPedal[idx].Var3[0] = *Setting[id + 6] * *Setting[id + 6] * .5f;
    makoPedal[idx].Var3[1] = Release_500mS * .1f;
    makoPedal[idx].Var4[0] = 20.0f * *Setting[id + 5] * *Setting[id + 5];
    makoPedal[idx].Var4[1] = 20.0f * *Setting[id + 4];
    Filter_BP_Coeffs(24.0f, 50.0f + (*Setting[id + 7] * 500.0f), 1.4f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs(24.0f, 700.0f + (*Setting[id + 8] * 1000.0f), 1.4f, &makoPedal[idx].Filter2);    
    Filter_FO_HP_Coeffs(500.0f, &makoPedal[idx].Filter3);
}

//R5.00 SHELF EQ
void MakoDist01AudioProcessor::Mako_PEDAL_34_Coeffs(int idx, int id)
{
    makoPedal[idx].Var3[0] = *Setting[id + 3] * *Setting[id + 3] * 2.0f;
    Filter_Shelf_LP_Coeffs((*Setting[id + 4] - .5f) * 24.0f, 20.0f + (*Setting[id + 5] * 500.0f), 1.0f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 6] - .5f) * 24.0f, 200.0f + (*Setting[id + 7] * 2000.0f), .707f, &makoPedal[idx].Filter2);
    Filter_Shelf_HP_Coeffs((*Setting[id + 8] - .5f) * 24.0f, 500.0f + (*Setting[id + 9] * 5000.0f), 1.0f, &makoPedal[idx].Filter3);
}

//R5.00 Tilted Amp
void MakoDist01AudioProcessor::Mako_PEDAL_35_Coeffs(int idx, int id)
{
    //R5.00 4xOS Variables.
    Filter_LP_Coeffs_4xOS(10000.0f, &makoPedal[idx].Filter8);

    //R5.00 PreCalc some variables and filters.
    makoPedal[idx].Var3[0] = *Setting[id + 3] * *Setting[id + 3] * 2.0f;          //Vol
    makoPedal[idx].Var3[1] = 1 + (*Setting[id + 8] * *Setting[id + 8] * 2000.0f); //Gain

    Filter_Shelf_LP_Coeffs(*Setting[id + 4] * -40.0f, 500.0f, .25f, &makoPedal[idx].Filter1);
    Filter_BP_Coeffs((*Setting[id + 5] - .5f) * 30.0f, 400.0f + (*Setting[id + 6] * 1000.0f), .5f - (*Setting[id + 6] * .25f), &makoPedal[idx].Filter2);
    Filter_FO_LP_Coeffs(500.0f + (*Setting[id + 7] * 10000.0f), &makoPedal[idx].Filter3);
    Filter_HP_Coeffs(20.0f + (*Setting[id + 9] * 280.0f), &makoPedal[idx].Filter4);
}

//R5.00 STEREO ENHANCER
void MakoDist01AudioProcessor::Mako_PEDAL_36_Coeffs(int idx, int id)
{
    
    makoPedal[idx].Var1[0] = 1 + (*Setting[id + 4] * *Setting[id + 4] * 10.0f); //Air
    makoPedal[idx].Var2[0] = 1 + (*Setting[id + 5] * *Setting[id + 5] * 10.0f); //Power
    makoPedal[idx].Var3[0] = *Setting[id + 3] * *Setting[id + 3];               //Vol   

    makoPedal[idx].Var1[1] = 1 + (*Setting[id + 7] * *Setting[id + 7] * 10.0f); //Air
    makoPedal[idx].Var2[1] = 1 + (*Setting[id + 8] * *Setting[id + 8] * 10.0f); //Power
    makoPedal[idx].Var3[1] = *Setting[id + 6] * *Setting[id + 6];               //Vol   

    Filter_HP_Coeffs(1500.0f, &makoPedal[idx].Filter1);
}

float MakoDist01AudioProcessor::Mako_PEDAL_Audio(float tSample, int channel, int idx)
{
    int id = PedalLUT[idx]; //R5.00 Convert the pedal position to the enum start value (ex: e_P1Mode).

    //R5.00 Process the audio and then check for clipping.
    Indicator[idx] = 0;
    float tS = (this->*fptr_Mako_Pedal_Audio[idx])(tSample, channel, idx, id);
    if (1.0f < abs(tS)) Indicator[idx] = 2;

    return tS;    
}

//R5.00 Empty pass thru function for unused pedal positions.
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_00(float tSample, int channel, int idx, int id)
{
    return tSample;
}


//R2.00 MAKO OD
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_01(float tSample, int channel, int idx, int id)
{
    //VAR1 0 = Gain
    float tS; 
    float tSClean;

    //R5.00 Apply mid boost/cut.
    tS = Filter_Calc_BiQuad(tSample, channel, &makoPedal[idx].Filter3);

    //R5.00 Store a mid adjusted version.
    tSClean = tS * 10.0f;

    //R5.00 Apply GAIN. Assymetry on Negative Half of waveform.
    if (0.0f < tS)
        tS = tanhf(tS * makoPedal[idx].Var1[0]);
    else
        tS = tanhf(tS * makoPedal[idx].Var1[1]);

    //R4.00 Apply HIGH BP filter. 
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    
    //R4.00 Apply LOW BP filter. 
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    //R5.00 Apply Mix.
    tS = (tS * (1.0f - *Setting[id + 2])) + (tSClean * *Setting[id + 2]);

    //Volume/Gain adjust.
    return tS *= makoPedal[idx].Var3[0];
}

//R2.00 DISTORTY
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_02(float tSample, int channel, int idx, int id)
{
    //VAR 1 = Gain.
    //VAR 3 = Volume. 
    //VAR 5 = Last Sample.
    //FIL 8 = OS Hi Cut.
    float tS = tSample;
    float Sample_Last;
    
    //R2.00 BP - Mid boost.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    Sample_Last = tS;

    //R5.00 Apply Drive.
    if (InputEQ_4xOS)
    {   
        //R5.00 4x Over Sampling.
        float tvDelta = (tS - makoPedal[idx].Var5[channel]) * .25f;        
        for (int SampX = 1; SampX < 5; SampX++)
        {
            //R5.00 Need to interpolate between the samples here!!!
            tS = makoPedal[idx].Var5[channel] + (tvDelta * SampX);

            //R5.00 Apply Hard clipping.
            tS = tS * makoPedal[idx].Var1[0];
            if (.9999f < tS) tS = .9999f;
            else if (tS < -.9999f) tS = -.9999f;

            //R5.00 4x Over Sampling filter.
            tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter8);
        }
        makoPedal[idx].Var5[channel] = Sample_Last;
    }
    else
    {
        tS = tS * makoPedal[idx].Var1[0];
        if (.9999f < tS)  tS = .9999f;
        else if (tS < -.9999f)  tS = -.9999f;
    }

    //R2.00 LP - Fizz filter.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    //R5.00 Volume/Gain adjust.
    return tS *= makoPedal[idx].Var3[0];
}

//R2.00 SPACE FUZZ
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_03(float tSample, int channel, int idx, int id)
{
    //R5.00 PEDAL VARIABLE LEGEND
    //sldKnob[id + 3].setTitle("Vol");
    //sldKnob[id + 4].setTitle("Bass (4)");
    //sldKnob[id + 5].setTitle("Hi Cut (5)");
    //sldKnob[id + 6].setTitle("Drive (6)");
    //sldKnob[id + 2].setTitle("Fuzz Mix");
    //sldKnob[id + 8].setTitle("Mid Voice (8)");
    //sldKnob[id + 9].setTitle("Fuzz Duck (9)");
    //makoPedal[idx].Var1[0] = Volume.
    //makoPedal[idx].Var1[1] = Gain.
    //makoPedal[idx].Var2[channel] = Peak Signal Tracking.
    //makoPedal[idx].Var3[0] = Ducking Calc piece.    
    //makoPedal[idx].Var3[1] = Ducking Release Calculation.
    //makoPedal[idx].Var4[0] = Mix PreCalc (1-Mix).
    float tS;
    float tSA = abs(tSample) * 10.0f;
    float tS2;
    float tDuck;
    float tFuzz;

    //R2.00 Store MAX input signal. 
    if (makoPedal[idx].Var2[channel] < tSA)
    {
        makoPedal[idx].Var2[channel] = tSA;
        if (1.0f < makoPedal[idx].Var2[channel]) makoPedal[idx].Var2[channel] = 1.0f;
    }
    else
    {
        makoPedal[idx].Var2[channel] -= makoPedal[idx].Var3[1];
        if (makoPedal[idx].Var2[channel] < 0.0f) makoPedal[idx].Var2[channel] = 0.0f;
    }
        
    //R5.00 BP - Bass boost.
    tS = Filter_Calc_BiQuad(tSample, channel, &makoPedal[idx].Filter1);

    //R5.00 Apply Drive and Clip.
    tS *= makoPedal[idx].Var1[1];
    if (.9999f < tS) tS = .9999f;
    else if (tS < -.9999f) tS = -.9999f;
    
    //R2.00 LP - Fizz filter.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);
    
    //R5.00 Wave Doubler - FUZZ
    tS2 = tS * tS;
    tFuzz = (tS * (1.0f - tS2)) + (tS2 * makoPedal[idx].Var4[1]);
    //tFuzz = tS * (1.0f - (tS * tS)) + (tS * tS) * ((*Setting[id + 2] - .5f) * 2.0f);

    //R5.00 Calc DUCKING factor.
    tDuck = ((1.0f - makoPedal[idx].Var2[channel]) * *Setting[id + 9]) + makoPedal[idx].Var3[0];

    //R5.00 Fizz Mix.
    tS = (tS * makoPedal[idx].Var4[0]) + (tFuzz * *Setting[id + 2] * tDuck) ;
    
    //R5.00 Clean Mix
    tS = (tS * makoPedal[idx].Var5[0]) + (tSample * *Setting[id + 8] * 10.0f);

    //R5.00 Apply Volume.
    return tS * makoPedal[idx].Var1[0];
}

//R2.00 CHIMERA
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_04(float tSample, int channel, int idx, int id)
{
    //Var1 = Low Gain.
    //Var2 = High Gain.
    //Var3 = Volume.
    //R2.00 Calc Low Pass filter.
    float tS1 = Filter_Calc_BiQuad(tSample, channel, &makoPedal[idx].Filter1);
    
    //R2.00 Apply Drive.
    tS1 = tanhf(tS1 * makoPedal[idx].Var1[0]); //Drive 1

    //R2.00 Calc High Pass filter.
    float tS2 = Filter_Calc_BiQuad(tSample, channel, &makoPedal[idx].Filter2);

    //R2.00 Apply Drive.
    tS2 = tanhf(tS2 * makoPedal[idx].Var2[0]); //Drive 2

    //R2.00 Volume/Gain adjust. Reduction only. Mix in clean signal (8).
    return ((tS1 + tS2) + (tSample * *Setting[id + 8])) * makoPedal[idx].Var3[0];
}

//R3.00 MAKO COMPRESSOR
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_05(float tSample, int channel, int idx, int id)
{
    //VAR1 C = Current Gain value
    //VAR2 C = New Gain Value
    //VAR3 1 = Drive Factor
    //VAR4 0 = Comp Threshold
    //VAR5 0 = Attack factor
    //VAR5 1 = Release factor
    //4 = Release
    //7 = Threshold
    //5 = Attack
    //6 = Drive
    //8 = Ratio
    //9 = High Pass Detection filter

    float tThresh = makoPedal[idx].Var4[0]; 
    float diff;
    float tSa;

    //R4.00 Put our detection siganl thru a High Pass. 
    tSa = tSample;
    if (*Setting[id + 9] < .999f) tSa = Filter_Calc_BiQuad(tSa, channel, &makoPedal[idx].Filter1);
    if (0.001f < *Setting[id + 12]) tSa = Filter_Calc_BiQuad(tSa, channel, &makoPedal[idx].Filter2);
    tSa = abs(tSa);

    //R1.00 If our signal is above the Threshold.
    if (tThresh < tSa)
    {
        //R5.00 Flag that we are triggered.
        Indicator[idx] = 1;

        //R1.00 Get Difference in Gain and Threshold.    
        diff = tSa - tThresh;

        //R3.00 Calc what our new gain reduction value should be.
        makoPedal[idx].Var2[channel] = (tThresh + (diff * *Setting[id + 8])) / tSa;

        //R3.00 Slowly modify our GAIN adjuster (Var1) to the new gain value (Var2). 
        if (makoPedal[idx].Var2[channel] < makoPedal[idx].Var1[channel])
        {
            //R1.00 To have a comp attack we need a 2nd var that we adjust up to the actual max. So the comp slowly begins working.
            makoPedal[idx].Var1[channel] -= Release_500mS * makoPedal[idx].Var5[0];
            if (makoPedal[idx].Var1[channel] < 0.0f) makoPedal[idx].Var1[channel] = 0.0f;
        }
        else
        {
            //R1.00 Reduce the Gain adjust back to 1.0f.
            makoPedal[idx].Var1[channel] += Release_500mS * makoPedal[idx].Var5[1];
            if (1.0f < makoPedal[idx].Var1[channel]) makoPedal[idx].Var1[channel] = 1.0f;
        }
    }
    else
    {
        //R5.00 Flag that we are NOT triggered.
        Indicator[idx] = 0;

        //R1.00 Signal is BELOW the threshold, reduce the Gain adjust back 1.0f.
        makoPedal[idx].Var1[channel] += Release_500mS * makoPedal[idx].Var5[1];
        if (1.0f < makoPedal[idx].Var1[channel]) makoPedal[idx].Var1[channel] = 1.0f;
    }

    //R2.09 Apply GAIN and DRIVE if needed.
    if (*Setting[id + 4] < .0001f)
        return *Setting[id + 3] * 4.0f * ((tSample * *Setting[id + 11]) + (tSample * makoPedal[idx].Var1[channel]));
    else
        return *Setting[id + 3] * 2.0f * ((tSample * *Setting[id + 11]) + (tanhf(tSample * makoPedal[idx].Var1[channel] * makoPedal[idx].Var3[1])));
    
}

//R4.00 The Zone
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_06(float tSample, int channel, int idx, int id)
{
    float tS;
    float tSmix;
    float Sample_Last;

    //R4.00 Low Cut filter. 
    tS = Filter_Calc_BiQuad(tSample, channel, &makoPedal[idx].Filter5);

    //R4.00 Get MIX value here to minimize phase issues.
    tSmix = tS;

    //R4.00 MID boost filter. 
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);

    //R5.00 Apply hard clipping.     
    Sample_Last = tS;
    if (InputEQ_4xOS)
    {
        //R5.00 4x Over Sampling.
        float tvDelta = (tS - makoPedal[idx].Var5[channel]) * .25f;
        for (int SampX = 1; SampX < 5; SampX++)
        {
            //R5.00 Need to interpolate between the samples here!!!
            tS = makoPedal[idx].Var5[channel] + (tvDelta * SampX);

            //R5.00 Apply Hard clipping.
            tS = tS * makoPedal[idx].Var1[0];
            if (.1f < tS) tS = .1f;
            else if (tS < -.1f) tS = -.1f;

            //R5.00 4x Over Sampling filter.
            tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter8);
        }
        makoPedal[idx].Var5[channel] = Sample_Last;
    }
    else
    {
        tS = tS * makoPedal[idx].Var1[0];
        if (.1f < tS)  tS = .1f;
        else if (tS < -.1f)  tS = -.1f;
    }

    //R5.00 Mix.    
    tS = (tS * (1.0f - *Setting[id + 2])) + (tSmix * *Setting[id + 2]);

    //R4.00 Post EQ Filter
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1); //R4.00 Low
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2); //R4.00 Mid
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3); //R4.00 High
    
    //R4.00 Set Volume.
    return tS * makoPedal[idx].Var3[0];
}

//R2.00 SYNTH DRIVE
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_07(float tSample, int channel, int idx, int id)
{
    //VAR 1 0 - Gain
    //VAR 1 1 - Effect gain.
    float tS;
    float tSmix;

    //R4.00 Calc Lo BP filter. 
    tS = Filter_Calc_BiQuad(tSample, channel, &makoPedal[idx].Filter1);
    tSmix = tS;

    //R5.00 Apply gain. 
    tS = tanhf(tS * makoPedal[idx].Var1[0]) * *Setting[id + 6];

    //R5.00 Convert tS to SIN version and scale for better MIX.
    tS = .01f * sinf(tS * makoPedal[idx].Var1[1]);

    //R5.00 Mix in some clean signal.
    tS = tS + (tSmix * *Setting[id + 8]);

    //R2.00 Calc Hi BP filter. 
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    //Volume/Gain adjust. Reduction only.
    tS *= makoPedal[idx].Var3[0];

    return tS;
}

//R2.00 BASIC FUZZ
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_08(float tSample, int channel, int idx, int id)
{
    float tS = tSample;
   
    //R5.00 Bass boost.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);

    //R5.00 Gain and Clipping.
    tS = tS * *Setting[id + 5] * 100.0f;
    if (.1f < tS) tS = .1f;
    else if (tS < -.1f) tS = -.1f;

    //R5.00 High Cut
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    //R5.00 Clean Mix
    tS = (tS * makoPedal[idx].Var1[0]) + (tSample * makoPedal[idx].Var1[1]);

    //R5.00 Volume.
    return tS * *Setting[id + 3] * 2.0f;
}

//R2.00 Dist EQ 1
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_09(float tSample, int channel, int idx, int id)
{
    //VAR 1 - Gain.
    //VAR 5 - Last Sample.
    //FIL 8 - 4xOS filter.
    float tS = tSample;
    float Sample_Last;    
    
    //R2.00 BP - Mid boost.
    if (*Setting[id + 4] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    if (*Setting[id + 5] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);
    if (*Setting[id + 6] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);
    if (*Setting[id + 7] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);

    //R5.00 Apply Drive.
    Sample_Last = tS;
    if (InputEQ_4xOS)
    {
        //R5.00 4x Over Sampling.
        float tvDelta = (tS - makoPedal[idx].Var5[channel]) * .25f;
        for (int SampX = 1; SampX < 5; SampX++)
        {
            //R5.00 Need to interpolate between the samples here!!!
            tS = makoPedal[idx].Var5[channel] + (tvDelta * SampX);

            //R5.00 Apply Hard clipping.
            tS = tS * makoPedal[idx].Var1[0];
            if (.9999f < tS) tS = .9999f;
            else if (tS < -.9999f) tS = -.9999f;

            //R5.00 4x Over Sampling filter.
            tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter8);
        }
        makoPedal[idx].Var5[channel] = Sample_Last;
    }
    else
    {
        tS = tS * makoPedal[idx].Var1[0];
        if (.9999f < tS)  tS = .9999f;
        else if (tS < -.9999f)  tS = -.9999f;
    }

    //R2.00 LP - Fizz filter.
    if (*Setting[id + 8] < 1.0f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5);

    //Volume/Gain adjust. Reduction only.
    return tS * *Setting[id + 3];
}

//R2.00 OVERDRIVE EQ 1
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_10(float tSample, int channel, int idx, int id)
{   
    //Var1 = Gain
    //Var2 = Mix inverted
    //Var3 = Mix
    float tS = tSample;
    
    //R2.15 Store undistorted copy for MIX later.
    float tSMix = tS;

    //R5.00 Apply EQ.
    if (*Setting[id + 4] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    if (*Setting[id + 5] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);
    if (*Setting[id + 6] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);
    if (*Setting[id + 7] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);
    if (*Setting[id + 8] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5);
    
    //R5.00 Apply Gain.
    tS = tanhf(tS * makoPedal[idx].Var1[0]);

    //R2.00 Apply Clean to OD blend.
    tS = (makoPedal[idx].Var2[0] * tS) + (makoPedal[idx].Var3[0] * tSMix);

    //Volume/Gain adjust. Reduction only.
    return tS * *Setting[id + 3];
}

//R5.00 BRIGHT COMP
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_11(float tSample, int channel, int idx, int id)
{
    //VAR1 C = Curr Gain
    //VAR2 C = Set Gain
    //Var4 0 = Threshold
    //VAR5 0 = Attack Time Calc.
    //VAR5 1 = Release Time Calc
    //4 = Release
    //7 = Threshold
    //5 = Attack
    //6 = Drive
    //8 = Ratio
    //9 = High Pass Detection filter
    float tS = tSample;
    float tThresh = makoPedal[idx].Var4[0]; // *Setting[id + 7] * *Setting[id + 7] * *Setting[id + 7];
    float diff;
    
    //R4.00 Put our detection siganl thru a High Pass. 
    float tSa = abs(tSample);
    
    //R1.00 If our signal is above the Threshold.
    if (tThresh < tSa)
    {
        //R5.00 Flag that we are triggered.
        Indicator[idx] = 1;

        //R1.00 Get Difference in Gain and Threshold.    
        diff = tSa - tThresh;

        //R3.00 Calc what our new gain reduction value should be.
        //makoPedal[idx].Var2[channel] = (tThresh + (diff * *Setting[id + 8])) / tSa;
        makoPedal[idx].Var2[channel] = (tThresh + (diff * .3f)) / tSa;

        //R3.00 Slowly modify our GAIN adjuster (Var1) to the new gain value (Var2). 
        if (makoPedal[idx].Var2[channel] < makoPedal[idx].Var1[channel])
        {
            //R1.00 To have a comp attack we need a 2nd var that we adjust up to the actual max. So the comp slowly begins working.
            //makoPedal[idx].Var1[channel] -= (Release_500mS * (1.0f + (1.0f - *Setting[id + 5]) * 20.0f));
            makoPedal[idx].Var1[channel] -= makoPedal[idx].Var5[0];
            if (makoPedal[idx].Var1[channel] < 0.0f) makoPedal[idx].Var1[channel] = 0.0f;
        }
        else
        {
            //R1.00 Reduce the Gain adjust back to 1.0f.
            //makoPedal[idx].Var1[channel] += (Release_500mS * (1.0f + (1.0f - *Setting[id + 6]) * 10.0f));
            makoPedal[idx].Var1[channel] += makoPedal[idx].Var5[1];
            if (1.0f < makoPedal[idx].Var1[channel]) makoPedal[idx].Var1[channel] = 1.0f;
        }
    }
    else
    {
        //R5.00 Flag that we are NOT triggered.
        Indicator[idx] = 0;

        //R1.00 Signal is BELOW the threshold, reduce the Gain adjust back 1.0f.
        makoPedal[idx].Var1[channel] += makoPedal[idx].Var5[1];
        if (1.0f < makoPedal[idx].Var1[channel]) makoPedal[idx].Var1[channel] = 1.0f;
    }

    //R5.00 Apply compression to our sample.
    tS = tS * makoPedal[idx].Var1[channel];

    //R5.00 Mix with a BRIGHT sample.
    if (0.0f < *Setting[id + 8])
    {
        //R4.00 Apply treble boost.
        float tS_Bright = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);

        //R5.00 Apply Bright Mix.
        float Rat = (1.0f - *Setting[id + 8]) * makoPedal[idx].Var1[channel];
        tS = (tS * Rat) + (tS_Bright * (1.0f - Rat));
    }

    //R5.00 Apply Mix and Volume.
    return (tSample * *Setting[id + 11]) + (tS * (*Setting[id + 3] * 4.0f));    
}


//R2.00 Howler
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_12(float tSample, int channel, int idx, int id)
{
    //VAR1 0 = Gain
    //VAR1 1 = Envelope Scaling. 
    //VAR2 C = Average
    //VAR3 0 = Volume
    //VAR3 1 = Filt1 Q
    //VAR4 0 = Filt1 Gain
    //VAR4 1 = Filt1 Freq
    //VAR5 C = Last Sample
    float tS = tSample;
    float Sample_Last;
    
    //R1.00 Track our Input Signal Average (Absolute vals). Can use the INPUT version. Using our own in case we have compression etc before this pedal.
    makoPedal[idx].Var2[channel] = (makoPedal[idx].Var2[channel] * RATI20ms) + (abs(tSample) * RAT20ms); //R4.00 Was .995 and .005

    //R2.00 Envelope Filter.
    float tFAC = makoPedal[idx].Var2[channel] * makoPedal[idx].Var1[1];
    if (.90f < tFAC) tFAC = .90f;

    //R2.00 Adjust filters. 
    float tAdj = .1f + tFAC;
    Filter_BP_Coeffs(makoPedal[idx].Var4[0] * tAdj, 600.0f + (makoPedal[idx].Var4[1] * tAdj), .25f + (makoPedal[idx].Var3[1] * tAdj), &makoPedal[idx].Filter1);

    //R2.00 BP - Mid boost.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);

    //R5.00 Apply Drive.
    Sample_Last = tS;
    if (InputEQ_4xOS)
    {
        //R5.00 4x Over Sampling.
        float tvDelta = (tS - makoPedal[idx].Var5[channel]) * .25f;
        for (int SampX = 1; SampX < 5; SampX++)
        {
            //R5.00 Need to interpolate between the samples here!!!
            tS = makoPedal[idx].Var5[channel] + (tvDelta * SampX);

            //R5.00 Apply Hard clipping.
            tS = tS * makoPedal[idx].Var1[0];
            if (.9999f < tS) tS = .9999f;
            else if (tS < -.9999f) tS = -.9999f;

            //R5.00 4x Over Sampling filter.
            tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter8);
        }
        makoPedal[idx].Var5[channel] = Sample_Last;
    }
    else
    {
        tS = tS * makoPedal[idx].Var1[0];
        if (.9999f < tS)  tS = .9999f;
        else if (tS < -.9999f)  tS = -.9999f;
    }


    //R2.00 LP - Fizz filter.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    //R2.22 Volume/Gain adjust. Reduction only.
    return tS * makoPedal[idx].Var3[0];

}

//R2.00 Distorty 2
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_13(float tSample, int channel, int idx, int id)
{
    //VAR 1 = Gain.
    //VAR 5 = Last Sample.
    //FIL 8 = OS Hi Cut.
    float tS = tSample;
    float Sample_Last;

    //DISTORTY SECTION
    //R4.00 BP - Low Cut and then Mid boost.
    if (0.0f < *Setting[id + 4]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    
    //R5.00 Apply Drive.
    Sample_Last = tS;
    if (InputEQ_4xOS)
    {
        //R5.00 4x Over Sampling.
        float tvDelta = (tS - makoPedal[idx].Var5[channel]) * .25f;
        for (int SampX = 1; SampX < 5; SampX++)
        {
            //R5.00 Need to interpolate between the samples here!!!
            tS = makoPedal[idx].Var5[channel] + (tvDelta * SampX);

            //R5.00 Apply Hard clipping.
            tS = tS * makoPedal[idx].Var1[0];
            if (.9999f < tS) tS = .9999f;
            else if (tS < -.9999f) tS = -.9999f;

            //R5.00 4x Over Sampling filter.
            tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter8);
        }
        makoPedal[idx].Var5[channel] = Sample_Last;
    }
    else
    {
        tS = tS * makoPedal[idx].Var1[0];
        if (.9999f < tS)  tS = .9999f;
        else if (tS < -.9999f)  tS = -.9999f;
    }
    
    //R2.00 LP - Fizz filter and GAIN.
    tS = .05f * Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    //CHIMERA SECTION
    //R2.00 Calc Low Pass filter.
    float tS1 = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);

    //R2.00 Apply Drive.
    tS1 = tanhf(tS1 * 7.0f);

    //R2.00 Calc High Pass filter.
    float tS2 = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);

    //R2.00 Apply Drive.
    tS2 = tanhf(tS2 * 10.0f);

    //R2.00 Volume/Gain adjust. Reduction only.
    return (tS1 + tS2) * *Setting[id + 3];

}

//R2.00 Dist EQ 3
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_14(float tSample, int channel, int idx, int id)
{
    //VAR 1 = Gain.
    //VAR 5 = Last Sample.
    //FIL 8 = 4xOS filter.
    float tS = tSample;
    float Sample_Last;
    
    //R2.22 Apply Lo Cut, Mid, High filters.
    if (0.0f < *Setting[id + 4]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1); //R2.22 Low Cut - High Pass.
    if (*Setting[id + 5] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3); //R2.22 Mid
    if (*Setting[id + 6] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4); //R2.22 High
    
    //R5.00 Copy for clean mix.
    float tS2 = tS;

     //R5.00 Apply Drive.
    Sample_Last = tS;
    if (InputEQ_4xOS)
    {
        //R5.00 4x Over Sampling.
        float tvDelta = (tS - makoPedal[idx].Var5[channel]) * .25f;
        for (int SampX = 1; SampX < 5; SampX++)
        {
            //R5.00 Need to interpolate between the samples here!!!
            tS = makoPedal[idx].Var5[channel] + (tvDelta * SampX);

            //R5.00 Apply Hard clipping.
            tS = tS * makoPedal[idx].Var1[0];
            if (.9999f < tS) tS = .9999f;
            else if (tS < -.9999f) tS = -.9999f;

            //R5.00 4x Over Sampling filter.
            tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter8);
        }
        makoPedal[idx].Var5[channel] = Sample_Last;
    }
    else
    {
        tS = tS * makoPedal[idx].Var1[0];
        if (.9999f < tS)  tS = .9999f;
        else if (tS < -.9999f)  tS = -.9999f;
    }

    //R2.22 High Cut - Low Pass.
    if (*Setting[id + 7] < 1.0f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    //R2.00 Apply Clean to OD blend.
    tS = (*Setting[id + 2] * tS2) + ((1.0f - *Setting[id + 2]) * tS);

    //R2.22 Volume/Gain adjust. Reduction only.
    return tS * *Setting[id + 3];
}

//R5.00 AMP ENHANCER - Thump, Air and Power.
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_15(float tSample, int channel, int idx, int id)
{
    //Var1 = Gain for Low.
    //Var2 = Gain for High.
    //Var3 = Gain for Power.
    //R5.00 ENHANCER - Recreate the Thump and Air amp effects.
    float tS = tSample;

    //R5.00 THUMP Low Pass filter. 
    float tS1 = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);

    //R5.00 Apply 1 Drive.
    tS1 = tanhf(tS1 * makoPedal[idx].Var1[0]);

    //R5.00 AIR High Pass filter.
    float tS2 = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    //R5.00 Apply 2 Drive.
    tS2 = tanhf(tS2 * makoPedal[idx].Var2[0]);

    //R5.00 Apply Power.
    tS = tanhf(tS * makoPedal[idx].Var3[0]);

    //R5.00 Combine the samples and apply gain.
    return (tS + tS1 + tS2) * makoPedal[idx].Var4[0];
}

//R2.10 SIMPLE OD.
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_16(float tSample, int channel, int idx, int id)
{    
    //R5.00 PreCalc in coeffs.
    //R5.00 Var1 = Gain.
    //R5.00 Var2 = Max Input Signal.
    //R5.00 Var3 = Volume
    float tS2 = 0.0f;    
    float tS = tSample;
    float tSA;
    
    //R2.00 Voice 1 filter. Lo Cut then BP.
    //tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    tSA = abs(tS);

    //R5.00 Apply DRIVE.    
    tS = tanhf(tS * makoPedal[idx].Var1[0]);

    //R5.00 Apply SING / DUCKING to rounded off clip mode.
    if (*Setting[id + 7])
    {
        //R2.00 Store MAX input signal. 
        if (makoPedal[idx].Var2[channel] < tSA)
        {
            makoPedal[idx].Var2[channel] = tSA;
            if (1.0f < makoPedal[idx].Var2[channel]) makoPedal[idx].Var2[channel] = 1.0f;
        }
        else
        {
            makoPedal[idx].Var2[channel] -= Release_300mS; 
            if (makoPedal[idx].Var2[channel] < 0.0f) makoPedal[idx].Var2[channel] = 0.0f;
        }

        //R5.00 Calc DUCKING factor.
        float tDuck = 1.0f - makoPedal[idx].Var2[channel];        

        //R5.00 Calc rounded off gain curve. 0 - .25 max.
        tSA = tSA * makoPedal[idx].Var1[0];
        if (.5f < tSA)
            tSA = .25f;
        else
            tSA = tSA - (tSA * tSA);
        if (tS < 0.0f) tSA = -tSA;
    
        tS = tS + (tSA * (tDuck * tDuck) * *Setting[id + 7]);
    }

    //R5.00 Bass Boost
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    return tS * makoPedal[idx].Var3[0];
}

//R2.15 70s Crunch
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_17(float tSample, int channel, int idx, int id)
{
    //Var 1 = Gain.
    //Var 5 = Last Sample.
    //Fil 8 = 4xOS filter.
    float tS = tSample;
    float tS2;
    float Sample_Last;

    //R2.15 HP - Low Cut.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter6);

    //R2.15 BP - Mid boost.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter7);
    tS2 = tS;

    //R5.00 Apply Drive.
    Sample_Last = tS;
    if (InputEQ_4xOS)
    {
        //R5.00 4x Over Sampling.
        float tvDelta = (tS - makoPedal[idx].Var5[channel]) * .25f;
        for (int SampX = 1; SampX < 5; SampX++)
        {
            //R5.00 Need to interpolate between the samples here!!!
            tS = makoPedal[idx].Var5[channel] + (tvDelta * SampX);

            //R5.00 Apply Hard clipping.
            tS = tS * makoPedal[idx].Var1[0];
            if (.1f < tS) tS = .1f;
            else if (tS < -.1f) tS = -.1f;

            //R5.00 4x Over Sampling filter.
            tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter8);
        }
        makoPedal[idx].Var5[channel] = Sample_Last;
    }
    else
    {
        tS = tS * makoPedal[idx].Var1[0];
        if (.1f < tS)  tS = .1f;
        else if (tS < -.1f)  tS = -.1f;
    }

    //R2.15 MIX Dist + Clean.
    tS = (*Setting[id + 2] * tS2) + (tS);

    //R2.22 EQ.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);

    //R2.15 LP - Fizz filter.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5);

    //R2.15 Volume/Gain adjust. Reduction only.
    tS *= *Setting[id + 3];

    return tS;
}

//R5.00 BASS BRONZER
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_18(float tSample, int channel, int idx, int id)
{
    float tS = tSample;

    //R5.00 Apply Squared Rectification.
    tS *= tS;

    //R5.00 Apply High Pass filter to remove any DC OFFSETs.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);

    //R5.00 Add the clean signal.
    tS = tS + (tSample * *Setting[id + 2]);

    //R5.00 Apply EQ.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    return  5.0f * *Setting[id + 3] * tS;    
}


//R4.00 19 Thrasher
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_19(float tSample, int channel, int idx, int id)
{
    //Var1 0 = Gain.
    //VAR3 0 = Volume 
    //Var5 C = Last Sample.
    //Filter 8 = 4xOS Hi Cut.
    float tS;
    float tSmix;
    float Sample_Last;

    //***********************************************
    //R4.00 S I M P L E   O D
    //***********************************************
    //R4.00 Voice 1 filter. Lo Cut.
    tS = Filter_Calc_BiQuad(tSample, channel, &makoPedal[idx].Filter3);

    //R4.00 get clean signal to mix. Grab after HP for phase alignment.
    tSmix = tS;

    //R4.00 Apply MID boost.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);       
    
    //***********************************************
    //R4.00 M A K O   O D
    //***********************************************
    //R4.00 Calc Hi BP filter. 
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5);

    //R5.00 Apply hard clipping.     
    Sample_Last = tS;
    if (InputEQ_4xOS)
    {
        //R5.00 4x Over Sampling.
        float tvDelta = (tS - makoPedal[idx].Var5[channel]) * .25f;
        for (int SampX = 1; SampX < 5; SampX++)
        {
            //R5.00 Need to interpolate between the samples here!!!
            tS = makoPedal[idx].Var5[channel] + (tvDelta * SampX);

            //R5.00 Apply Hard clipping.
            tS = tS * makoPedal[idx].Var1[0];
            if (.5f < tS) tS = .5f;
            else if (tS < -.5f) tS = -.5f;

            //R5.00 4x Over Sampling filter.
            tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter8);
        }
        makoPedal[idx].Var5[channel] = Sample_Last;
    }
    else
    {
        tS = tS * makoPedal[idx].Var1[0];
        if (.5f < tS)  tS = .5f;
        else if (tS < -.5f)  tS = -.5f;
    }

    //R4.00 Calc Lo BP filter. 
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);

    //R4.00 Low Pass.
    if (*Setting[id + 8] < .999f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    //R4.00 Mix
    tS = tS + (tSmix * *Setting[id + 2] * 5.0f);

    return tS * makoPedal[idx].Var3[0];
}


//R5.00 Chimera+.
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_20(float tSample, int channel, int idx, int id)
{
    float tS = Filter_Calc_BiQuad(tSample, channel, &makoPedal[idx].Filter2);

    //R2.00 Calc Low Pass filter.
    float tS1 = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);

    //R5.00 Apply Drive.
    tS1 = tanhf(tS1 * makoPedal[idx].Var1[0]);

    //R2.22 Calc High Pass filter.
    float tS3 = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);

    //R5.00 Apply Drive.
    tS3 = tanhf(tS3 * makoPedal[idx].Var2[0]);

    //R5.00 Volume/Gain adjust.
    return (tS1 + tS3) * makoPedal[idx].Var3[0];
}

//R4.00 FANGORN
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_21(float tSample, int channel, int idx, int id)
{
    float tS = tSample;
    float Sample_Last;

    //R4.00 LOW CUT.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);

    //R4.00 MID BOOST.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
           
    //R5.00 Apply Drive.
    Sample_Last = tS;
    if (InputEQ_4xOS)
    {
        //R5.00 4x Over Sampling.
        float tvDelta = (tS - makoPedal[idx].Var5[channel]) * .25f;
        for (int SampX = 1; SampX < 5; SampX++)
        {
            //R5.00 Need to interpolate between the samples here!!!
            tS = makoPedal[idx].Var5[channel] + (tvDelta * SampX);

            //R5.00 Apply Hard clipping.
            tS = tS * makoPedal[idx].Var1[0];
            if (.9999f < tS) tS = .9999f;
            else if (tS < -.9999f) tS = -.9999f;

            //R5.00 4x Over Sampling filter.
            tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter8);
        }
        makoPedal[idx].Var5[channel] = Sample_Last;
    }
    else
    {
        tS = tS * makoPedal[idx].Var1[0];
        if (.9999f < tS)  tS = .9999f;
        else if (tS < -.9999f)  tS = -.9999f;
    }

    //R4.00 BASS and TREBLE.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);

    //Volume/Gain adjust. Reduction only.
    return tS * *Setting[id + 3] * .1f;    
}

//R4.00 SPEAKER SIM
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_22(float tSample, int channel, int idx, int id)
{
    float tS = tSample;

    //R5.00 Apply EQ. 
    if (.001f < *Setting[id + 4]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);  //R4.00 Low Cut.
    if (*Setting[id + 9] < .999f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5);  //R4.00 High Cut.
    if (*Setting[id + 5] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);   //R4.00 Bass.
    if (*Setting[id + 7] != .75f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);  //R4.00 Mid
    if (*Setting[id + 8] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);   //R4.00 High

    //R4.00 Apply Drive.
    if (0.0f < *Setting[id + 10]) tS = tanhf(tS * (1.0f + (*Setting[id + 10] * 10.0f)));

    //if (*Setting[id + 9] < .999f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5);  //R4.00 High Cut.

    //Volume/Gain adjust. Reduction only.
    return tS * *Setting[id + 3] * 4.0f;
}

//R4.00 23 Amp Sim
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_23(float tSample, int channel, int idx, int id)
{
    float V;
    float V2;    
    float tvDelta;

    //makoPedal[idx].Var1[0] //R4.00 GAIN 1 - 5000
    //makoPedal[idx].Var2[0] //R4.00 VOLUME OFFSET .5 - 1.0
    //makoPedal[idx].Var3[0] //R4.00 LOW PASS buffer sample.           
    //makoPedal[idx].Var4[0] //R5.00 MAX GAIN for this amp.
    //makoPedal[idx].Var5[0] //R5.00 LAST SAMPLE for 4x OS code.

    //R4.00 Apply Low Pass filter (Var3).
    float tS = (tSample * .2f) + (makoPedal[idx].Var3[channel] * .8f);
    makoPedal[idx].Var3[channel] = tS;

    //R4.00 These form the Amplifier Voice.
    if (0.0f < *Setting[id + 5]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter6);  //R4.00 Low Cut.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);  //R4.00 Mid 1.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5);  //R4.00 Mid 2.

    //R4.00 These adjust the Amplifier Voice.
    if (0.5f != *Setting[id + 8]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);  //R4.00 Mid
    if (0.5f != *Setting[id + 6]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);  //R4.00 Bass.
    if (0.5f != *Setting[id + 9]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);  //R4.00 High

    //R5.00 Apply Drive.    
    if (makoPedal[idx].Var4[0] < 101.0f)
    {       
        V = tanhf(tS * makoPedal[idx].Var1[0]); //R4.00 Gain applied before thinning.
    }
    else
    {   
        //R5.00 HIGH GAIN - Us hard clipping and 4x Over Sampling.
        tvDelta = (tS - makoPedal[idx].Var5[0]) * .25f; // divide by 4.0f;
        for (int SampX = 1; SampX < 5; SampX++)
        {
            //R5.00 Need to interpolate between the samples here!!!
            V = makoPedal[idx].Var5[0] + (tvDelta * SampX);

            //R5.00 Apply gain and Hard Clip.
            V2 = V * makoPedal[idx].Var1[0];
            if (.9999f < V2)
                V2 = .9999f;
            else if (V2 < -.9999f)
                V2 = -.9999f;

            //R5.00 Apply 4X OS Filter.
            //R5.00 Do nothing with V2, filter buffers are the key.
            V = Filter_Calc_BiQuad(V2, channel, &makoPedal[idx].Filter8);
        }

        //R5.00 Store the dry sample so we can interpolate later.
        makoPedal[idx].Var5[0] = tS;
    }

    //Volume/Gain adjust. Reduction only.
    return V * *Setting[id + 3] * makoPedal[idx].Var2[0];
}

//R4.00 6 Band EQ
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_24(float tSample, int channel, int idx, int id)
{
    float tS = tSample;
    if (0.5f != *Setting[id + 4]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1); //R4.00 100
    if (0.5f != *Setting[id + 5]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2); //R4.00 450
    if (0.5f != *Setting[id + 6]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3); //R4.00 700
    if (0.5f != *Setting[id + 7]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4); //R4.00 900
    if (0.5f != *Setting[id + 8]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5); //R4.00 2200
    if (0.5f != *Setting[id + 9]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter6); //R4.00 2200

    //Volume/Gain adjust. Reduction only.
    return tS * *Setting[id + 3];
}

//R4.00 5 band EQ
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_25(float tSample, int channel, int idx, int id)
{
    float tS = tSample;
    if (0.5f != *Setting[id + 4]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1); //R4.00 100
    if (0.5f != *Setting[id + 5]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2); //R4.00 450
    if (0.5f != *Setting[id + 6]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3); //R4.00 700
    if (0.5f != *Setting[id + 7]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4); //R4.00 900
    if (0.5f != *Setting[id + 8]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5); //R4.00 2200    

    //Volume/Gain adjust. Reduction only.
    return tS * *Setting[id + 3];
}

//R4.00 Stereo EQ.
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_26(float tSample, int channel, int idx, int id)
{
    float tS = tSample;
    
    if (!channel)
    {
        if (0.5f != *Setting[id + 4]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1); //R4.00 L Bass
        if (0.5f != *Setting[id + 5]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2); //R4.00 L Mid
        if (0.5f != *Setting[id + 6]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3); //R4.00 L Treb
                
        //tS = tanhf(tS * (1.0f + makoPedal[idx].Var1[0]));
        tS *= makoPedal[idx].Var1[0];        
    }
    else
    {   
        if (0.5f != *Setting[id + 7]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);  //R4.00 R Mid
        if (0.5f != *Setting[id + 8]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5);  //R4.00 R Treb
        if (0.5f != *Setting[id + 9]) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter6);  //R4.00 R Treb
        
        //tS = tanhf(tS * (1.0f + makoPedal[idx].Var1[1]));
        tS *= makoPedal[idx].Var1[1];
    }        

    //Volume/Gain adjust. Reduction only.
    return tS * *Setting[id + 3];
}

//R4.00 Parametric EQ
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_27(float tSample, int channel, int idx, int id)
{
    float tS = tSample;

    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1); //R4.00 Low
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2); //R4.00 Med
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3); //R4.00 High
    
    //Volume/Gain adjust. Reduction only.
    return tS * *Setting[id + 3];
}

//R4.00 Treble Booster
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_28(float tSample, int channel, int idx, int id)
{
    //R4.00 Apply bandpass filter.
    float tS = Filter_Calc_BiQuad(tSample, channel, &makoPedal[idx].Filter1); 
    
    //R4.00 Apply Drive.
    tS = tanhf(tS * (1.0f + (*Setting[id+6] * 20.0f)));

    //Volume/Gain adjust. Reduction only.
    return tS * *Setting[id + 3] * *Setting[id + 3];
}

/*
//R4.00 Gates of Heck.
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_29(float tSample, int channel, int idx, int id)
{
    float tS = tSample;
    float Gain;
        
    //R4.00 Apply Downward expander style gate.
    Gain = (1.0f - *Setting[id + 4]) + (tS * tS * *Setting[id + 4]);
    tS *= Gain;

    //R4.00 Apply Average volume gate.
    makoPedal[idx].Var1[channel] = (makoPedal[idx].Var1[channel] * RATI50ms) + (abs(tS) * RAT50ms);
    Gain = 1.0f;
    if (makoPedal[idx].Var1[channel] < makoPedal[idx].Var3[0])
    {
        Gain = 1.0f - ((makoPedal[idx].Var3[0] - makoPedal[idx].Var1[channel]) / makoPedal[idx].Var3[0]);
    }
    tS *= Gain;
       
    //R4.00 Apply freq gate.
    Gain = 1.0f;
    if (makoPedal[idx].Var1[channel] < makoPedal[idx].Var4[0])
    {
        Gain = 1.0f - ((makoPedal[idx].Var4[0] - makoPedal[idx].Var1[channel]) / makoPedal[idx].Var4[0]);
        if (Gain < 0.0f) Gain = 0.0f;
        tS = (tS * Gain) + (makoPedal[idx].Var2[channel] * (1.0f - Gain));
    }
    makoPedal[idx].Var2[channel] = tS;

    //Volume/Gain adjust.
    return tS * *Setting[id + 3] * 5.0f;
}
*/

//R5.00 Gates of Hell.
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_29(float tSample, int channel, int idx, int id)
{
    float tS = tSample;
    float Gain;
    float tSet;

    //R4.00 Apply Downward expander style gate.
    //Gain = (1.0f - *Setting[id + 4]) + (tS * tS * *Setting[id + 4]);
    //tS *= Gain;
     
    //R5.00 Apply Downward expander style gate.
    tSet = *Setting[id + 4];
    if (tSet)
    {
        float tS_Squared = tS * tS;
        if (tS < 0.0f) tS_Squared = -tS_Squared;

        //R5.00 Mix between normal and squared values to reduce low amplitude values.
        tS = (tS * (1.0f - tSet)) + (tS_Squared * tSet);
    }

    //R4.00 Apply Average volume gate.
    makoPedal[idx].Var1[channel] = (makoPedal[idx].Var1[channel] * RATI50ms) + (abs(tS) * RAT50ms);
    if (makoPedal[idx].Var1[channel] < makoPedal[idx].Var3[0])
    {
        Gain = 1.0f - ((makoPedal[idx].Var3[0] - makoPedal[idx].Var1[channel]) / makoPedal[idx].Var3[0]);
        tS *= Gain;
    }

    //R4.00 Apply freq gate.
    Gain = 1.0f;
    if (makoPedal[idx].Var1[channel] < makoPedal[idx].Var4[0])
    {
        Gain = 1.0f - ((makoPedal[idx].Var4[0] - makoPedal[idx].Var1[channel]) / makoPedal[idx].Var4[0]);
        if (Gain < 0.0f) Gain = 0.0f;
        tS = (tS * Gain) + (makoPedal[idx].Var2[channel] * (1.0f - Gain));
        makoPedal[idx].Var2[channel] = tS;
    }

    //Volume/Gain adjust.
    return tS; //R5.00 Removed Volume. *Setting[id + 3] * 5.0f;
}

//R5.00 BRONZER
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_30(float tSample, int channel, int idx, int id)
{
    //R5.00 Rectify and scale our sample.
    float tS = abs(tSample) * .333f;
    
    //R5.00 Apply High Pass filter to stop DC OFFSETs.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);

    //R5.00 Apply Clean signal mix.
    tS = tS + (tSample * *Setting[id + 2]);

    //R5.00 Apply EQ.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    return  5.0f * *Setting[id + 3] * tS;
}

//R5.00 SWELL ATTACK
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_31(float tSample, int channel, int idx, int id)
{
    //1 = On/Off
    //2 = Volume ratio
    //3 = Average
    float tS = tSample;
    
    //R5.00 Track our Input Signal Average (Absolute vals).
    makoPedal[idx].Var3[channel] = (makoPedal[idx].Var3[channel] * RATI50ms) + (abs(tS) * RAT50ms);

    //R1.00 A slow envelope attack for violin/synth effects.
    //R1.00 Detect when a note is played.
    if ((makoPedal[idx].Var1[channel] < .001f) && (.001f < tSample))
    {
        makoPedal[idx].Var1[channel] = true;
        makoPedal[idx].Var2[channel] = 0.0f;
    }

    //R1.00 Check for Note off period.
    if (makoPedal[idx].Var3[channel] < .0001f) makoPedal[idx].Var1[channel] = 0.0f;

    //R1.00 Ramp up or down the effect volume based on if playing or not.
    if (.0005f < makoPedal[idx].Var3[channel])
        makoPedal[idx].Var2[channel] += .000001f + (1.0f - *Setting[id + 4]) * .0001f;  //R1.00 Fade in.
    else
        makoPedal[idx].Var2[channel] *= -RATI20ms; //R4.00 Was .995                        //R1.00 Fade out.

    //R1.00 Clip the volume near unity.
    if (.999f < makoPedal[idx].Var2[channel]) makoPedal[idx].Var2[channel] = .999f;

    //R5.00 Apply effect.
    tS *= makoPedal[idx].Var2[channel];

    return tS * *Setting[id + 3] * 2.0f;
}

//R5.00 OVERDRIVE EQ 2
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_32(float tSample, int channel, int idx, int id)
{
    //Var1 = Gain
    //Var2 = Mix inverted
    //Var3 = Mix
    float tS = tSample;

    //R2.15 Store undistorted copy for MIX later.
    float tS2 = tS;

    //R5.00 Apply EQ.
    if (*Setting[id + 4] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    if (*Setting[id + 5] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);
    if (*Setting[id + 6] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);
    if (*Setting[id + 7] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);
    if (*Setting[id + 8] != .5f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter5);

    //R5.00 Apply Gain.
    tS = tanhf(tS * makoPedal[idx].Var1[0]);

    //R2.00 Apply Clean to OD blend.
    tS = (makoPedal[idx].Var2[0] * tS) + (makoPedal[idx].Var3[0] * tS2);

    //Volume/Gain adjust. Reduction only.
    return tS * *Setting[id + 3];
}

//R5.00 LAME DUCK
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_33(float tSample, int channel, int idx, int id)
{
    //VAR2 C = Peak Detector
    //VAR3 0 = Volume
    //VAR3 1 = Release calc.
    //VAR4 0 = Duck Factoring
    //VAR4 1 = Duck Gain.
    float tS = tSample;
    float tSA; 

    //R5.00 High Pass filter to smooth low freq oscillating.
    tSA = abs(Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3));
    
    //R2.00 Track the MAX input signal. 
    if (makoPedal[idx].Var2[channel] < tSA)
    {
        makoPedal[idx].Var2[channel] = tSA;
        if (1.0f < makoPedal[idx].Var2[channel]) makoPedal[idx].Var2[channel] = 1.0f;
    }
    else
    {
        //R5.00 Slowly fade MAX back to zero.
        makoPedal[idx].Var2[channel] -= makoPedal[idx].Var3[1];
        if (makoPedal[idx].Var2[channel] < 0.0f) makoPedal[idx].Var2[channel] = 0.0f;
    }

    //R5.00 Calc DUCKING factor.
    float tDuck = 1.0f - (makoPedal[idx].Var2[channel] * makoPedal[idx].Var4[0]);
    if (tDuck < 0.01f) tDuck = 0.01f;
    
    //R5.00 Apply High and Low filters.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);

    //R5.00 Apply some additional ducked drive. 
    tS = tanhf(tS * (tDuck * makoPedal[idx].Var4[1]));
    
    //R5.00 Apply Volume and Duck Volume. 
    return (tSample * *Setting[id+3]) + (tS * makoPedal[idx].Var3[0]);
    
}

//R5.00 SHELF EQ
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_34(float tSample, int channel, int idx, int id)
{
    //Var3 0 = Volume
    float tS = tSample;

    //R5.00 Apply EQ.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);
    
    //R5.00 Apply Gain.
    //tS = tanhf(tS * makoPedal[idx].Var1[0]);

    //Volume/Gain adjust. Reduction only.
    return tS * makoPedal[idx].Var3[0];
}

//R5.00 TILTED AMP
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_35(float tSample, int channel, int idx, int id)
{
    //Var3 0 = Volume
    //Var3 1 = Drive
    //Var5 C = 4x Code Last Sample
    float tS = tSample;
    float Sample_Last;

    //R5.00 Apply EQ.
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter4);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter2);
    if (*Setting[id + 7] < 1.0f) tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter3);
    Sample_Last = tS;
 
    //R5.00 Apply Drive.
    if (0.0f < makoPedal[idx].Var3[1])
    {
        if (InputEQ_4xOS)
        {
            //R5.00 4x Over Sampling.
            float tvDelta = (tS - makoPedal[idx].Var5[channel]) * .25f;
            for (int SampX = 1; SampX < 5; SampX++)
            {
                //R5.00 Need to interpolate between the samples here!!!
                tS = makoPedal[idx].Var5[channel] + (tvDelta * SampX);

                //R5.00 Apply Hard clipping.
                tS = tS * makoPedal[idx].Var3[1];
                if (.9999f < tS) tS = .9999f;
                else if (tS < -.9999f) tS = -.9999f;

                //R5.00 4x Over Sampling filter.
                tS = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter8);
            }

            //R5.00 Store the final sample for the next sample processing.
            makoPedal[idx].Var5[channel] = Sample_Last;
        }
        else
        {
            tS = tS * makoPedal[idx].Var3[1];
            if (.9999f < tS)  tS = .9999f;
            else if (tS < -.9999f)  tS = -.9999f;
        }
    }

    //Volume/Gain adjust. Reduction only.
    return tS * makoPedal[idx].Var3[0];
}

//R5.00 STEREO ENHANCER
float MakoDist01AudioProcessor::Mako_PEDAL_Audio_36(float tSample, int channel, int idx, int id)
{
    float tS = tSample;

    //R5.00 AIR - High Pass filter. 
    float tS1 = Filter_Calc_BiQuad(tS, channel, &makoPedal[idx].Filter1);
    tS1 = tanhf(tS1 * makoPedal[idx].Var1[channel]);
        
    //R5.00 Apply Power.
    tS = tanhf(tS * makoPedal[idx].Var2[channel]);

    //R5.00 Combine the samples and apply gain.
    return (tS + tS1) * makoPedal[idx].Var3[channel];
}

//R5.00 Output filters used to remove DC offsets and high end harshness if necessary.
float MakoDist01AudioProcessor::Mako_EQ_Output_Filters(float tSample, int channel)
{
    float tS = tSample;

    //R2.00 LOW CUT and removal of DC offset from Asymmetry code!!! 
    tS = Filter_Calc_BiQuad(tS, channel, &fil_Out_HP);

    //R2.00 HIGH CUT - Skip filter if letting all freqs thru.
    //if (*Setting[e_OutLP] < 19999.0f)
    if (DoOutLP) tS = Filter_Calc_BiQuad(tS, channel, &fil_Out_LP);
        
    return tS;
}

//R5.00 Bad attempt at Amplifier power supply sag.
float MakoDist01AudioProcessor::Mako_Amp_Sag(float tSample, int channel)
{
    float tS = tSample;
    float Sag;

    //R5.00 Track our Sag amount by watching peak signal in amp calcs.
    if (InputEQ_MaxGain < abs(InputEQ_MaxGain_New))
        InputEQ_MaxGain = (InputEQ_MaxGain * RAT2ms) + (abs(InputEQ_MaxGain_New) * RATI2ms);
    else
        InputEQ_MaxGain *= RATI1000ms;

    //R5.00 If we are sagging, apply sag.
    if (0.0f < InputEQ_MaxGain)
    {
        Sag = InputEQ_MaxGain * InputEQ_SagScaler;

        //R5.00 Limit sag and apply.
        if (.75f < Sag) Sag = .75f;
        Sag = 1.0f - Sag;
        tS = tS * Sag;

        //R5.00 Introduce some Asymmetry.
        //if (tS < 0.0f) tS = tanhf(tS * Sag);
    }

    return tS;
}


//R5.00 Apply the 6 Band Amp EQ. Run bypass so the are no glitches during automation.
float MakoDist01AudioProcessor::Mako_Amp_EQ(float tSample, int channel)
{   
    float tS = tSample;

    tS = Filter_Calc_BiQuad_Bypass(DoAmpEQ1, tS, channel, &fil_Amp_EQ1);
    tS = Filter_Calc_BiQuad_Bypass(DoAmpEQ2, tS, channel, &fil_Amp_EQ2);
    tS = Filter_Calc_BiQuad_Bypass(DoAmpEQ3, tS, channel, &fil_Amp_EQ3);
    tS = Filter_Calc_BiQuad_Bypass(DoAmpEQ4, tS, channel, &fil_Amp_EQ4);
    tS = Filter_Calc_BiQuad_Bypass(DoAmpEQ5, tS, channel, &fil_Amp_EQ5);
    tS = Filter_Calc_BiQuad_Bypass(DoAmpEQ6, tS, channel, &fil_Amp_EQ6);

    return tS;
}

//R5.00 1024/2048 sample speaker Impulse Response calcs.
float MakoDist01AudioProcessor::Mako_CabSim(float tSample, int channel)
{
    int T1;
    float V = 0.0f;
    
    //R5.00 NO CAB selected. 
    if (!DoIRLR[channel]) return tSample;
    
    T1 = IRB_Ring1[channel];
    IRB[channel][T1] = tSample;

    //R5.00 Apply Right (1) and Left (0) cabs based on channel.
    if (channel)
    {
        //R1.00 Do RIGHT channel. 
        for (int t = 0; t < IRR_Qual_Max; t++)
        {
            V += (IRB[channel][T1] * TIRR[t]);

            //R1.00 Increment index, mask off bits past 1023/2047 to keep our index between 0-1023/2047.
            T1 = (T1 + 1) & IRR_Qual_Mask;             
        }        

        //R5.00 Decrement our ring buffer index and mask off bits to keep withint 0-1023/2047.
        IRB_Ring1[channel] = (IRB_Ring1[channel] - 1) & IRR_Qual_Mask;

        V *= abs(*Setting[e_IRRVol]);
    }
    else
    {
        //R1.00 Apply Left cab (0) to ALL OTHER channels. Should only ever be 0.
        for (int t = 0; t < IRL_Qual_Max; t++)
        {
            V += (IRB[channel][T1] * TIRL[t]);

            //R1.00 Increment index, mask off bits past 1023/2047 to keep our index between 0-1023/2047.
            T1 = (T1 + 1) & IRL_Qual_Mask;
        }    

        //R5.00 Decrement our ring buffer index and mask off bits to keep withint 0-1023/2047.
        IRB_Ring1[channel] = (IRB_Ring1[channel] - 1) & IRL_Qual_Mask;

        V *= abs(*Setting[e_IRLVol]);
    }
    
    //R1.00 We gain volume here so reduce it to some random level. Need good math here.
    return V * .25f;
}

//R5.00 Track the signal peak and adjust the reverb volume accordingly.
float MakoDist01AudioProcessor::Mako_FX_Reverb_Ducking(float tSample, int channel)
{
    //R2.00 Create a volume envelope based on Signal Average.
    Reverb_Duck_Fac[channel] = 1.0f - (Reverb_Duck_Peak[channel] * 5.0f * *Setting[e_RevDuck]);
    if (Reverb_Duck_Fac[channel] < 0.0f) Reverb_Duck_Fac[channel] = 0.0f;

    return tSample * Reverb_Duck_Fac[channel];
}

//R5.00 DIGITAL DELAY.
float MakoDist01AudioProcessor::Mako_FX_Delay(float tSample, int channel)
{
    float tS;
    float tS_Delay;

    //R5.00 Keep track of our volume for ducking.
    Delay_Duck_Peak[channel] *= RATI1000ms; 
    if (Delay_Duck_Peak[channel] < abs(tSample)) Delay_Duck_Peak[channel] = abs(tSample);

    long idx = Delay_B_Ring1[channel];
    
    //R5.00 Apply Modulation 1 effects if selected.
    if (DoMod1Delay) Delay_B[channel][idx] = Mako_Modulate(Delay_B[channel][idx], channel);
    
    //R5.00 Get Delay signal, apply ducking if required.
    tS_Delay = Mako_FX_Delay_Ducking(Delay_B[channel][idx] * Delay_Wet, channel);
    
    //R5.00 Get the final Sample/Delay mix.
    tS = (tSample * Delay_Dry) + (tS_Delay * Delay_BalLR[channel]);

    //R5.00 Apply "Tone".
    tS_Delay = .5f * (tSample + (Delay_B[channel][idx] * *Setting[e_DelRepeat]));
    tS_Delay = (tS_Delay * *Setting[e_DelTone]) + (Delay_LastSample[channel] * (1.0f - *Setting[e_DelTone]));
    Delay_LastSample[channel] = tS_Delay;

    //R5.00 Write the new sample/echo into the delay buffer.
    Delay_B[channel][idx] = tS_Delay;

    //R1.00 Update echo ring buffer position. 
    Delay_B_Ring1[channel]++;
    if (Delay_B_Ring1_Max[channel] < Delay_B_Ring1[channel]) Delay_B_Ring1[channel] = 0;

    return tS;
}

//R5.00 Track the signal peak and adjust the delay volume accordingly.
float MakoDist01AudioProcessor::Mako_FX_Delay_Ducking(float tSample, int channel)
{
    if (!DoDelDuck) return tSample;

    //R2.00 Create a volume envelope based on Signal Average.
    Delay_Duck_Fac[channel] = 1.0f - (Delay_Duck_Peak[channel] * 5.0f * *Setting[e_DelDuck]);
    if (Delay_Duck_Fac[channel] < 0.0f) Delay_Duck_Fac[channel] = 0.0f;

    return tSample * Delay_Duck_Fac[channel];
}


//R2.17 Get a pitch rate from a synth and try to quantize it to a standard tuned rate. 48kHz only????
float MakoDist01AudioProcessor::Mako_FX_PitchRateQuantize(float PitchRate)
{    
    float OctaveOffset = 1.0f;
    int tRate = PitchRate * 100000;// +500;   //R2.17 Get Rate into an integer value for easier math.
    int NoteDelta;
    int NoteDeltaMin = 10000000;
    int NoteIdx = 0;

    if (200000 < tRate)
    {
        tRate = tRate / 2;
        OctaveOffset = OctaveOffset * 2.0f;
        if (200000 < tRate)
        {
            tRate = tRate / 2;
            OctaveOffset = OctaveOffset * 2.0f;
            if (200000 < tRate)
            {
                tRate = tRate / 2;
                OctaveOffset = OctaveOffset * 2.0f;
            }
        }
    }
        
    if (tRate < 100000)
    {
        tRate = tRate * 2;
        OctaveOffset = OctaveOffset * 0.5f;
        if (tRate < 100000)
        {
            tRate = tRate * 2.0f;
            OctaveOffset = OctaveOffset * 0.5f;
        }
    }

    //R2.17 Find the closest note (Smallest difference in RATE).
    for (int t = 0; t < 13; t++)
    {
        NoteDelta = abs(PitchRates[t] - tRate);
        if (NoteDelta < NoteDeltaMin)
        {
            NoteDeltaMin = NoteDelta;
            NoteIdx = t;
        }
        else
            break;
    }

    return PitchRates[NoteIdx] * 0.00001f * OctaveOffset;
}

//R5.00 EMPTY pass thru function used by function pointer when no effects are chosen.
float MakoDist01AudioProcessor::Mako_FX_None(float tSample, int channel)
{
    return tSample;
}

//R1.00 MODULATION 1 EFFECTS.
float MakoDist01AudioProcessor::Mako_Modulate(float tSample, int channel)
{
    float tS;

    //R5.00 Apply the selected Modulation to the incoming audio.
    //R5.00 Function pointer is set in SettingsUpdate.
    tS = (this->*fptr_Mod1_Audio)(tSample, channel);

    //R5.00 Apply volume and check for clipping.
    tS = tS * (*Setting[e_Mod1Vol] * 2.25f);
    tS = Mako_Clip_Mod(tS, 1);
    
    return tS;
}

//R1.00 MODULATION 2 EFFECTS.
float MakoDist01AudioProcessor::Mako_Modulate2(float tSample, int channel)
{
    float tS;

    //R5.00 Apply the selected Modulation to the incoming audio.
    //R5.00 Function pointer is set in SettingsUpdate.
    tS = (this->*fptr_Mod2_Audio)(tSample, channel);

    //R5.00 Apply volume and check for clipping.
    tS = tS * (*Setting[e_Mod2Vol] * 2.25f);
    tS = Mako_Clip_Mod(tS, 2);

    return tS;
}

//R5.00 MODULATION 1 - Chorus
float MakoDist01AudioProcessor::Mako_FX_Chorus1(float tSample, int channel)
{
    //VAR1 0 = Up/Down rate
    //Var1 0 = Volume
    float tS;
    float idxf;  //R5.00 Get fractional value (x.12345).
    int idx;     //R5.00 Array indexes to interpolate between.
    int idx2;
    float tS_Mod1;    
    float idxDiff;

    //R1.00 Store new sample in Ring buffer. 
    float LP = *Setting[e_Mod1LP];
    if (LP < .001f) LP = .01f;
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tSample * LP) + (Mod1_B_Last[channel] * (1.0f - LP));
    Mod1_B_Last[channel] = Mod1_B[channel][Mod1_B_Ring1[channel]];

    //****************************************************************************
    //R5.00 Calc modulating index and the next sample to interpolate with.
    idxf = Mod1_B_Ring1[channel] - Mod1_B_Offset1[channel];
    idx = int(idxf);
    idxDiff = idxf - idx;      //R5.00 Get the remainder/remove the integer portion.
    idx = idx & 0x07FF;        //R5.00 Could use if (idx < 0) idx = idx + 2048;    
    idx2 = (idx - 1) & 0x07FF; //R5.00 Could use if (idx2 < 0) idx2 = idx2 + 2048;

    //R5.00 Interpolate between samples to remove crackle/disconinuity in modulated signal.
    tS_Mod1 = (Mod1_B[channel][idx] * idxDiff) + (Mod1_B[channel][idx2] * (1.0f - idxDiff));
    //****************************************************************************

    //R5.00 Get the final output sample. Sample mixed with Modulated sample.
    tS = (tSample * (1.0f - *Setting[e_Mod1Mix])) + ((tS_Mod1 * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel]);

    //****************************************************
    //R1.00 Update our rotating index.
    Mod1_B_Offset1[channel] *= (1.0f + (Mod1_B_Rate1[channel] * *Setting[e_Mod1Rate]));

    //R5.00 Alter our delay direction if needed.
    if (Mod1_B_Offset1[channel] < Mod1_B_Offset_Min[channel])
        Mod1_B_Rate1[channel] = Mod1_Var[0][0]; 
    else if (Mod1_B_Offset_Max[channel] < Mod1_B_Offset1[channel])
        Mod1_B_Rate1[channel] = Mod1_Var[0][1]; 
    //****************************************************

    //R5.00 Update ring buffer position. Use 7FF bit mask to keep values between 0-2047.
    Mod1_B_Ring1[channel] = (Mod1_B_Ring1[channel] + 1) & 0x07FF;

    return tS;
}

//R5.00 MODULATION 2 - Chorus
float MakoDist01AudioProcessor::Mako_FX_Chorus2(float tSample, int channel)
{
    float tS;
    float idxf;  //R5.00 Get fractional value (x.12345).
    int idx;     //R5.00 Array indexes to interpolate between.
    int idx2;
    float tS_Mod;

    //R1.00 Store new sample in Ring buffer. 
    float LP = *Setting[e_Mod2LP];
    if (LP < .001f) LP = .01f;
    Mod2_B[channel][Mod2_B_Ring1[channel]] = (tSample * LP) + (Mod2_B_Last[channel] * (1.0f - LP));
    Mod2_B_Last[channel] = Mod2_B[channel][Mod2_B_Ring1[channel]];

    //****************************************************
    //R5.00 Calc modulating index and the next sample to interpolate with.
    idxf = Mod2_B_Ring1[channel] - Mod2_B_Offset1[channel];
    idx = int(idxf);
    float idxDiff = idxf - idx;  //R5.00 Get the remainder/remove the integer portion.
    idx = idx & 0x07FF;          //R5.00 Could use if (idx < 0) idx = idx + 2048;    
    idx2 = (idx - 1) & 0x07FF;   //R5.00 Could use if (idx2 < 0) idx2 = idx2 + 2048;
    
    //R5.00 Interpolate between samples to remove crackle/disconinuity in modulated signal.
    tS_Mod = (Mod2_B[channel][idx] * idxDiff) + (Mod2_B[channel][idx2] * (1.0f - idxDiff));
    //****************************************************
     
    //R5.00 Get the final output sample. Sample mixed with Modulated sample.
    tS = (tSample * (1.0f - *Setting[e_Mod2Mix])) + ((tS_Mod * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel]);

    //****************************************************
    //R5.00 Update our rotating index.
    Mod2_B_Offset1[channel] *= (1.0f + (Mod2_B_Rate[channel] * *Setting[e_Mod2Rate]));

    //R5.00 Alter our delay direction if needed.
    if (Mod2_B_Offset1[channel] < Mod2_B_Offset_Min[channel])
        Mod2_B_Rate[channel] = Mod2_Var[0][0]; 
    else if (Mod2_B_Offset_Max[channel] < Mod2_B_Offset1[channel])
        Mod2_B_Rate[channel] = Mod2_Var[0][1]; 
    //****************************************************
    
    //R5.00 Update ring buffer position. Use 7FF bit mask to keep values between 0-2047.
    Mod2_B_Ring1[channel] = (Mod2_B_Ring1[channel] + 1) & 0x07FF;

    return tS;
}

//R5.00 TREMOLO 1 
float MakoDist01AudioProcessor::Mako_FX_Tremolo1(float tSample, int channel)
{
    float TempS;

    //R4.00 Update the WAVE position.
    Mod1_Wave[channel] += Mod1_Wave_Ramp[channel];

    //R4.00 Change the rate if needed.
    if (Mod1_Wave[channel] < -.5f)
        Mod1_Wave_Ramp[channel] = Mod1_Var[0][0];
    else if (.5f < Mod1_Wave[channel])
        Mod1_Wave_Ramp[channel] = Mod1_Var[0][1];
    
    //R4.00 Make on/off transistions gradual if possible. -.5 to .5 works best for transitions.
    TempS = Mod1_Wave[channel] * *Setting[e_Mod1Depth] * 4.0f;
    if (.5f < TempS) 
        TempS = .5f;
    else if (TempS < -.5f) 
        TempS = -.5f;

    TempS = (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tSample * (TempS + .5f) * *Setting[e_Mod1Mix] * Mod1_BalLR[channel]);
   
    return TempS;
}

//R5.00 TREMOLO 2 
float MakoDist01AudioProcessor::Mako_FX_Tremolo2(float tSample, int channel)
{
    float TempS;

    //R4.00 Update the WAVE position.
    Mod2_Wave[channel] += Mod2_Wave_Ramp[channel];

    //R4.00 Change the rate if needed.
    if (Mod2_Wave[channel] < -.5f)
       Mod2_Wave_Ramp[channel] = Mod2_Var[0][0];
    else if (.5f < Mod2_Wave[channel])
        Mod2_Wave_Ramp[channel] = Mod2_Var[0][1];
    
    //R4.00 Make on/off transistions gradual if possible. -.5 to .5 works best for transitions.
    TempS = Mod2_Wave[channel] * *Setting[e_Mod2Depth] * 4.0f;
    if (.5f < TempS) 
        TempS = .5f;
    else if (TempS < -.5f) 
        TempS = -.5f;

    return (tSample * (1 - *Setting[e_Mod2Mix])) + (tSample * (TempS + .5f) * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

float MakoDist01AudioProcessor::Mako_FX_Phaser1(float tSample, int channel)
{
    float TempSa;
   
    /*
        //R1.00 Sin Wave mode, does not sound as good. 
        //Modulate_Wave[0] += Modulate_B_Rate_Up * makoModRate * 20.0f;  //Modulate_Wave_Ramp[0];
        //if (6.283185f < Modulate_Wave[0]) Modulate_Wave[0] -= 6.283185f;
        //TempSa = sinf(Modulate_Wave[0] * .5f) + .5f;

        //R1.00 All Pass Filter 1
        
        //R1.00 Will Pirkle values from book.
        //R1.00 Has a heavy low freq pulsing that sounds bad. Prob good if done correctly from other calcs, not being used here.
        //F10a_Phaser_coeffs(16.0f + Modulate_Wave[0] * 1600.0f);  //1600
        //F10b_Phaser_coeffs(33.0f + Modulate_Wave[0] * 4300.0f);  //3300
        //F10c_Phaser_coeffs(48.0f + Modulate_Wave[0] * 9800.0f);  //4800
        //F10d_Phaser_coeffs(98.0f + Modulate_Wave[0] * 18000.0f);  //9800
        //F10e_Phaser_coeffs(160.0f + Modulate_Wave[0] * 16000.0f);
        //F10f_Phaser_coeffs(260.0f + Modulate_Wave[0] * 20480.0f);
    }
    */

    float Fstart = *Setting[e_Mod1LP] * .2f;
    Mod1_Wave[channel] += Mod1_Wave_Ramp[channel];
    if (Mod1_Wave[channel] < Fstart)
    {
        Mod1_Wave[channel] = Fstart;
        Mod1_Wave_Ramp[channel] = Mod1_B_Rate_Up * (*Setting[e_Mod1Rate] + .01f) * 5.0f;   //R1.00 10 Hz max rate.
    }

    float Fstop = (Fstart + .01f) + ((1.0f - Fstart) * *Setting[e_Mod1Depth]);
    if (Fstop < Mod1_Wave[channel])
    {
        Mod1_Wave[channel] = Fstop;
        Mod1_Wave_Ramp[channel] = Mod1_B_Rate_Up * (*Setting[e_Mod1Rate] + .01f) * -5.0f;   //R1.00 10 Hz max rate.
    }

    //R1.00 National Semicondutor values from Will Pirkle code base.
    F10a_Phaser_coeffs(32.0f + Mod1_Wave[channel] * 1500.0f);    //1500
    F10b_Phaser_coeffs(68.0f + Mod1_Wave[channel] * 3400.0f);    //3400  
    F10c_Phaser_coeffs(96.0f + Mod1_Wave[channel] * 4800.0f);    //4800
    F10d_Phaser_coeffs(212.0f + Mod1_Wave[channel] * 10000.0f);  //10000

    //R1.00 Calculate the ALL PASS FILTERs.
    f10a_xn[channel] = (Mod1_Phase_Last_Sample[channel] + tSample) * .5f;
    TempSa = f10a_coeffs.a0 * f10a_xn[channel] + f10a_coeffs.a1 * f10a_xnz1[channel] + f10a_coeffs.a2 * f10a_xnz2[channel] - f10a_coeffs.b1 * f10a_ynz1[channel] - f10a_coeffs.b2 * f10a_ynz2[channel];
    f10a_xnz2[channel] = f10a_xnz1[channel]; f10a_xnz1[channel] = f10a_xn[channel]; f10a_ynz2[channel] = f10a_ynz1[channel]; f10a_ynz1[channel] = TempSa;
    
    f10b_xn[channel] = TempSa;
    TempSa = f10b_coeffs.a0 * f10b_xn[channel] + f10b_coeffs.a1 * f10b_xnz1[channel] + f10b_coeffs.a2 * f10b_xnz2[channel] - f10b_coeffs.b1 * f10b_ynz1[channel] - f10b_coeffs.b2 * f10b_ynz2[channel];
    f10b_xnz2[channel] = f10b_xnz1[channel]; f10b_xnz1[channel] = f10b_xn[channel]; f10b_ynz2[channel] = f10b_ynz1[channel]; f10b_ynz1[channel] = TempSa;

    f10c_xn[channel] = TempSa;
    TempSa = f10c_coeffs.a0 * f10c_xn[channel] + f10c_coeffs.a1 * f10c_xnz1[channel] + f10c_coeffs.a2 * f10c_xnz2[channel] - f10c_coeffs.b1 * f10c_ynz1[channel] - f10c_coeffs.b2 * f10c_ynz2[channel];
    f10c_xnz2[channel] = f10c_xnz1[channel]; f10c_xnz1[channel] = f10c_xn[channel]; f10c_ynz2[channel] = f10c_ynz1[channel]; f10c_ynz1[channel] = TempSa;

    f10d_xn[channel] = TempSa;
    TempSa = f10d_coeffs.a0 * f10d_xn[channel] + f10d_coeffs.a1 * f10d_xnz1[channel] + f10d_coeffs.a2 * f10d_xnz2[channel] - f10d_coeffs.b1 * f10d_ynz1[channel] - f10d_coeffs.b2 * f10d_ynz2[channel];
    f10d_xnz2[channel] = f10d_xnz1[channel]; f10d_xnz1[channel] = f10d_xn[channel]; f10d_ynz2[channel] = f10d_ynz1[channel]; f10d_ynz1[channel] = TempSa;

    Mod1_Phase_Last_Sample[channel] = -TempSa; //R2.00 Invert Phase.

    //R5.00 Removed. if (channel) TempSa = -TempSa;

    return (tSample * (1 - *Setting[e_Mod1Mix])) + (TempSa * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}


float MakoDist01AudioProcessor::Mako_FX_Phaser2(float tSample, int channel)
{
    float TempSa;
  
    float Fstart = *Setting[e_Mod2LP] * .2f;
    Mod2_Wave[channel] += Mod2_Wave_Ramp[channel];
    if (Mod2_Wave[channel] < Fstart)
    {
        Mod2_Wave[channel] = Fstart;
        Mod2_Wave_Ramp[channel] = Mod2_B_Rate_Up * (*Setting[e_Mod2Rate] + .01f) * 5.0f;   //R1.00 10 Hz max rate.
    }

    float Fstop = (Fstart + .01f) + ((1.0f - Fstart) * *Setting[e_Mod2Depth]);
    if (Fstop < Mod2_Wave[channel])
    {
        Mod2_Wave[channel] = Fstop;
        Mod2_Wave_Ramp[channel] = Mod2_B_Rate_Up * (*Setting[e_Mod2Rate] + .01f) * -5.0f;   //R1.00 10 Hz max rate.
    }

    //R1.00 National Semicondutor values from Will Pirkle code base.
    F10a_Phaser2_coeffs(32.0f + Mod2_Wave[channel] * 1500.0f);
    F10b_Phaser2_coeffs(68.0f + Mod2_Wave[channel] * 3400.0f);
    F10c_Phaser2_coeffs(96.0f + Mod2_Wave[channel] * 4800.0f);
    F10d_Phaser2_coeffs(212.0f + Mod2_Wave[channel] * 10000.0f);


    //R1.00 Calculate our ALL PASS FILTERs.
    fM2_10a_xn[channel] = (Mod2_Phase_Last_Sample[channel] + tSample) * .5f;
    TempSa = fM2_10a_coeffs.a0 * fM2_10a_xn[channel] + fM2_10a_coeffs.a1 * fM2_10a_xnz1[channel] + fM2_10a_coeffs.a2 * fM2_10a_xnz2[channel] - fM2_10a_coeffs.b1 * fM2_10a_ynz1[channel] - fM2_10a_coeffs.b2 * fM2_10a_ynz2[channel];
    fM2_10a_xnz2[channel] = fM2_10a_xnz1[channel]; fM2_10a_xnz1[channel] = fM2_10a_xn[channel]; fM2_10a_ynz2[channel] = fM2_10a_ynz1[channel]; fM2_10a_ynz1[channel] = TempSa;

    fM2_10b_xn[channel] = TempSa;
    TempSa = fM2_10b_coeffs.a0 * fM2_10b_xn[channel] + fM2_10b_coeffs.a1 * fM2_10b_xnz1[channel] + fM2_10b_coeffs.a2 * fM2_10b_xnz2[channel] - fM2_10b_coeffs.b1 * fM2_10b_ynz1[channel] - fM2_10b_coeffs.b2 * fM2_10b_ynz2[channel];
    fM2_10b_xnz2[channel] = fM2_10b_xnz1[channel]; fM2_10b_xnz1[channel] = fM2_10b_xn[channel]; fM2_10b_ynz2[channel] = fM2_10b_ynz1[channel]; fM2_10b_ynz1[channel] = TempSa;

    fM2_10c_xn[channel] = TempSa;
    TempSa = fM2_10c_coeffs.a0 * fM2_10c_xn[channel] + fM2_10c_coeffs.a1 * fM2_10c_xnz1[channel] + fM2_10c_coeffs.a2 * fM2_10c_xnz2[channel] - fM2_10c_coeffs.b1 * fM2_10c_ynz1[channel] - fM2_10c_coeffs.b2 * fM2_10c_ynz2[channel];
    fM2_10c_xnz2[channel] = fM2_10c_xnz1[channel]; fM2_10c_xnz1[channel] = fM2_10c_xn[channel]; fM2_10c_ynz2[channel] = fM2_10c_ynz1[channel]; fM2_10c_ynz1[channel] = TempSa;

    fM2_10d_xn[channel] = TempSa;
    TempSa = fM2_10d_coeffs.a0 * fM2_10d_xn[channel] + fM2_10d_coeffs.a1 * fM2_10d_xnz1[channel] + fM2_10d_coeffs.a2 * fM2_10d_xnz2[channel] - fM2_10d_coeffs.b1 * fM2_10d_ynz1[channel] - fM2_10d_coeffs.b2 * fM2_10d_ynz2[channel];
    fM2_10d_xnz2[channel] = fM2_10d_xnz1[channel]; fM2_10d_xnz1[channel] = fM2_10d_xn[channel]; fM2_10d_ynz2[channel] = fM2_10d_ynz1[channel]; fM2_10d_ynz1[channel] = TempSa;

    Mod2_Phase_Last_Sample[channel] = -TempSa; //R2.00 Invert Phase.

    //R5.00 Removed. if (channel) TempSa = -TempSa;

    return (tSample * (1 - *Setting[e_Mod2Mix])) + (TempSa * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

//R5.00 AUTOWAH 1
float MakoDist01AudioProcessor::Mako_FX_AutoWah1(float tSample, int channel)
{
    float tS = abs(tSample);
    float Temp_Q, Temp_F;
    int c = channel;

    //R4.00 Track our peak signal. 
    if (Mod1_Peak[c] < tS)
        Mod1_Peak[c] = tS;        
    else
        Mod1_Peak[c] -= Release_300mS;        
    
    //R4.00 Try not to do calcs so often.
    if (.0005f < abs(Mod1_Peak[c] - Mod1_Peak_Last[c]))
    {
        Mod1_Peak_Last[c] = Mod1_Peak[c];

        //R5.00 Limit our oscillator.
        if (1.0f < Mod1_Peak[c]) Mod1_Peak[c] = 1.0f; 
        else if (Mod1_Peak[c] < 0.0f) Mod1_Peak[c] = 0.0f;

        //R5.00 ReCalc the filter.
        //Temp_Q = Mod2_Var[1][0]; //.2f + (*Setting[e_Mod1Rate] * 10.0f); 
        Temp_F = Mod1_Var[0][0] + (Mod1_Peak[c] * Mod1_Var[0][1]);                
        Filter_BP_Coeffs_Fast(10.0f, Temp_F, Mod2_Var[1][0], &filMod1[0]);
    }

    //R5.00 Apply the filter.
    tS = Filter_Calc_BiQuad(tSample, channel, &filMod1[0]);

    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tS * *Setting[e_Mod1Mix] * .2f) * Mod1_BalLR[c];
}

float MakoDist01AudioProcessor::Mako_FX_AutoWah2(float tSample, int channel)
{
    float tS = abs(tSample);
    float Temp_Q, Temp_F;
    int c = channel;

    //R4.00 Track our peak signal. 
    if (Mod2_Peak[c] < tS)
        Mod2_Peak[c] = tS;        
    else
        Mod2_Peak[c] -= Release_300mS;        
       
    //R4.00 Try not to do calcs so often.
    if (.0005f < abs(Mod2_Peak[c] - Mod2_Peak_Last[c]))
    {
        Mod2_Peak_Last[c] = Mod2_Peak[c];

        //R5.00 limit our oscillator.
        if (1.0f < Mod2_Peak[c]) Mod2_Peak[c] = 1.0f;
        else if (Mod2_Peak[c] < 0.0f) Mod2_Peak[c] = 0.0f;

        //R5.00 ReCalc the filter.
        //Temp_Q = Mod2_Var[1][0]; //.2f + (*Setting[e_Mod2Rate] * 10.0f);
        Temp_F = Mod2_Var[0][0] + (Mod2_Peak[c] * Mod2_Var[0][1]);        
        Filter_BP_Coeffs_Fast(10.0f, Temp_F, Mod2_Var[1][0], &filMod2[0]);
    }

    //R5.00 Apply the filter.
    tS = Filter_Calc_BiQuad(tSample, channel, &filMod2[0]);
        
    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (tS * *Setting[e_Mod2Mix] * .2f) * Mod2_BalLR[c];
}

//R5.00 MOD1 - Modulated Wah
float MakoDist01AudioProcessor::Mako_FX_ModWahA1(float tSample, int channel)
{
    float tS = 0.0f;
    int c = channel;

    Mod1_Wave[c] += Mod1_Wave_Ramp[c];

    if (Mod1_Wave[c] < .01f)
    {
        Mod1_Wave[c] = .01f;
        Mod1_Wave_Ramp[c] = Mod1_Var[1][0]; //Mod1_B_Rate_Up * *Setting[e_Mod1Rate] * 20.0f;
        
    }
    else if (.99f < Mod1_Wave[c])
    {
        Mod1_Wave[c] = .99f;
        Mod1_Wave_Ramp[c] = Mod1_Var[1][1]; //Mod1_B_Rate_Up * *Setting[e_Mod1Rate] * -20.0f;  //R1.00 10 Hz max rate.
    }

    //R5.00 ReCalc the Filter.    
    Filter_BP_Coeffs_Fast(10.0f, (100.0f + (*Setting[e_Mod1LP] * 500.0f)) + (Mod1_Wave[c] * *Setting[e_Mod1Depth] * 2200.0f), .707f, &filMod1[0]);

    //R5.00 Apply the filter.
    tS = Filter_Calc_BiQuad(tSample, channel, &filMod1[0]);

    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tS * *Setting[e_Mod1Mix] * .2f) * Mod1_BalLR[channel];
    
}

//R5.00 Modulating MID filter.
float MakoDist01AudioProcessor::Mako_FX_ModWahB1(float tSample, int channel)
{
    float tS;

    //R1.00 Update our rotating index.
    Mod1_B_Idx2[channel] += Mod1_Var[0][channel];

    //R5.00 Limit Oscillation.
    if (1.0f < Mod1_B_Idx2[channel])
    {
        Mod1_B_Idx2[channel] = 1.0f;
        Mod1_Var[0][channel] = -Mod1_Var[0][channel];
    }
    else if (Mod1_B_Idx2[channel] < 0.01f)
    {
        Mod1_B_Idx2[channel] = 0.01f;
        Mod1_Var[0][channel] = -Mod1_Var[0][channel];
    }

    //R5.00 ReCalc filters every X number of samples to save CPU usage.
    Mod1_iVar[channel][0]++;
    if (20 < Mod1_iVar[channel][0])
    {
        Mod1_iVar[channel][0] = 0;
        if ((.5f < *Setting[e_Mod1LP]) && (channel))
        {
            Filter_BP_Coeffs_Fast(Mod1_Var[1][0], 100.0f + ((1.0f - Mod1_B_Idx2[channel]) * 500.0f), .35f, &filMod1[channel]);
        }
        else
        {
            Filter_BP_Coeffs_Fast(Mod1_Var[1][0], 100.0f + ((Mod1_B_Idx2[channel]) * 500.0f), .35f, &filMod1[channel]);
        }
    }

    //R5.00 Apply and mix the mod filters.
    tS = Filter_Calc_BiQuad(tSample, channel, &filMod1[channel]);

    tS = (tSample * (1.0f - *Setting[e_Mod1Mix])) + ((tS * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel]);

    return tS;
}

float MakoDist01AudioProcessor::Mako_FX_ModWahC1(float tSample, int channel)
{
    float tS;
    float tS2;
    float fac;
    float Osc;

    //R1.00 Update our rotating index.
    Mod1_B_Idx2[channel] += Mod1_Var[0][channel];

    //R5.00 Limit Oscillation.
    if (1.0f < Mod1_B_Idx2[channel])
    {
        Mod1_B_Idx2[channel] = 1.0f;
        Mod1_Var[0][channel] = -Mod1_Var[0][channel];
    }
    else if (Mod1_B_Idx2[channel] < 0.01f)
    {
        Mod1_B_Idx2[channel] = 0.01f;
        Mod1_Var[0][channel] = -Mod1_Var[0][channel];
    }

    //R5.00 Invert Oscillation for Right channel.
    if (channel)
        Osc = Mod1_B_Idx2[channel];
    else
        Osc = 1.0f - Mod1_B_Idx2[channel];

    //R5.00 Simple 48 kHz Low Pass filter.
    fac = .9f + (Osc * .1f);
    tS = (tSample * (1.0f - fac)) + (Mod1_Var[2][channel] * fac);
    Mod1_Var[2][channel] = tS;

    //R5.00 Simple 48 kHz High Pass filter.
    //SampleNew = (FAC * SLast) + (FAC * (Sample - SLastRaw))
    fac = .65f + (Osc * .3f);
    tS2 = (Mod1_Var[3][channel] * fac) + (fac * (tSample - Mod1_Var[4][channel]));
    Mod1_Var[3][channel] = tS2;
    Mod1_Var[4][channel] = tSample;

    //R5.00 Combine the High and Low pass filters.
    tS = tS + tS2;

    //R5.00 Mix with the clean signal and set balance.
    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + ((tS * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel]);
}


//R2.17 OCTAWAVER - Normal Version.
float MakoDist01AudioProcessor::Mako_FX_OctaWaver1(float tSample, int channel)
{
    float LP = *Setting[e_Mod1LP];
    if (LP < .001f) LP = .01f;

    //R1.00 Store new sample in Ring buffer. 
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tSample * LP) + (Mod1_B_Last[channel] * (1.0f - LP));
    Mod1_B_Last[channel] = Mod1_B[channel][Mod1_B_Ring1[channel]];

    //R1.00 Update our rotating index.
    Mod1_B_Idx2[channel] += .5f; //R2.00 .25 = 5th, Pretenders chorus .0078125f
    int idx = Mod1_B_Ring1[channel] - Mod1_B_Idx2[channel];
    idx = idx & 0x3FFF;

    float tS2 = Mod1_B[channel][idx];

    //R1.00 If we are resetting our position, we need to smooth samples for a bit.
    if (Mod1_iVar[channel][0] < int(Mod1_B_Idx2[channel]))
    {
        if (abs(tSample - tS2) < .0001f)
        {
            Mod1_B_Idx2[channel] = 0.0f;
            Mod1_B_Fac[channel] = .01f;
            Mod1_B_tS[channel] = Mod1_B[channel][idx]; //R2.00 Store sample to blend transitions.
        }        
    }    
    
    //R2.00 Smooth transitions from end to start of buffer to remove clicks and pops.    
    if (Mod1_B_Fac[channel] < .99f)
    {
        Mod1_B_Fac[channel] += .01f;
        if (.99f < Mod1_B_Fac[channel]) Mod1_B_Fac[channel] = 1.0f;
        tS2 = (tS2 * Mod1_B_Fac[channel]) + (Mod1_B_tS[channel] * (1.0f - Mod1_B_Fac[channel]));
    }

    //R1.00 Update ring buffer position. 
    Mod1_B_Ring1[channel]++;
    Mod1_B_Ring1[channel] = Mod1_B_Ring1[channel] & 0x3FFF;

    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tS2 * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}

//R2.17 OCTAWAVER
float MakoDist01AudioProcessor::Mako_FX_OctaWaver2(float tSample, int channel)
{
    float LP = *Setting[e_Mod2LP];
    if (LP < .001f) LP = .01f;

    //R1.00 Store new sample in Ring buffer. 
    Mod2_B[channel][Mod2_B_Ring1[channel]] = (tSample * LP) + (Mod2_B_Last[channel] * (1.0f - LP));
    Mod2_B_Last[channel] = Mod2_B[channel][Mod2_B_Ring1[channel]];

    //R1.00 Update our rotating index.
    Mod2_B_Idx2[channel] += .5f;
    int idx = Mod2_B_Ring1[channel] - Mod2_B_Idx2[channel];
    idx = idx & 0x3FFF;
    
    float tS2 = Mod2_B[channel][idx];

    //R1.00 If we are resetting our position, we need to smooth samples for a bit.
    if (Mod2_iVar[channel][0] < int(Mod2_B_Idx2[channel]))
    {        
        if (abs(tSample - tS2) < .0001f)
        {
            Mod2_B_Idx2[channel] = 0.0f;
            Mod2_B_Fac[channel] = .01f;
            Mod2_B_tS[channel] = Mod2_B[channel][idx]; //R2.00 Store sample to blend transitions.
        }        
    }    

    //R2.00 Smooth transitions from end to start of buffer to remove clicks and pops.    
    if (Mod2_B_Fac[channel] < .99f)
    {
        Mod2_B_Fac[channel] += .01f;
        if (.99f < Mod2_B_Fac[channel]) Mod2_B_Fac[channel] = 1.0f;
        tS2 = (tS2 * Mod2_B_Fac[channel]) + (Mod2_B_tS[channel] * (1.0f - Mod2_B_Fac[channel]));
    }

    //R1.00 Update ring buffer position. 
    Mod2_B_Ring1[channel]++;
    Mod2_B_Ring1[channel] = Mod2_B_Ring1[channel] & 0x3FFF;

    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (tS2 * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

//R5.00 ORGANA - Pitch based modulation effect.
float MakoDist01AudioProcessor::Mako_FX_Organa1(float tSample, int channel)
{
    float tRate = (1.0f - *Setting[e_Mod1Rate]);
    float LP = *Setting[e_Mod1LP];
    if (LP < .001f) LP = .01f;
    float tS;

    //R1.00 Store new sample in Ring buffer. 
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tSample * LP) + (Mod1_B_Last[channel] * (1.0f - LP));
    Mod1_B_Last[channel] = Mod1_B[channel][Mod1_B_Ring1[channel]];

    //*******************************************
    //R5.00 Update rotating index 1.
    Mod1_B_Idx1[channel] += Mod1_B_Rate1[channel];
    int idx = Mod1_B_Ring1[channel] - int(Mod1_B_Idx1[channel]);
    idx = idx & 0x3FFF;
    tS = Mod1_B[channel][idx];

    //R5.00 Alter our delay direction if needed.
    if (Mod1_B_Idx1[channel] < 1.0f) Mod1_B_Rate1[channel] = .5f;
    if ((8000 * tRate) < Mod1_B_Idx1[channel]) Mod1_B_Rate1[channel] = -1.0f;
    //*******************************************
     
    //*******************************************
    //R5.00 Update rotating index 2.
    Mod1_B_Idx2[channel] += Mod1_B_Rate2[channel];
    idx = Mod1_B_Ring1[channel] - int(Mod1_B_Idx2[channel]);
    idx = idx & 0x3FFF;
    tS = tS + Mod1_B[channel][idx];

    //R5.00 Alter our delay direction if needed.
    if (Mod1_B_Idx2[channel] < 1.0f) Mod1_B_Rate2[channel] = 1.0f;
    if ((8000 * tRate) < Mod1_B_Idx2[channel]) Mod1_B_Rate2[channel] = -.5f;
    //*******************************************

    //R1.00 Update ring buffer position. 
    Mod1_B_Ring1[channel]++;
    Mod1_B_Ring1[channel] = Mod1_B_Ring1[channel] & 0x3FFF;
    
    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tS * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}

//R5.00 ORGANA 2 - Pitch based modulation effect.
float MakoDist01AudioProcessor::Mako_FX_Organa2(float tSample, int channel)
{
    float tRate = (1.0f - *Setting[e_Mod2Rate]);
    float LP = *Setting[e_Mod2LP];
    if (LP < .001f) LP = .01f;
    float tS;

    //R1.00 Store new sample in Ring buffer. 
    Mod2_B[channel][Mod2_B_Ring1[channel]] = (tSample * LP) + (Mod2_B_Last[channel] * (1.0f - LP));
    Mod2_B_Last[channel] = Mod2_B[channel][Mod2_B_Ring1[channel]];

    //R1.00 Update our rotating index.
    Mod2_B_Idx2[channel] += Mod2_B_Rate[channel];
    int idx = Mod2_B_Ring1[channel] - int(Mod2_B_Idx2[channel]);
    idx = idx & 0x3FFF;
    tS = Mod2_B[channel][idx];

    //R1.00 Alter our delay direction if needed.
    if (Mod2_B_Idx2[channel] < 1) Mod2_B_Rate[channel] = .5f;
    if ((8000 * tRate) < Mod2_B_Idx2[channel]) Mod2_B_Rate[channel] = -1.0f;

    //R1.00 Update our rotating index.
    Mod2_B_Idx1[channel] += Mod2_B_Rate1[channel];
    idx = Mod2_B_Ring1[channel] - int(Mod2_B_Idx1[channel]);
    idx = idx & 0x3FFF;
    tS = tS + Mod1_B[channel][idx];

    //R1.00 Alter our delay direction if needed.
    if (Mod2_B_Idx1[channel] < 1) Mod2_B_Rate1[channel] = 1.0f;
    if ((8000 * tRate) < Mod2_B_Idx1[channel]) Mod2_B_Rate1[channel] = -.5f;


    
    //R1.00 Update ring buffer position. 
    Mod2_B_Ring1[channel]++;
    Mod2_B_Ring1[channel] = Mod2_B_Ring1[channel] & 0x3FFF;
    
    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (Mod2_B[channel][idx] * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

/*
//R5.00 FLANGE - Modulation effect.
float MakoDist01AudioProcessor::Mako_FX_Flange(float tSample, int channel)
{
    //R1.00 Store new sample in Ring buffer. 
    Modulate_B[channel][Modulate_B_Ring1[channel]] = tSample +(Modulate_B[channel][Modulate_B_Ring1[channel]] * *Setting[e_Mod1LP]);
    
    //R1.00 Calc rotating index.
    int idx = Modulate_B_Ring1[channel] - int(Modulate_B_Offset[channel]);
    if (idx < 0) idx = idx + Modulate_B_Ring1_Max[channel];

    //R1.00 Update our rotating index.
    //R2.21 Moved * 200 here or MOD Rate is wrong when the effect starts.
    Modulate_B_Offset[channel] += (Modulate_B_Rate[channel] * *Setting[e_Mod1Rate] * 200.0f);
    
    //R1.00 Alter our delay direction if needed (Min=10, Max=20+100*Depth).
    if (Modulate_B_Offset[channel] < 10) {
        Modulate_B_Offset[channel] = 10;
        Modulate_B_Rate[channel] = Modulate_B_Rate_Up;
    }
    if ((20 + int(500.0f * Mod1_Depth)) < Modulate_B_Offset[channel]) Modulate_B_Rate[channel] = Modulate_B_Rate_Down;

    //R1.00 Update ring buffer position. 
    Modulate_B_Ring1[channel]++;
    //if (Modulate_B_Ring1_Max[channel] < Modulate_B_Ring1[channel]) Modulate_B_Ring1[channel] = 0;
    if (1000 < Modulate_B_Ring1[channel]) Modulate_B_Ring1[channel] = 0;
   
    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (Modulate_B[channel][idx] * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}
*/


//R5.00 FLANGE - Modulation effect.
float MakoDist01AudioProcessor::Mako_FX_Flange1(float tSample, int channel)
{
    float tS = tSample;
    float idxf;          //R5.00 Get fractional value (x.12345).
    int idx;             //R5.00 Array indexes to interpolate between.
    int idx2;
    float tS_Mod;

    //R5.00 Calc modulating index and the next sample to interpolate with.
    idxf = Mod1_B_Ring1[channel] - Mod1_B_Offset1[channel];
    idx = int(idxf);
    float idxDiff = idxf - idx;   //R5.00 Get the fractional remainder.
    idx = idx & 0x03FF;           //R5.00 Could use if (idx < 0) idx = idx + 2048;
    idx2 = (idx - 1) & 0x03FF;    //R5.00 Could use if (idx2 < 0) idx2 = idx2 + 2048;

    //R5.00 Interpolate between samples to remove crackle/disconinuity in flange signal.
    tS_Mod = (Mod1_B[channel][idx] * idxDiff) + (Mod1_B[channel][idx2] * (1.0f - idxDiff));

    //R5.00 Store new sample in Ring buffer. Add some negative feedback. Could just use tS. 
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tS - (tS_Mod * *Setting[e_Mod1LP])) * .5f;

    //R5.00 Get the final output sample. Sample mixed with modulated sample.
    tS = (tS * (1.0f - *Setting[e_Mod1Mix])) - (tS_Mod * *Setting[e_Mod1Mix]);

    //R5.00 Update our rotating index.    
    Mod1_B_Offset1[channel] += (Mod1_B_Rate1[channel] * *Setting[e_Mod1Rate]);

    //R5.00 Alter our delay direction, stay between MIN and MAX.
    if (Mod1_B_Offset1[channel] < Mod1_B_Offset_Min[channel])
        Mod1_B_Rate1[channel] = Mod1_Var[0][0]; 
    else if (Mod1_B_Offset_Max[channel] < Mod1_B_Offset1[channel])
        Mod1_B_Rate1[channel] = Mod1_Var[0][1]; 

    //R5.00 Update ring buffer position. Bit mask it to stay within 0-1023.
    Mod1_B_Ring1[channel] = (Mod1_B_Ring1[channel] + 1) & 0x03FF; //R5.00 7FF mask = 2047

    return tS * 2.0f * *Setting[e_Mod1Vol];
}


//R5.00 FIFFY - Pitch based modulation effect that creates a 5th.
float MakoDist01AudioProcessor::Mako_FX_Fiffy(float tSample, int channel)
{
    float LP = *Setting[e_Mod1LP];
    if (LP < .001f) LP = .01f;

    //R1.00 Store new sample in Ring buffer. 
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tSample * LP) + (Mod1_B_Last[channel] * (1.0f - LP));
    Mod1_B_Last[channel] = Mod1_B[channel][Mod1_B_Ring1[channel]];

    //R1.00 Update our rotating index.
    Mod1_B_Idx2[channel] += .25f; // Mod1_Var[0][channel]; //R2.00 .25 = 5th, .375 = Maj 3rd, .5 = Octave. 
    int idx = Mod1_B_Ring1[channel] - int(Mod1_B_Idx2[channel]);
    idx = idx & 0x3FFF;
      
    float tS2 = Mod1_B[channel][idx];

    //R1.00 If we are resetting our position, we need to smooth samples for a bit.
    if (Mod1_iVar[channel][0] < int(Mod1_B_Idx2[channel]))
    {
        if (abs(tSample - tS2) < .0001f)
        {
            Mod1_B_Idx2[channel] = 0.0f;
            Mod1_B_Fac[channel] = .01f;               //R5.00 Smoothing value. Lower = smoother.
            Mod1_B_tS[channel] = Mod1_B[channel][idx]; //R2.00 Store sample to blend transitions.
        }        
    }

    //R1.00 Update ring buffer position. 
    Mod1_B_Ring1[channel]++;
    Mod1_B_Ring1[channel] = Mod1_B_Ring1[channel] & 0x3FFF;

    //R2.00 Smooth transitions from end to start of buffer to remove clicks and pops.
    if (Mod1_B_Fac[channel] < .99f)
    {
        Mod1_B_Fac[channel] += .01f;
        if (.99f < Mod1_B_Fac[channel]) Mod1_B_Fac[channel] = 1.0f;
        tS2 = (tS2 * Mod1_B_Fac[channel]) + (Mod1_B_tS[channel] * (1.0f - Mod1_B_Fac[channel]));
    }

    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tS2 * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}

//R5.00 UNICHORUS - Modulation effect.
float MakoDist01AudioProcessor::Mako_FX_UniChorus(float tSample, int channel)
{
    //R5.00 MOD2_Var[][0] = Modulation rate.
    //R5.00 MOD2_Var[][1] = Low Pass factor (.1-1.0).    
    float LP = Mod1_Var[1][channel];

    //R1.00 Store new sample in Ring buffer. 
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tSample * LP) + (Mod1_B_Last[channel] * (1.0f - LP));
    Mod1_B_Last[channel] = Mod1_B[channel][Mod1_B_Ring1[channel]];

    //R1.00 Update our rotating index.
    Mod1_B_Idx2[channel] += Mod1_Var[0][channel];
    int idx = (Mod1_B_Ring1[channel] - int(Mod1_B_Idx2[channel])) & 0x0FFF; //(4096)

    //R5.00 If we are resetting our position, we need to smooth samples for a bit.
    if (Mod1_B_Offset_Max[0] < Mod1_B_Idx2[channel]) //R5.00 Was 2000
    {
        Mod1_B_Idx2[channel] = 50.0f;
        Mod1_B_Fac[channel] = .005f;
        Mod1_B_tS[channel] = Mod1_B[channel][idx]; //R2.00 Store sample to blend transitions.
    }

    //R1.00 Update ring buffer position. 
    Mod1_B_Ring1[channel] = (Mod1_B_Ring1[channel] + 1) & 0x0FFF; //(4096)

    //R5.00 Smooth transitions from end to start of buffer to remove clicks and pops.
    float tS2 = Mod1_B[channel][idx];
    if (Mod1_B_Fac[channel] < .99f)
    {
        Mod1_B_Fac[channel] += .005f;
        if (.99f < Mod1_B_Fac[channel]) Mod1_B_Fac[channel] = 1.0f;
        tS2 = (tS2 * Mod1_B_Fac[channel]) + (Mod1_B_tS[channel] * (1.0f - Mod1_B_Fac[channel]));
    }

    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tS2 * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}

//R4.00 Apply the WIDE LOAD effect to incoming audio sample.
float MakoDist01AudioProcessor::Mako_FX_WideLoad1(float tSample, int channel)
{
    int depth = *Setting[e_Mod1Depth]; //R4.10 Start with the PreCalc Depth value.
    float tS = tSample;

    //R4.00 Apply stereo filter and delays based on channel and Delay Offset.
    if (*Setting[e_Mod1Depth] <= .0f)
    {
        if (channel == 0)
        {
            if (0.0f != *Setting[e_Mod1Rate])
            {
                tS = Filter_Calc_BiQuad(tS, channel, &filMod1[0]); //R4.00 Apply Freq Offset filter.
                //tS *= 1.0f - (*Setting[e_Mod4Foff] * .8f);          //R4.00 Try to adjust gain for new filter.
            }
        }
        else
        {
            if (0.0f != *Setting[e_Mod1Rate]) tS = Filter_Calc_BiQuad(tS, channel, &filMod1[1]);
            if (.999f < *Setting[e_Mod1Mix])
                depth = 0;
            else
                depth = depth / 2;
        }
    }
    if (.0f < *Setting[e_Mod1Depth])
    {
        if (channel == 1)
        {
            if (0.0f != *Setting[e_Mod1Rate])
            {
                tS = Filter_Calc_BiQuad(tS, channel, &filMod1[0]); //R4.00 Apply Freq Offset filter.
                //tS *= 1.0f - (*Setting[e_Mod4Foff] * .8f);          //R4.00 Try to adjust gain for new filter.
            }
        }
        else
        {
            if (0.0f != *Setting[e_Mod1Rate]) tS = Filter_Calc_BiQuad(tS, channel, &filMod1[1]);
            if (.999f < *Setting[e_Mod1Mix])
                depth = 0;
            else
                depth = depth / 2;
        }
    }

    //R4.00 Apply TONE filter and then store the new sample in Delay Ring buffer. 
    float LP = (*Setting[e_Mod1LP] * *Setting[e_Mod1LP]) + .01f;
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tS * LP) + (Mod1_B_Last[channel] * (1.0f - LP));
    Mod1_B_Last[channel] = Mod1_B[channel][Mod1_B_Ring1[channel]];

    //R5.00 Calc rotating index.
    int idx = (Mod1_B_Ring1[channel] - depth) & 0x0FFF;
    //if (idx < 0) //idx = idx + 4096;

    //R5.00 Update ring buffer position. 
    Mod1_B_Ring1[channel] = (Mod1_B_Ring1[channel] + 1) & 0x0FFF;

    //R4.00 Apply clean/effect mix and effect balance.
    tS = (tSample * (1.0f - *Setting[e_Mod1Mix])) + (Mod1_B[channel][idx] * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];

    return tS * 4.0f * *Setting[e_Mod1Vol];
}



float MakoDist01AudioProcessor::Mako_FX_WideLoad(float tSample, int channel)
{    
    int depth = 0; // = *Setting[e_Mod1Depth] * 4000.0f;
    float tS = tSample;
    
    //R4.00 Apply stereo filter and delays based on channel and RATE.
    if (*Setting[e_Mod1Depth] < .499f)
    {
        depth = (.5f - *Setting[e_Mod1Depth]) * 8000.0f;
        if (channel == 0)
        {
            if (0.0f < *Setting[e_Mod1Rate])
            {
                tS = Filter_Calc_BiQuad(tS, channel, &filMod1[0]);
                //tS *= 1.0f - (*Setting[e_Mod1Rate] * .8f);
            }
        }
        else
        {
            if (0.0f < *Setting[e_Mod1Rate]) tS = Filter_Calc_BiQuad(tS, channel, &filMod1[1]);
            if (.999f < *Setting[e_Mod1Mix])
                depth = 0;
            else
                depth = depth / 2;
        }
    }
    else if (.501f < *Setting[e_Mod1Depth])
    {
        depth = (*Setting[e_Mod1Depth] - .5f) * 8000.0f;
        if (channel == 1)
        {
            if (0.0f < *Setting[e_Mod1Rate])
            {
                tS = Filter_Calc_BiQuad(tS, channel, &filMod1[0]);
                //tS *= 1.0f - (*Setting[e_Mod1Rate] * .8f);
            }
        }
        else
        {
            if (0.0f < *Setting[e_Mod1Rate]) tS = Filter_Calc_BiQuad(tS, channel, &filMod1[1]);
            if (.999f < *Setting[e_Mod1Mix])
                depth = 0;
            else
                depth = depth / 2;
        }
    }

    //R1.00 Store new sample in Ring buffer. 
    float LP = (*Setting[e_Mod1LP] * *Setting[e_Mod1LP]) + .01f;
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tS * LP) + (Mod1_B_Last[channel] * (1.0f - LP));
    Mod1_B_Last[channel] = Mod1_B[channel][Mod1_B_Ring1[channel]];

    //R1.00 Calc rotating index.
    int idx = Mod1_B_Ring1[channel] - depth;
    if (idx < 0) idx = idx + Mod1_B_Ring1_Max[channel];

    //R1.00 Update ring buffer position. 
    Mod1_B_Ring1[channel]++;
    if (Mod1_B_Ring1_Max[channel] < Mod1_B_Ring1[channel]) Mod1_B_Ring1[channel] = 0;

    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (Mod1_B[channel][idx] * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];    
}

float MakoDist01AudioProcessor::Mako_FX_MoPhoSyn(float tSample, int channel)
{
    float tS = tSample;
    float tS2 = tSample;
    float tPitchInc;
    Mod1_Peak[channel] *= RATI20ms; //R4.00 Was .995
    if (Mod1_Peak[channel] < abs(tS)) Mod1_Peak[channel] = abs(tS);

    //R2.17 Update our Sample Count.
    Mod1_PitchCnt[channel]++;

    //R2.17 Low Pass filter on incoming signal. 
    tS = (tS * .01f) + (Mod1_B_Last[channel] * .99f);

    //R2.17 Find Rising Edge. Update Pitch change rate. Store last Sample value.
    if ((Mod1_B_Last[channel] < 0.0f) && (0.0f < tS))
    {
        tPitchInc = PI2 / Mod1_PitchCnt[channel];

        //R2.17 Blend new pitch with old for Glissando. PI2 = 6.263
        if ((.1f < tPitchInc) && (Mod1_PitchInc[channel] < .1f))
            Mod1_PitchInc[channel] = tPitchInc;
        else
            Mod1_PitchInc[channel] = (Mod1_PitchInc[channel] * *Setting[e_Mod1Rate]) + (tPitchInc * (1.0f - *Setting[e_Mod1Rate]));

        Mod1_PitchCnt[channel] = 0; //R2.17 Reset our sample counter.
    }
    Mod1_B_Last[channel] = tS;

    //R2.17 Increment our sig gen and limit range to 0.0 - (X*PI)
    Mod1_Sin[channel] += Mod1_PitchInc[channel];
    if (PI4 < Mod1_Sin[channel]) Mod1_Sin[channel] -= PI4;
    
    //R2.17 Create the SIN wave gen signal. LPI = int(LP * 10)
    switch (Mod1_LPI)
    {
    case 1:tS2 = (sinf(Mod1_Sin[channel]) + sinf(Mod1_Sin[channel] * 2.0f)); break;
    case 2:tS2 = .75f * ((cosf(Mod1_Sin[channel]) + sinf(Mod1_Sin[channel] * 2.0f) + sinf(Mod1_Sin[channel] * 1.5833333f))); break;
    case 3: (0.0f < sinf(Mod1_Sin[channel])) ? tS2 = .5f : tS2 = -.5f;   break;
    case 4:
        (0.0f < sinf(Mod1_Sin[channel])) ? tS2 = 1.0f : tS2 = -1.0f;
        tS2 += sinf(Mod1_Sin[channel] * 4.0f);
        tS2 *= .333f;
        break;
    case 5:tS2 = sinf(Mod1_Sin[channel]) + sinf(Mod1_Sin[channel] * 1.5833333f); break;
    case 6:tS2 = .5f * (sinf(Mod1_Sin[channel])) + ((Mod1_Sin[channel] * 2.0f) * .1f); break;
    case 7:tS2 = sinf(Mod1_Sin[channel] * 2.0f) + (sinf(Mod1_Sin[channel] * 4.0f) * .1f); break;
    case 8:tS2 = sinf(Mod1_Sin[channel]) + (sinf(Mod1_Sin[channel] * 2.0f) * .1f); break;
    case 9:tS2 = sinf(Mod1_Sin[channel] * .5f) + (sinf(Mod1_Sin[channel] * 4.0f) * .1f); break;
    
    //R2.17 Use for Case 0 and 10.
    default: tS2 = 1.5f * sinf(Mod1_Sin[channel]); break;
    }
    
    //R2.17 Scale the volume to our peak vol.
    tS2 *= Mod1_Peak[channel] * 10.0f;
    //tS2 *= .25f;

    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tS2 * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}

float MakoDist01AudioProcessor::Mako_FX_MoMoSyn(float tSample, int channel)
{
    float tS = tSample;
    float tS2 = tSample;

    Mod1_Peak[channel] *= RATI20ms; //R4.00 Was .995
    if (Mod1_Peak[channel] < abs(tS)) Mod1_Peak[channel] = abs(tS);

    //R2.17 Update our Sample Count.
    Mod1_PitchCnt[channel]++;

    //R2.17 Low Pass filter on incoming signal. 
    tS = Filter_Calc_BiQuad(tS, channel, &Mod1_Filt01);
    tS = Filter_Calc_BiQuad(tS, channel, &Mod1_Filt02);

    //R2.17 Find Rising Edge. Update Pitch change rate. Store last Sample value.
    if ((Mod1_B_Last[channel] < 0.0f) && (0.0f < tS))
    {
        //R2.17 Blend new pitch with old for Glissando. PI2 = 6.263
        Mod1_PitchInc[channel] = (Mod1_PitchInc[channel] * *Setting[e_Mod1Rate]) + ((SYN_MoMo1_Len / (2.0f * Mod1_PitchCnt[channel])) * (1.0f - *Setting[e_Mod1Rate]));
        Mod1_PitchCnt[channel] = 0; //R2.17 Reset our sample counter.
    }
    Mod1_B_Last[channel] = tS;

    //R2.17 Increment our sig gen and limit range to 0.0 - SYN_SampleLen
    Mod1_Sin[channel] += Mod1_PitchInc[channel];
    if (SYN_MoMo1_Len < Mod1_Sin[channel]) Mod1_Sin[channel] -= SYN_MoMo1_Len;

    tS2 = SYN_MoMo1[int(Mod1_Sin[channel])];
    
    //R2.17 Scale the volume to our peak vol.
    tS2 *= Mod1_Peak[channel] * 10.0f;

    //R2.18 TONE - Low Pass Filter.
    tS2 = (Mod1_B_Last2[channel] * (1.0f - *Setting[e_Mod1LP])) + (tS2 * *Setting[e_Mod1LP]);
    Mod1_B_Last2[channel] = tS2;

    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tS2 * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}

float MakoDist01AudioProcessor::Mako_FX_SammySyn(float tSample, int channel)
{
    float tS = tSample;
    float tS2 = tSample;

    if (!Mod1_KeyDown[channel])
    {
        if (.01f < Mod1_Avg[channel])
        {
            Mod1_KeyDown[channel] = true;
            Mod1_Sin[channel] = 0;           
        }
    }

    Mod1_Avg[channel] = (Mod1_Avg[channel] * RATI100ms) + (abs(tSample) * RAT100ms);
    
    if (1600.0f < Mod1_Sin[channel])
    {
        if (Mod1_Avg[channel] < (*Setting[e_Mod1Depth] * *Setting[e_Mod1Depth] * *Setting[e_Mod1Depth])) Mod1_KeyDown[channel] = false;
    }
    
    Mod1_Avg[channel] *= RATI100ms;
    Mod1_Peak[channel] *= RATI20ms; //R4.00 Was .995
    if (Mod1_Peak[channel] < abs(tS))
    {
        Mod1_Peak[channel] = abs(tS);        
    }

    //R2.17 Update our Sample Count.
    Mod1_PitchCnt[channel]++;

    //R2.17 Low Pass filter on incoming signal. 
    tS = Filter_Calc_BiQuad(tS, channel, &Mod1_Filt01);
    tS = Filter_Calc_BiQuad(tS, channel, &Mod1_Filt02);

    //R2.17 Find Rising Edge. Update Pitch change rate. Store last Sample value.
    if ((Mod1_B_Last[channel] < 0.0f) && (0.0f < tS))
    {
        //R2.17 Blend new pitch with old for Glissando. PI2 = 6.263
        Mod1_PitchInc[channel] = (Mod1_PitchInc[channel] * *Setting[e_Mod1Rate]) + ((218.181818f / Mod1_PitchCnt[channel]) * (1.0f - *Setting[e_Mod1Rate]));
        Mod1_PitchCnt[channel] = 0; //R2.17 Reset our sample counter.
    }
    Mod1_B_Last[channel] = tS;

    //R2.17 Increment our sig gen and limit range to 0.0 - SYN_SampleLen
    Mod1_Sin[channel] += Mod1_PitchInc[channel];
    if (SYN_Sammy1_Len < Mod1_Sin[channel]) Mod1_Sin[channel] = 0;
        
    tS2 = SYN_Sammy1[int(Mod1_Sin[channel])];

    //R2.17 Scale the volume to our peak vol.
    tS2 *= Mod1_Peak[channel];

    //R2.18 TONE - Low Pass Filter.
    tS2 = (Mod1_B_Last2[channel] * (1.0f - *Setting[e_Mod1LP])) + (tS2 * *Setting[e_Mod1LP]);
    Mod1_B_Last2[channel] = tS2;

    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tS2 * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}

float MakoDist01AudioProcessor::Mako_FX_HarpySyn(float tSample, int channel)
{
    float tS = tSample;
    float tS2 = tSample;
    float NewPitch;
    float LP = .1f + (*Setting[e_Mod1LP] * .9f);

    if (!Mod1_KeyDown[channel])
    {
        if (.001f < Mod1_Avg[channel])
        {
            Mod1_KeyDown[channel] = true;                                          //We are playing a note. 
            Mod1_PolyDown[channel][Mod1_PolyVoiceNext[channel]] = 1;                //Selected but waiting to start playing when we get RATE.
            Mod1_PolySample[channel][Mod1_PolyVoiceNext[channel]] = 0;              //Reset Play position.
            Mod1_Sin[channel] = 0;                                                 //Count samples from KEY DOWN.
        }
    }
    
    //R2.17 Calc AVG volume. Then Check to see if we are done playing this note.
    Mod1_Avg[channel] = (Mod1_Avg[channel] * RATI100ms) + (abs(tSample) * RAT100ms);
    Mod1_Sin[channel]++;
    if (800.0f < Mod1_Sin[channel])
    {
        Mod1_Sin[channel] = 0.0f;
        if (Mod1_Avg[channel] < .0009f) Mod1_KeyDown[channel] = false;               //R2.17 .0009 is Note cutoff value.
    }

    Mod1_Avg[channel] *= RATI100ms;
    Mod1_Peak[channel] *= RATI20ms; //R4.00 Was .995
    if (Mod1_Peak[channel] < abs(tS)) Mod1_Peak[channel] = abs(tS);
        
    //R2.17 Low Pass filter on incoming signal. 
    tS = Filter_Calc_BiQuad(tS, channel, &Mod1_Filt01);
    tS = Filter_Calc_BiQuad(tS, channel, &Mod1_Filt02);

    //R2.17 Update our Sample Count.
    Mod1_PitchCnt[channel]++;

    //R2.17 Find Rising Edge Zero crossing. Update Pitch change rate. Store last Sample value.
    if ((Mod1_B_Last[channel] < 0.0f) && (0.0f < tS))
    {
        NewPitch = 218.1818f / float(Mod1_PitchCnt[channel]);
        NewPitch = Mako_FX_PitchRateQuantize(NewPitch);

        //R2.17 Blend new pitch with old for Glissando. Samples should be 220 Hz. 220Hz@48kHz = 218.18 Counts.
        if (Mod1_KeyDown[channel])
        {
            //if (.1f < abs(NewPitch - Mod_PitchInc[channel]))
                Mod1_PitchInc[channel] = NewPitch;
            //else
            //    Mod1_PitchInc[channel] = (Mod_PitchInc[channel] * .6f) + (NewPitch * .4f);
        }
        
        //R2.17 Reset our sample counter.
        Mod1_PitchCnt[channel] = 0;

        //R2.17 We have voice ready to be used. Store current voice first.
        if ((Mod1_PolyDown[channel][Mod1_PolyVoiceNext[channel]] == 1)) // && (.25f < Mod_PitchInc[channel]) && (Mod_PitchInc[channel] < 1.001f))
        {   
            Mod1_PolyVCount[channel] = 0;                                            //R2.17 Reset our pitch finder count.
            Mod1_PolyVoiceCurr[channel] = Mod1_PolyVoiceNext[channel];                //R2.17 Set the CURRENT pitch finding voice.
            Mod1_PolyVol[channel][Mod1_PolyVoiceNext[channel]] = 1.0f;                //R2.17 reset the VOICE volume.

            Mod1_PolyVoiceNext[channel]++;                                           //R2.17 Increment to the next VOICE, this one is in use now.
            if (15 < Mod1_PolyVoiceNext[channel]) Mod1_PolyVoiceNext[channel] = 0;    //R2.17 16 voice max (for now).        
        }

        //R2.17 Assign current PITCH to the voice waiting to be played. Only adjust pitch 8 times.
        if ((0 < Mod1_PolyDown[channel][Mod1_PolyVoiceCurr[channel]]) && (Mod1_PolyVCount[channel] < 8))
        {
            Mod1_PolyVCount[channel]++;
            Mod1_PolyDown[channel][Mod1_PolyVoiceCurr[channel]] = 2;                     //We are ready to start playing.
            Mod1_PolyInc[channel][Mod1_PolyVoiceCurr[channel]] = Mod1_PitchInc[channel];
        }
    }
    Mod1_B_Last[channel]= tS;

    //R2.17 If the VOICE is active, move thru the sample at the correct pitch/rate.
    tS2 = 0.0f;
    for (int t = 0; t < 16; t++)
    {
        if (Mod1_PolyDown[channel][t] == 2)
        {
            Mod1_PolySample[channel][t] += Mod1_PolyInc[channel][t];
            if (SYN_Harpy1_Len < Mod1_PolySample[channel][t])
            {
                Mod1_PolySample[channel][t] = 0;
                Mod1_PolyDown[channel][t] = 0;
                Mod1_PolyInc[channel][t] = 0.0f;
            }

            //R2.17 Gather the AUDIO from the 16 voices.
            tS2 += (SYN_Harpy1[int(Mod1_PolySample[channel][t])] * Mod1_PolyVol[channel][t]);
            
            //R2.17 DECAY - Adjust Vol based on Sustain value (RATE).
            Mod1_PolyVol[channel][t] = (1.0f - (Mod1_PolySample[channel][t] / (SYN_Harpy1_Len * (*Setting[e_Mod1Depth] + .01f))));
            if (Mod1_PolyVol[channel][t] < 0.0f) Mod1_PolyVol[channel][t] = 0.0f;
        }
    }

    //R2.17 Tone control.
    tS2 = (Mod1_B_Last2[channel] * (1.0f - LP)) + (tS2 * LP);
    Mod1_B_Last2[channel] = tS2;

    //R2.17 Final Output.
    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + ((tS2 * .2f) * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}

//R5.00 ROTOBOX Mod Rotating Stereo effect.
float MakoDist01AudioProcessor::Mako_FX_RotoBox(float tSample, int channel)
{
    //VAR1 0 - Up Rate
    //VAR1 1 - Down Rate
    float TempS;    
    float tS = tSample;

    //R4.00 Update the WAVE position.
    Mod1_Wave[channel] += Mod1_Wave_Ramp[channel];

    //R5.00 Change the rate if needed. Rates are preCalc in setup.
    if (Mod1_Wave[channel] < -.99f)
        Mod1_Wave_Ramp[channel] = Mod1_Var[0][0];
    else if (.99f < Mod1_Wave[channel])
        Mod1_Wave_Ramp[channel] = Mod1_Var[0][1];
    
    //R5.00 Scale how hard we hit the On/Off sections.
    TempS = .5f + (Mod1_Wave[channel] * *Setting[e_Mod1Depth] * 5.0f);
    if (.98f < TempS)
        TempS = .98f;
    else if (TempS < .02f)
        TempS = .02f;

    //R5.00 Invert Channel 1 (Right).
    if (channel) TempS = 1.0f - TempS;

    //R5.00 Apply gain to the trem effect.
    tS = .15f * tanhf(tSample * (TempS * 10.0f * *Setting[e_Mod1LP]));
    
    TempS = (tSample * (1.0f - *Setting[e_Mod1Mix])) + ((tS *  *Setting[e_Mod1Mix]) * Mod2_BalLR[channel]);

    return TempS * 2.0f;
}

//R5.00 MINI ECHO - Mod 1 - Delay/Echo effect.
float MakoDist01AudioProcessor::Mako_FX_MiniEcho(float tSample, int channel)
{   //R5.00 RATE = Offset
    //R5.00 DEPTH = Room Size
    //R5.00 TONE = Repeats 
    float tS = tSample;
    float tS_Delay;

    int idx = Mod1_B_Ring1[channel];

    tS_Delay = Mod1_B[channel][idx] * *Setting[e_Mod1Mix];

    //R5.00 Get the final Sample/Delay mix.
    tS = (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tS_Delay * Mod1_BalLR[channel]);

    //R5.00 Write the new sample/echo into the delay buffer.
    tS_Delay = (tSample + (Mod1_B[channel][idx] * *Setting[e_Mod1LP])) * .5f;
    
    //R5.00 Write the new Delay into the buffer.
    Mod1_B[channel][idx] = tS_Delay;

    //R1.00 Update echo ring buffer position. 
    Mod1_B_Ring1[channel]++;
    if (Mod1_BufferEnd[channel] < Mod1_B_Ring1[channel]) Mod1_B_Ring1[channel] = 0;

    return tS;
}

//R5.00 MINI VERB - Mod 1 - Reverb effect.
float MakoDist01AudioProcessor::Mako_FX_MiniVerb(float tSample, int channel)
{
    //R5.00 RATE = Repeat
    //R5.00 DEPTH = Room Size
    //R5.00 TONE = Tone
    float tS = tSample;
    float tSVerb;
    int idx;

    //R5.00 Store the new sample in the Delay Ring buffer.
    //tSVerb = tSample;    
    for (int t = 0; t < 8; t++)
    {
        idx = (Mod1_B_Ring1[channel] + Mod1_iVar[channel][t]);
        if (Mod1_BufferEnd[channel] < idx) idx = idx - Mod1_BufferEnd[channel];

        //tSVerb = (tSVerb + Mod1_B[channel][idx]) * .5f;
        Mod1_B[channel][idx] = tS - (Mod1_B[channel][idx] * *Setting[e_Mod1Rate]);
    }
    
    //R5.00 Apply Low Pass to VERB.
    tSVerb = (Mod1_B[channel][Mod1_B_Ring1[channel]] * *Setting[e_Mod1LP]) + (Mod1_B_Last[channel] * (1.0f - *Setting[e_Mod1LP]));
    Mod1_B_Last[channel] = tSVerb;

    //R5.00 Store the new sample in the Delay Ring buffer.    
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tS + tSVerb) * .5f;
       
    //R5.00 Apply clean/effect mix and effect balance.
    tS = (tSample * (1.0f - *Setting[e_Mod1Mix])) + (Mod1_B[channel][Mod1_B_Ring1[channel]] * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
        
    //R5.00 Update ring buffer position.
    Mod1_B_Ring1[channel]++;
    if (Mod1_BufferEnd[channel] < Mod1_B_Ring1[channel]) Mod1_B_Ring1[channel] = Mod1_B_Ring1[channel] - Mod1_BufferEnd[channel];

    return tS; 
}

//R5.00 AMBIENCE A - Mod 1 - Room Reverb effect.
float MakoDist01AudioProcessor::Mako_FX_AmbienceA(float tSample, int channel)
{
    //R5.00 RATE = Repeat
    //R5.00 DEPTH = Room Size
    //R5.00 TONE = Tone
    float tS = tSample;
    float tSVerb = 0;
    int idx;

    //R5.00 Store the new sample in the Delay Ring buffer. Repeat value is in MODxLP.
    tSVerb = tSample;
    for (int t = 0; t < 8; t++)
    {
        idx = (Mod1_B_Ring1[channel] + Mod1_iVar[channel][t]);
        if (Mod1_BufferEnd[channel] < idx) idx = idx - Mod1_BufferEnd[channel];

        tSVerb = (tSVerb + Mod1_B[channel][idx]) * .5f;
        Mod1_B[channel][idx] = tS + (tSVerb * *Setting[e_Mod1LP]);
    }

    //R5.00 Apply Low Pass to Verb.
    tSVerb = (tSVerb * *Setting[e_Mod1LP]) + (Mod1_B_Last[channel] * (1.0f - *Setting[e_Mod1LP]));
    Mod1_B_Last[channel] = tSVerb;

    //R5.00 Store the new sample in the Delay Ring buffer. Repeat value is in MODxLP.
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tS + (tSVerb * *Setting[e_Mod1Rate])) * .5f;
    
    //R5.00 Update ring buffer position.
    Mod1_B_Ring1[channel]++;
    if (Mod1_BufferEnd[channel] < Mod1_B_Ring1[channel]) Mod1_B_Ring1[channel] = Mod1_B_Ring1[channel] - Mod1_BufferEnd[channel];

    //R5.00 Apply clean/effect mix and effect balance.
    tS = (tSample * (1.0f - *Setting[e_Mod1Mix])) + (Mod1_B[channel][Mod1_B_Ring1[channel]] * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];

    return tS; 
}

//R5.00 AMBIENCE B - Mod 1 - Room Reverb effect.
float MakoDist01AudioProcessor::Mako_FX_AmbienceB(float tSample, int channel)
{
    //R5.00 RATE = Repeat
    //R5.00 DEPTH = Room Size
    //R5.00 TONE = Tone
    float tS = tSample;
    float tSVerb = 0;
    int idx;

    //R5.00 Store the new sample in the Delay Ring buffer. Repeat value is in MODxLP.
    tSVerb = tSample;
    for (int t = 0; t < 4; t++)
    {
        idx = (Mod1_B_Ring1[channel] + Mod1_iVar[channel][t]);
        if (Mod1_BufferEnd[channel] < idx) idx = idx - Mod1_BufferEnd[channel];

        tSVerb = (tSVerb + Mod1_B[channel][idx]) * .5f;
        Mod1_B[channel][idx] = tS + (tSVerb * *Setting[e_Mod1Rate]);
    }

    //R5.00 Store the new sample in the Delay Ring buffer. Repeat value is in MODxLP.
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tS + (Mod1_B[channel][Mod1_B_Ring1[channel]] * *Setting[e_Mod1Rate])) * .5f;

    //R5.00 Apply clean/effect mix and effect balance.
    tS = (tSample * (1.0f - *Setting[e_Mod1Mix])) + (Mod1_B[channel][Mod1_B_Ring1[channel]] * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
    
    //R5.00 TONE - Apply Low pass to the whole signal.
    tS = (tS * *Setting[e_Mod1LP]) + (Mod1_B_Last[channel] * (1.0f - *Setting[e_Mod1LP]));
    Mod1_B_Last[channel] = tS;

    //R5.00 Update ring buffer position.
    Mod1_B_Ring1[channel]++;
    if (Mod1_BufferEnd[channel] < Mod1_B_Ring1[channel]) Mod1_B_Ring1[channel] = Mod1_B_Ring1[channel] - Mod1_BufferEnd[channel];

    return tS;
}

float MakoDist01AudioProcessor::Mako_FX_VideoGame1(float tSample, int channel)
{
    float LP = *Setting[e_Mod1LP];
    if (LP < .001f) LP = .01f;

    //R1.00 Store new sample in Ring buffer. 
    Mod1_B[channel][Mod1_B_Ring1[channel]] = (tSample * LP) + (Mod1_B_Last[channel] * (1.0f - LP));
    Mod1_B_Last[channel] = Mod1_B[channel][Mod1_B_Ring1[channel]];

    //R1.00 Update our rotating index.
    Mod1_B_Idx2[channel] += Mod1_Var[0][channel]; //R2.00 .25 = 5th, .375 = Maj 3rd, .5 = Octave. 
    int idx = Mod1_B_Ring1[channel] - int(Mod1_B_Idx2[channel]);
    idx = idx & 0x3FFF;
    
    //R5.00 Play each note for a period then switch to the next.
    if ((Mod1_iVar[channel][1] < Mod1_B_Idx2[channel])) // && (abs(tSample) < .0001f))
    {
        Mod1_B_Idx2[channel] = 0.0f;
        Mod1_B_Fac[channel] = .1f;                 //R5.00 Smoothing value. Lower = smoother.
        Mod1_B_tS[channel] = Mod1_B[channel][idx]; //R2.00 Store sample to blend transitions.

        //R5.00 Increment the current Video Game Def setup.
        Mod1_iVar[channel][0]++;
        if (VideoGameDef1.cnt < Mod1_iVar[channel][0]) Mod1_iVar[channel][0] = 0;
       
        //R5.00 Set the oscillating vars.
        int t = Mod1_iVar[channel][0];
        Mod1_Var[0][channel] = VideoGameDef1.Rate[t];
        Mod1_iVar[channel][1] = VideoGameDef1.Depth[t];
    }

    //R1.00 Update ring buffer position. 
    Mod1_B_Ring1[channel]++;
    Mod1_B_Ring1[channel] = Mod1_B_Ring1[channel] & 0x3FFF;
    
    //R2.00 Smooth transitions from end to start of buffer to remove clicks and pops.
    float tS2 = Mod1_B[channel][idx];
    if (Mod1_B_Fac[channel] < .99f)
    {
        Mod1_B_Fac[channel] += .005f;
        if (.99f < Mod1_B_Fac[channel]) Mod1_B_Fac[channel] = 1.0f;
        tS2 = (tS2 * Mod1_B_Fac[channel]) + (Mod1_B_tS[channel] * (1.0f - Mod1_B_Fac[channel]));
    }

    return (tSample * (1.0f - *Setting[e_Mod1Mix])) + (tS2 * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}

//R5.00 Double Chorus - Double Rainbow
float MakoDist01AudioProcessor::Mako_FX_DoubleChorus1(float tSample, int channel)
{
    //VAR1 0 = Up/Down rate
    //Var1 0 = Volume
    float tS;
    float idxf;  //R5.00 Get fractional value (x.12345).
    int idx;     //R5.00 Array indexes to interpolate between.
    int idx2;
    float tS_Mod1;
    float tS_Mod2;
    float idxDiff;

    //R1.00 Store new sample in Ring buffer. 
    Mod1_B[channel][Mod1_B_Ring1[channel]] = tSample;

    //****************************************************************************
    //R5.00 Calc modulating index and the next sample to interpolate with.
    idxf = Mod1_B_Ring1[channel] - Mod1_B_Offset1[channel];
    idx = int(idxf);
    idxDiff = idxf - idx;      //R5.00 Get the remainder/remove the integer portion.
    idx = idx & 0x07FF;        //R5.00 Could use if (idx < 0) idx = idx + 2048;    
    idx2 = (idx - 1) & 0x07FF; //R5.00 Could use if (idx2 < 0) idx2 = idx2 + 2048;

    //R5.00 Interpolate between samples to remove crackle/disconinuity in modulated signal.
    tS_Mod1 = (Mod1_B[channel][idx] * idxDiff) + (Mod1_B[channel][idx2] * (1.0f - idxDiff));
    //****************************************************************************

    //****************************************************************************
    //R5.00 Calc modulating index and the next sample to interpolate with.
    idxf = Mod1_B_Ring1[channel] - Mod1_B_Offset2[channel];
    idx = int(idxf);
    idxDiff = idxf - idx;      //R5.00 Get the remainder/remove the integer portion.
    idx = idx & 0x07FF;        //R5.00 Could use if (idx < 0) idx = idx + 2048;    
    idx2 = (idx - 1) & 0x07FF; //R5.00 Could use if (idx2 < 0) idx2 = idx2 + 2048;

    //R5.00 Interpolate between samples to remove crackle/disconinuity in modulated signal.
    tS_Mod2 = (Mod1_B[channel][idx] * idxDiff) + (Mod1_B[channel][idx2] * (1.0f - idxDiff));
    //****************************************************************************

    //R5.00 Get the final output sample. Sample mixed with Modulated sample.
    tS = (tSample * (1.0f - *Setting[e_Mod1Mix])) + (((tS_Mod1 + tS_Mod2) * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel]);

    //****************************************************
    //R1.00 Update our rotating index.
    Mod1_B_Offset1[channel] *= Mod1_B_Rate1[channel]; // (1.0f + (Mod1_B_Rate1[channel] * *Setting[e_Mod1Rate]));

    //R5.00 Alter our delay direction if needed.
    if (Mod1_B_Offset1[channel] < Mod1_B_Offset_Min[channel])
        Mod1_B_Rate1[channel] = Mod1_Var[0][0];
    else if (Mod1_B_Offset_Max[channel] < Mod1_B_Offset1[channel])
        Mod1_B_Rate1[channel] = Mod1_Var[0][1];
    //****************************************************

    //****************************************************
    //R1.00 Update our rotating index.
    Mod1_B_Offset2[channel] *= Mod1_B_Rate2[channel]; // (1.0f + (Mod1_B_Rate2[channel] * *Setting[e_Mod1Rate]));

    //R5.00 Alter our delay direction if needed.
    if (Mod1_B_Offset2[channel] < Mod1_B_Offset_Min[channel])
        Mod1_B_Rate2[channel] = Mod1_Var[1][0];
    else if (Mod1_B_Offset_Max[channel] < Mod1_B_Offset2[channel])
        Mod1_B_Rate2[channel] = Mod1_Var[1][1];
    //****************************************************

    //R5.00 Update ring buffer position. Use 7FF bit mask to keep values between 0-2047.
    Mod1_B_Ring1[channel] = (Mod1_B_Ring1[channel] + 1) & 0x07FF;

    if (1.0f < abs(tS))
        tS = tS;

    return tS;
}


/*
float MakoDist01AudioProcessor::Mako_FX_UpDnChorus(float tSample, int channel)
{
    float tRate = (1.0f - *Setting[e_Mod1Rate]) * 2.0f;

    //R1.00 Store new sample in Ring buffer. 
    Modulate_B[channel][Modulate_B_Ring1[channel]] = tSample;

    //R1.00 Update our rotating index.
    Modulate_B_Idx2[channel] += Modulate_B_Rate[channel];
    int idx = Modulate_B_Ring1[channel] - int(Modulate_B_Idx2[channel]);
    if (idx < 0) idx = idx + int(12000.0f * tRate);

    // + Higher = lower pitch. 
    // - Higher = higher pitch 
    // .25 = Low 5th
    // .50 = Oct down
    //-.50 = Up 5th 
    //-1.0 = Oct Up

    if (Modulate_B_Idx2[channel] < 1)
    {
        if (*Setting[e_Mod1Depth] < .0001f)
            Modulate_B_Rate[channel] = .01f;
        else
            Modulate_B_Rate[channel] = *Setting[e_Mod1Depth] * .01f;
    }        
        
    if ((8000 * tRate) < Modulate_B_Idx2[channel])
    {
        if (*Setting[e_Mod1LP] < .0001f)
            Modulate_B_Rate[channel] = -.01f;
        else
            Modulate_B_Rate[channel] = *Setting[e_Mod1LP] * .01f;
    }

    //R1.00 Update ring buffer position. 
    Modulate_B_Ring1[channel]++;
    if ((12000 * tRate) < Modulate_B_Ring1[channel]) Modulate_B_Ring1[channel] = 0;

    return (tSample * (1 - *Setting[e_Mod1Mix])) + (Modulate_B[channel][idx] * *Setting[e_Mod1Mix]) * Mod1_BalLR[channel];
}
*/

float MakoDist01AudioProcessor::Mako_FX_HarpySyn2(float tSample, int channel)
{
    float tS = tSample;
    float tS2 = tSample;
    float NewPitch;
    float LP = .1f + (*Setting[e_Mod2LP] * .9f);

    if (!Mod2_KeyDown[channel])
    {
        if (.001f < Mod2_Avg[channel])
        {
            Mod2_KeyDown[channel] = true;                                          //We are playing a note. 
            Mod2_PolyDown[channel][Mod2_PolyVoiceNext[channel]] = 1;               //Selected but waiting to start playing when we get RATE.
            Mod2_PolySample[channel][Mod2_PolyVoiceNext[channel]] = 0;             //Reset Play position.
            Mod2_Sin[channel] = 0;                                                 //Count samples from KEY DOWN.
        }
    }

    //R2.17 Calc AVG volume. Then Check to see if we are done playing this note.
    Mod2_Avg[channel] = (Mod2_Avg[channel] * RATI100ms) + (abs(tSample) * RAT100ms);
    Mod2_Sin[channel]++;
    if (800 < Mod2_Sin[channel])
    {
        Mod2_Sin[channel] = 0.0f;
        if (Mod2_Avg[channel] < .0009f) Mod2_KeyDown[channel] = false;               //R2.17 .0009 is Note cutoff value.
    }

    Mod2_Avg[channel] *= RATI100ms;
    Mod2_Peak[channel] *= RATI20ms; //R4.00 was .995
    if (Mod2_Peak[channel] < abs(tS))
        Mod2_Peak[channel] = abs(tS);

    //R2.17 Low Pass filter on incoming signal. 
    tS = Filter_Calc_BiQuad(tS, channel, &Mod2_Filt01);
    tS = Filter_Calc_BiQuad(tS, channel, &Mod2_Filt02);

    //R2.17 Update our Sample Count.
    Mod2_PitchCnt[channel]++;

    //R2.17 Find Rising Edge Zero crossing. Update Pitch change rate. Store last Sample value.
    if ((Mod2_B_Last[channel] < 0.0f) && (0.0f < tS))
    {
        NewPitch = 218.1818f / float(Mod2_PitchCnt[channel]);
        NewPitch = Mako_FX_PitchRateQuantize(NewPitch);

        //R2.17 Blend new pitch with old for Glissando. Samples should be 220 Hz. 220Hz@48kHz = 218.18 Counts.
        if (Mod2_KeyDown[channel])
        {            
            Mod2_PitchInc[channel] = NewPitch;            
        }

        //R2.17 Reset our sample counter.
        Mod2_PitchCnt[channel] = 0;

        //R2.17 We have voice ready to be used. Store current voice first.
        if ((Mod2_PolyDown[channel][Mod2_PolyVoiceNext[channel]] == 1)) // && (.25f < Mod_PitchInc[channel]) && (Mod_PitchInc[channel] < 1.001f))
        {
            Mod2_PolyVCount[channel] = 0;                                             //R2.17 Reset our pitch finder count.
            Mod2_PolyVoiceCurr[channel] = Mod2_PolyVoiceNext[channel];                //R2.17 Set the CURRENT pitch finding voice.
            Mod2_PolyVol[channel][Mod2_PolyVoiceNext[channel]] = 1.0f;                //R2.17 reset the VOICE volume.

            Mod2_PolyVoiceNext[channel]++;                                            //R2.17 Increment to the next VOICE, this one is in use now.
            if (15 < Mod2_PolyVoiceNext[channel]) Mod2_PolyVoiceNext[channel] = 0;    //R2.17 16 voice max (for now).        
        }

        //R2.17 Assign current PITCH to the voice waiting to be played. Only adjust pitch 8 times.
        if ((0 < Mod2_PolyDown[channel][Mod2_PolyVoiceCurr[channel]]) && (Mod2_PolyVCount[channel] < 8))
        {
            Mod2_PolyVCount[channel]++;
            Mod2_PolyDown[channel][Mod2_PolyVoiceCurr[channel]] = 2;                     //We are ready to start playing.
            Mod2_PolyInc[channel][Mod2_PolyVoiceCurr[channel]] = Mod2_PitchInc[channel];
        }
    }
    Mod2_B_Last[channel] = tS;

    //R2.17 If the VOICE is active, move thru the sample at the correct pitch/rate.
    tS2 = 0.0f;
    for (int t = 0; t < 16; t++)
    {
        if (Mod2_PolyDown[channel][t] == 2)
        {
            Mod2_PolySample[channel][t] += Mod2_PolyInc[channel][t];
            if (SYN_Harpy2_Len < Mod2_PolySample[channel][t])
            {
                Mod2_PolySample[channel][t] = 0;
                Mod2_PolyDown[channel][t] = 0;
                Mod2_PolyInc[channel][t] = 0.0f;
            }

            //R2.17 Gather the AUDIO from the 16 voices.
            tS2 += (SYN_Harpy2[int(Mod2_PolySample[channel][t])] * Mod2_PolyVol[channel][t]);

            //R2.17 DECAY - Adjust Vol based on Sustain value (RATE).
            Mod2_PolyVol[channel][t] = (1.0f - (Mod2_PolySample[channel][t] / (SYN_Harpy2_Len * (*Setting[e_Mod2Depth] + .01f))));
            if (Mod2_PolyVol[channel][t] < 0.0f) Mod2_PolyVol[channel][t] = 0.0f;
        }
    }

    //R2.17 Tone control.
    tS2 = (Mod2_B_Last2[channel] * (1.0f - LP)) + (tS2 * LP);
    Mod2_B_Last2[channel] = tS2;

    //R2.17 Final Output.
    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + ((tS2 * .2f) * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

//R5.00 ROTOBOX Mod 2 Rotating Stereo effect.
float MakoDist01AudioProcessor::Mako_FX_RotoBox2(float tSample, int channel)
{
    //VAR1 0 - Up Rate
    //VAR1 1 - Down Rate
    float TempS;
    float tS = tSample;

    //R4.00 Update the WAVE position.
    Mod2_Wave[channel] += Mod2_Wave_Ramp[channel];

    //R5.00 Change the rate if needed. Rates are preCalc in setup.
    if (Mod2_Wave[channel] < -.99f)
        Mod2_Wave_Ramp[channel] = Mod2_Var[0][0]; // Mod2_FX_Var.Var1[0];
    else if (.99f < Mod2_Wave[channel])
        Mod2_Wave_Ramp[channel] = Mod2_Var[0][1]; // Mod2_FX_Var.Var1[1];
    
    //R5.00 Scale how hard we hit the On/Off sections.
    TempS = .5f + (Mod2_Wave[channel] * *Setting[e_Mod2Depth] * 5.0f);
    if (.98f < TempS)
        TempS = .98f;
    else if (TempS < .02f)
        TempS = .02f;

    //R5.00 Invert Channel 1 (Right).
    if (channel) TempS = 1.0f - TempS;

    //R5.00 Apply gain to the trem effect.
    tS = .15f * tanhf(tSample * (TempS * 10.0f * *Setting[e_Mod2LP]));

    TempS = (tSample * (1.0f - *Setting[e_Mod2Mix])) + (tS * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];

    return TempS * 2.0f;
}

//R5.00 MINI ECHO - Mod 2 - Delay/Echo effect.
float MakoDist01AudioProcessor::Mako_FX_MiniEcho2(float tSample, int channel)
{   //R5.00 RATE = Offset
    //R5.00 DEPTH = Room Size
    //R5.00 TONE = Repeats
    float tS = tSample;
    float tS_Delay;

    int idx = Mod2_B_Ring1[channel];

    tS_Delay = Mod2_B[channel][idx] * *Setting[e_Mod2Mix];

    //R5.00 Get the final Sample/Delay mix.
    tS = (tSample * (1.0f - *Setting[e_Mod2Mix])) + (tS_Delay * Mod2_BalLR[channel]);

    //R5.00 Write the new sample/echo into the delay buffer.
    tS_Delay = (tSample + (Mod2_B[channel][idx] * *Setting[e_Mod2LP])) * .5f;

    //R5.00 Write the new Delay into the buffer.
    Mod2_B[channel][idx] = tS_Delay;

    //R1.00 Update echo ring buffer position. 
    Mod2_B_Ring1[channel]++;
    if (Mod2_BufferEnd[channel] < Mod2_B_Ring1[channel]) Mod2_B_Ring1[channel] = 0;

    return tS; 
}

//R5.00 MINI VERB - Mod 2 - Reverb effect.
float MakoDist01AudioProcessor::Mako_FX_MiniVerb2(float tSample, int channel)
{
    //R5.00 RATE = Repeat
    //R5.00 DEPTH = Room Size
    //R5.00 TONE = Tone
    float tS = tSample;
    float tSVerb;
    int idx;

    //R5.00 Store the new sample in the Delay Ring buffer.   
    for (int t = 0; t < 8; t++)
    {
        //R5.00 Calulate the next buffer index to modify.
        idx = (Mod2_B_Ring1[channel] + Mod2_iVar[channel][t]);
        if (Mod2_BufferEnd[channel] < idx) idx = idx - Mod2_BufferEnd[channel];

        //R5.00 Mix in the new sample.
        Mod2_B[channel][idx] = tS - (Mod2_B[channel][idx] * *Setting[e_Mod2Rate]);
    }

    //R5.00 Add Low Pass to VERB.
    tSVerb = (Mod2_B[channel][Mod2_B_Ring1[channel]] * *Setting[e_Mod2LP]) + (Mod2_B_Last[channel] * (1.0f - *Setting[e_Mod2LP]));
    Mod2_B_Last[channel] = tSVerb;

    //R5.00 Store the new sample in the Delay Ring buffer.    
    Mod2_B[channel][Mod2_B_Ring1[channel]] = (tS + tSVerb) * .5f;

    //R5.00 Apply clean/effect mix and effect balance.
    tS = (tSample * (1.0f - *Setting[e_Mod2Mix])) + (Mod2_B[channel][Mod2_B_Ring1[channel]] * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];

    //R5.00 Update ring buffer position.
    Mod2_B_Ring1[channel]++;
    if (Mod2_BufferEnd[channel] < Mod2_B_Ring1[channel]) Mod2_B_Ring1[channel] = Mod2_B_Ring1[channel] - Mod2_BufferEnd[channel];

    return tS;
}

//R5.00 AMBIENCE A - Mod 2 - Room reverb effect.
float MakoDist01AudioProcessor::Mako_FX_AmbienceA2(float tSample, int channel)
{
    //R5.00 RATE = Repeat
    //R5.00 DEPTH = Room Size
    //R5.00 TONE = Tone
    float tS = tSample;
    float tSVerb = 0;
    int idx;
    
    //R5.00 Store the new sample in the Delay Ring buffer. Repeat value is in MODxLP.
    tSVerb = tSample;
    for (int t = 0; t < 8; t++)
    {
        idx = (Mod2_B_Ring1[channel] + Mod2_iVar[channel][t]);
        if (Mod2_BufferEnd[channel] < idx) idx = idx - Mod2_BufferEnd[channel];

        tSVerb = (tSVerb + Mod2_B[channel][idx]) * .5f;
        Mod2_B[channel][idx] = tS + (tSVerb * *Setting[e_Mod2LP]);
    }

    //R5.00 Apply a Low Pass filter to the Verb.
    tSVerb = (tSVerb * *Setting[e_Mod2LP]) + (Mod2_B_Last[channel] * (1.0f - *Setting[e_Mod2LP]));
    Mod2_B_Last[channel] = tSVerb;

    //R5.00 Store the new sample in the Delay Ring buffer.
    Mod2_B[channel][Mod2_B_Ring1[channel]] = (tS + (tSVerb * *Setting[e_Mod2Rate])) * .5f;

    //R5.00 Update ring buffer position.
    Mod2_B_Ring1[channel]++;
    if (Mod2_BufferEnd[channel] < Mod2_B_Ring1[channel]) Mod2_B_Ring1[channel] = Mod2_B_Ring1[channel] - Mod2_BufferEnd[channel];

    //R5.00 Apply clean/effect mix and effect balance.
    tS = (tSample * (1.0f - *Setting[e_Mod2Mix])) + (Mod2_B[channel][Mod2_B_Ring1[channel]] * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];

    return tS;
}

//R5.00 AMBIENCE B - Mod 2 - Room reverb effect.
float MakoDist01AudioProcessor::Mako_FX_AmbienceB2(float tSample, int channel)
{
    //R5.00 RATE = Repeat
    //R5.00 DEPTH = Room Size
    //R5.00 TONE = Tone
    float tS = tSample;
    float tSVerb = 0;
    int idx;

    //R5.00 Store the new sample in the Delay Ring buffer. Repeat value is in MODxLP.
    tSVerb = tSample;
    for (int t = 0; t < 4; t++)
    {
        idx = (Mod2_B_Ring1[channel] + Mod2_iVar[channel][t]);
        if (Mod2_BufferEnd[channel] < idx) idx = idx - Mod2_BufferEnd[channel];

        tSVerb = (tSVerb + Mod2_B[channel][idx]) * .5f;
        Mod2_B[channel][idx] = tS + (tSVerb * *Setting[e_Mod2Rate]);
    }

    //R5.00 Store the new sample in the Delay Ring buffer. Repeat value is in MODxLP.
    Mod2_B[channel][Mod2_B_Ring1[channel]] = (tS + (Mod2_B[channel][Mod2_B_Ring1[channel]] * *Setting[e_Mod2Rate])) * .5f;

    //R5.00 Apply clean/effect mix and effect balance.
    tS = (tSample * (1.0f - *Setting[e_Mod2Mix])) + (Mod2_B[channel][Mod2_B_Ring1[channel]] * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
   
    //R5.00 TONE - Apply Low pass to the whole signal.
    tS = (tS * *Setting[e_Mod2LP]) + (Mod2_B_Last[channel] * (1.0f - *Setting[e_Mod2LP]));
    Mod2_B_Last[channel] = tS;

    //R5.00 Update ring buffer position.
    Mod2_B_Ring1[channel]++;
    if (Mod2_BufferEnd[channel] < Mod2_B_Ring1[channel]) Mod2_B_Ring1[channel] = Mod2_B_Ring1[channel] - Mod2_BufferEnd[channel];

    return tS;
}

float MakoDist01AudioProcessor::Mako_FX_VideoGame2(float tSample, int channel)
{
    float LP = *Setting[e_Mod2LP];
    if (LP < .001f) LP = .01f;

    //R1.00 Store new sample in Ring buffer. 
    Mod2_B[channel][Mod2_B_Ring1[channel]] = (tSample * LP) + (Mod2_B_Last[channel] * (1.0f - LP));
    Mod2_B_Last[channel] = Mod2_B[channel][Mod2_B_Ring1[channel]];

    //R1.00 Update our rotating index.
    Mod2_B_Idx2[channel] += Mod2_Var[0][channel]; //R2.00 .25 = 5th, .375 = Maj 3rd, .5 = Octave. 
    int idx = Mod2_B_Ring1[channel] - int(Mod2_B_Idx2[channel]);
    idx = idx & 0x3FFF;
    //if (idx < 0) idx = idx + 12000;

    //R5.00 Play each note for a period then switch to the next.
    if ((Mod2_iVar[channel][1] < Mod2_B_Idx2[channel])) 
    {
        Mod2_B_Idx2[channel] = 0.0f;
        Mod2_B_Fac[channel] = .1f;                 //R5.00 Smoothing value. Lower = smoother.
        Mod2_B_tS[channel] = Mod2_B[channel][idx]; //R2.00 Store sample to blend transitions.

        //R5.00 Increment the current Video Game Def setup.
        Mod2_iVar[channel][0]++;
        if (VideoGameDef2.cnt < Mod2_iVar[channel][0]) Mod2_iVar[channel][0] = 0;

        //R5.00 Set the oscillating vars.
        int t = Mod2_iVar[channel][0];
        Mod2_Var[0][channel] = VideoGameDef2.Rate[t];
        Mod2_iVar[channel][1] = VideoGameDef2.Depth[t];       
    }

    //R1.00 Update ring buffer position. 
    Mod2_B_Ring1[channel]++;
    Mod2_B_Ring1[channel] = Mod2_B_Ring1[channel] & 0x3FFF;
    //if (12000 < Mod2_B_Ring1[channel]) Mod2_B_Ring1[channel] = 0;

    //R2.00 Smooth transitions from end to start of buffer to remove clicks and pops.
    float tS2 = Mod2_B[channel][idx];
    if (Mod2_B_Fac[channel] < .99f)
    {
        Mod2_B_Fac[channel] += .005f;
        if (.99f < Mod2_B_Fac[channel]) Mod2_B_Fac[channel] = 1.0f;
        tS2 = (tS2 * Mod2_B_Fac[channel]) + (Mod2_B_tS[channel] * (1.0f - Mod2_B_Fac[channel]));
    }

    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (tS2 * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

float MakoDist01AudioProcessor::Mako_FX_DoubleChorus2(float tSample, int channel)
{
    //VAR1 0 = Up/Down rate
     //Var1 0 = Volume
    float tS;
    float idxf;  //R5.00 Get fractional value (x.12345).
    int idx;     //R5.00 Array indexes to interpolate between.
    int idx2;
    float tS_Mod1;
    float tS_Mod2;
    float idxDiff;

    //R5.00 Store new sample in Ring buffer. 
    Mod2_B[channel][Mod2_B_Ring1[channel]] = tSample;

    //****************************************************************************
    //R5.00 Calc modulating index and the next sample to interpolate with.
    idxf = Mod2_B_Ring1[channel] - Mod2_B_Offset1[channel];
    idx = int(idxf);
    idxDiff = idxf - idx;      //R5.00 Get the remainder/remove the integer portion.
    idx = idx & 0x07FF;        //R5.00 Could use if (idx < 0) idx = idx + 2048;    
    idx2 = (idx - 1) & 0x07FF; //R5.00 Could use if (idx2 < 0) idx2 = idx2 + 2048;

    //R5.00 Interpolate between samples to remove crackle/disconinuity in modulated signal.
    tS_Mod1 = (Mod2_B[channel][idx] * idxDiff) + (Mod2_B[channel][idx2] * (1.0f - idxDiff));
    //****************************************************************************

    //****************************************************************************
    //R5.00 Calc modulating index and the next sample to interpolate with.
    idxf = Mod2_B_Ring1[channel] - Mod2_B_Offset2[channel];
    idx = int(idxf);
    idxDiff = idxf - idx;      //R5.00 Get the remainder/remove the integer portion.
    idx = idx & 0x07FF;        //R5.00 Could use if (idx < 0) idx = idx + 2048;    
    idx2 = (idx - 1) & 0x07FF; //R5.00 Could use if (idx2 < 0) idx2 = idx2 + 2048;

    //R5.00 Interpolate between samples to remove crackle/disconinuity in modulated signal.
    tS_Mod2 = (Mod2_B[channel][idx] * idxDiff) + (Mod2_B[channel][idx2] * (1.0f - idxDiff));
    //****************************************************************************

    //R5.00 Get the final output sample. Sample mixed with Modulated sample.
    tS = (tSample * (1.0f - *Setting[e_Mod2Mix])) + (((tS_Mod1 + tS_Mod2) * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel]);

    //****************************************************
    //R1.00 Update rotating index 1.
    Mod2_B_Offset1[channel] *= Mod2_B_Rate1[channel];

    //R5.00 Alter our delay direction if needed.
    if (Mod2_B_Offset1[channel] < Mod2_B_Offset_Min[channel])
        Mod2_B_Rate1[channel] = Mod2_Var[0][0];
    else if (Mod2_B_Offset_Max[channel] < Mod2_B_Offset1[channel])
        Mod2_B_Rate1[channel] = Mod2_Var[0][1];
    //****************************************************

    //****************************************************
    //R1.00 Update rotating index 2.
    Mod2_B_Offset2[channel] *= Mod2_B_Rate2[channel];

    //R5.00 Alter our delay direction if needed.
    if (Mod2_B_Offset2[channel] < Mod2_B_Offset_Min[channel])
        Mod2_B_Rate2[channel] = Mod2_Var[1][0];
    else if (Mod2_B_Offset_Max[channel] < Mod2_B_Offset2[channel])
        Mod2_B_Rate2[channel] = Mod2_Var[1][1];
    //****************************************************

    //R5.00 Update ring buffer position. Use 7FF bit mask to keep values between 0-2047.
    Mod2_B_Ring1[channel] = (Mod2_B_Ring1[channel] + 1) & 0x07FF;

    return tS;
}

/*
float MakoDist01AudioProcessor::Mako_FX_UpDnChorus2(float tSample, int channel)
{
    float tRate = (1.0f - *Setting[e_Mod2Rate]) * 2.0f;

    //R1.00 Store new sample in Ring buffer. 
    Modulate2_B[channel][Modulate2_B_Ring1[channel]] = tSample;

    //R1.00 Update our rotating index.
    Modulate2_B_Idx2[channel] += Modulate2_B_Rate[channel];
    int idx = Modulate2_B_Ring1[channel] - int(Modulate2_B_Idx2[channel]);
    if (idx < 0) idx = idx + int(12000.0f * tRate);

    // + Higher = lower pitch. 
    // - Higher = higher pitch 
    // .25 = Low 5th
    // .50 = Oct down
    //-.50 = Up 5th 
    //-1.0 = Oct Up

    if (Modulate2_B_Idx2[channel] < 1)
    {
        if (*Setting[e_Mod2Depth] < .0001f)
            Modulate2_B_Rate[channel] = .01f;
        else
            Modulate2_B_Rate[channel] = *Setting[e_Mod2Depth];
    }

    if ((8000 * tRate) < Modulate2_B_Idx2[channel])
    {
        if (*Setting[e_Mod2LP] < .0001f)
            Modulate2_B_Rate[channel] = -.01f;
        else
            Modulate2_B_Rate[channel] = *Setting[e_Mod2LP] * -2.0f;
    }

    //R1.00 Update ring buffer position. 
    Modulate2_B_Ring1[channel]++;
    if ((12000 * tRate) < Modulate2_B_Ring1[channel]) Modulate2_B_Ring1[channel] = 0;

    return (tSample * (1 - *Setting[e_Mod2Mix])) + (Modulate2_B[channel][idx] * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}
*/

/*
float MakoDist01AudioProcessor::Mako_FX_Flange2(float tSample, int channel)
{
    //R1.00 Store new sample in Ring buffer. 
    Modulate2_B[channel][Modulate2_B_Ring1[channel]] = tSample + (Modulate2_B[channel][Modulate2_B_Ring1[channel]] * *Setting[e_Mod2LP]);

    //R1.00 Calc rotating index.
    int idx = Modulate2_B_Ring1[channel] - int(Modulate2_B_Offset[channel]);
    if (idx < 0) idx = idx + Modulate2_B_Ring1_Max[channel];

    //R1.00 Update our rotating index.
    //R2.21 Moved * 200 here or MOD Rate is wrong when the effect starts.
    Modulate2_B_Offset[channel] += (Modulate2_B_Rate[channel] * *Setting[e_Mod2Rate] * 200.0f);

    //R1.00 Alter our delay direction if needed (Min=10, Max=20+100*Depth).
    if (Modulate2_B_Offset[channel] < 10) {
        Modulate2_B_Offset[channel] = 10;
        Modulate2_B_Rate[channel] = Modulate2_B_Rate_Up; // *200.0f; //R2.21 removed 200.
    }
    if ((20 + int(500.0f * *Setting[e_Mod2Depth])) < Modulate2_B_Offset[channel]) Modulate2_B_Rate[channel] = Modulate2_B_Rate_Down; // *200.0f; //R2.21 removed 200.

    //R1.00 Update ring buffer position. 
    Modulate2_B_Ring1[channel]++;
    if (Modulate2_B_Ring1_Max[channel] < Modulate2_B_Ring1[channel]) Modulate2_B_Ring1[channel] = 0;

    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (Modulate2_B[channel][idx] * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}
*/

float MakoDist01AudioProcessor::Mako_FX_Flange2(float tSample, int channel)
{
    float tS = tSample;
    float idxf;          //R5.00 Get fractional value (x.12345).
    int idx;             //R5.00 Array indexes to interpolate between.
    int idx2;
    float tS_Mod;

    //R5.00 Calc modulating index and the next sample to interpolate with.
    idxf = Mod2_B_Ring1[channel] - Mod2_B_Offset1[channel];
    idx = int(idxf);
    float idxDiff = idxf - idx;   //R5.00 Get the fractional remainder.
    idx = idx & 0x03FF;           //R5.00 Could use if (idx < 0) idx = idx + 2048;
    idx2 = (idx - 1) & 0x03FF;    //R5.00 Could use if (idx2 < 0) idx2 = idx2 + 2048;

    //R5.00 Interpolate between samples to remove crackle/disconinuity in flange signal.
    tS_Mod = (Mod2_B[channel][idx] * idxDiff) + (Mod2_B[channel][idx2] * (1.0f - idxDiff));

    //R5.00 Store new sample in Ring buffer. Add some negative feedback. Could just use tS. 
    Mod2_B[channel][Mod2_B_Ring1[channel]] = (tS - (tS_Mod * *Setting[e_Mod2LP])) * .5f;
    
    //R5.00 Get the final output sample. Sample mixed with modulated sample.
    tS = (tS * (1.0f - *Setting[e_Mod2Mix])) - (tS_Mod * *Setting[e_Mod2Mix]);

    //R5.00 Update our rotating index.    
    Mod2_B_Offset1[channel] += (Mod2_B_Rate[channel] * *Setting[e_Mod2Rate]);

    //R5.00 Alter our delay direction, stay between MIN and MAX.
    if (Mod2_B_Offset1[channel] < Mod1_B_Offset_Min[channel]) 
        Mod2_B_Rate[channel] = Mod2_Var[0][0]; 
    else if (Mod1_B_Offset_Max[channel] < Mod2_B_Offset1[channel]) 
        Mod2_B_Rate[channel] = Mod2_Var[0][1]; 

    //R5.00 Update ring buffer position. Bit mask it to stay within 0-1023.
    Mod2_B_Ring1[channel] = (Mod2_B_Ring1[channel] + 1) & 0x03FF; //R5.00 7FF mask = 2047

    return tS * 2.0f * *Setting[e_Mod2Vol];
}

float MakoDist01AudioProcessor::Mako_FX_Fiffy2(float tSample, int channel)
{
    float LP = *Setting[e_Mod2LP];
    if (LP < .001f) LP = .01f;

    //R1.00 Store new sample in Ring buffer. 
    Mod2_B[channel][Mod2_B_Ring1[channel]] = (tSample * LP) + (Mod2_B_Last[channel] * (1.0f - LP));
    Mod2_B_Last[channel] = Mod2_B[channel][Mod2_B_Ring1[channel]];

    //R1.00 Update our rotating index.
    Mod2_B_Idx2[channel] += .25f;  //R2.00 .25 = 5th, .375 = Maj 3rd, .5 = Octave. 
    int idx = Mod2_B_Ring1[channel] - int(Mod2_B_Idx2[channel]);
    idx = idx & 0x3FFF;
    
    float tS2 = Mod2_B[channel][idx];

    //R1.00 If we are resetting our position, we need to smooth samples for a bit.
    if (Mod2_iVar[channel][0] < int(Mod2_B_Idx2[channel]))
    {        
        if (abs(tSample - tS2) < .0001f)
        {
            Mod2_B_Idx2[channel] = 0.0f;
            Mod2_B_Fac[channel] = .001f;               //R5.00 Smoothing value. Lower = smoother.
            Mod2_B_tS[channel] = Mod2_B[channel][idx]; //R2.00 Store sample to blend transitions.

            Mod2_iVar[channel][0] = 100 + (*Setting[e_Mod2Rate] * 10000); //R5.00 Set a Rate.
        }     
    }

    //R1.00 Update ring buffer position. 
    Mod2_B_Ring1[channel]++;
    Mod2_B_Ring1[channel] = Mod2_B_Ring1[channel] & 0x3FFF;
    
    //R2.00 Smooth transitions from end to start of buffer to remove clicks and pops.    
    if (Mod2_B_Fac[channel] < .99f)
    {
        Mod2_B_Fac[channel] += .005f;
        if (.99f < Mod2_B_Fac[channel]) Mod2_B_Fac[channel] = 1.0f;
        tS2 = (tS2 * Mod2_B_Fac[channel]) + (Mod2_B_tS[channel] * (1.0f - Mod2_B_Fac[channel]));
    }

    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (tS2 * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

float MakoDist01AudioProcessor::Mako_FX_UniChorus2(float tSample, int channel)
{
    //R5.00 MOD2_Var[][0] = Modulation rate.
    //R5.00 MOD2_Var[][1] = Low Pass factor (.1-1.0).
    float LP = Mod2_Var[1][channel];

    //R1.00 Store new sample in Ring buffer. 
    Mod2_B[channel][Mod2_B_Ring1[channel]] = (tSample * LP) + (Mod2_B_Last[channel] * (1.0f - LP));
    Mod2_B_Last[channel] = Mod2_B[channel][Mod2_B_Ring1[channel]];

    //R1.00 Update our rotating index.
    Mod2_B_Idx2[channel] += Mod2_Var[0][0];
    int idx = (Mod2_B_Ring1[channel] - int(Mod2_B_Idx2[channel])) & 0x0FFF; //(4096)
    
    //R5.00 If we are resetting our position, we need to smooth samples for a bit.    
    if (Mod2_B_Offset_Max[0] < Mod2_B_Idx2[channel])
    {
        Mod2_B_Idx2[channel] = 50.0f;
        Mod2_B_Fac[channel] = .01f;
        Mod2_B_tS[channel] = Mod2_B[channel][idx]; //R2.00 Store sample to blend transitions.
    }

    //R1.00 Update ring buffer position. 
    Mod2_B_Ring1[channel] = (Mod2_B_Ring1[channel] + 1) & 0x0FFF; //(4096)
    
    //R5.00 Smooth transitions from end to start of buffer to remove clicks and pops.
    float tS2 = Mod2_B[channel][idx];
    if (Mod2_B_Fac[channel] < .99f)
    {
        Mod2_B_Fac[channel] += .005f;
        if (.99f < Mod2_B_Fac[channel]) Mod2_B_Fac[channel] = 1.0f;
        tS2 = (tS2 * Mod2_B_Fac[channel]) + (Mod2_B_tS[channel] * (1.0f - Mod2_B_Fac[channel]));
    }

    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (tS2 * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

float MakoDist01AudioProcessor::Mako_FX_WideLoad2(float tSample, int channel)
{
    int depth = 0; // *Setting[e_Mod2Depth] * 4000.0f;
    float tS = tSample;

    //R4.00 Apply stereo filter and delays based on channel and RATE.
    if (*Setting[e_Mod2Depth] < .499f)
    {
        depth = (.5f - *Setting[e_Mod2Depth]) * 8000.0f;
        if (channel == 0)
        {
            if (0.0f < *Setting[e_Mod2Rate])
            {
                tS = Filter_Calc_BiQuad(tS, channel, &filMod2[0]);
                //tS *= 1.0f - (*Setting[e_Mod2Rate] * .8f);
            }
        }
        else
        {
            if (0.0f < *Setting[e_Mod2Rate]) tS = Filter_Calc_BiQuad(tS, channel, &filMod2[1]);
            if (.999f < *Setting[e_Mod2Mix])
                depth = 0;
            else
                depth = depth / 2;
        }
    }
    if (.501f < *Setting[e_Mod2Depth])
    {
        depth = (*Setting[e_Mod2Depth] - .5f) * 8000.0f;
        if (channel == 1)
        {
            if (0.0f < *Setting[e_Mod2Rate])
            {
                tS = Filter_Calc_BiQuad(tS, channel, &filMod2[0]);
                //tS *= 1.0f - (*Setting[e_Mod2Rate] * .8f);
            }
        }
        else
        {
            if (0.0f < *Setting[e_Mod2Rate]) tS = Filter_Calc_BiQuad(tS, channel, &filMod2[1]);
            if (.999f < *Setting[e_Mod2Mix])
                depth = 0;
            else
                depth = depth / 2;
        }
    }
    
    //R1.00 Store new sample in Ring buffer. 
    float LP = (*Setting[e_Mod2LP] * *Setting[e_Mod2LP]) + .01f;
    Mod2_B[channel][Mod2_B_Ring1[channel]] = (tS * LP) + (Mod2_B_Last[channel] * (1.0f - LP));
    Mod2_B_Last[channel] = Mod2_B[channel][Mod2_B_Ring1[channel]];

    //R1.00 Calc rotating index.
    int idx = Mod2_B_Ring1[channel] - depth;
    if (idx < 0) idx = idx + Mod2_B_Ring1_Max[channel];

    //R1.00 Update ring buffer position. 
    Mod2_B_Ring1[channel]++;
    if (Mod2_B_Ring1_Max[channel] < Mod2_B_Ring1[channel]) Mod2_B_Ring1[channel] = 0;

    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (Mod2_B[channel][idx] * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

float MakoDist01AudioProcessor::Mako_FX_MoPhoSyn2(float tSample, int channel)
{
    float tS = tSample;
    float tS2 = tSample;
    float tPitchInc;

    Mod2_Peak[channel] *= RATI20ms; //R4.00 Was .995
    if (Mod2_Peak[channel] < abs(tS)) Mod2_Peak[channel] = abs(tS);

    //R2.17 Update our Sample Count.
    Mod2_PitchCnt[channel]++;

    //R2.17 Low Pass filter on incoming signal. 
    tS = (tS * .01f) + (Mod2_B_Last[channel] * .99f);

    //R2.17 Find Rising Edge. Update Pitch change rate. Store last Sample value.
    if ((Mod2_B_Last[channel] < 0.0f) && (0.0f < tS))
    {
        tPitchInc = PI2 / Mod2_PitchCnt[channel];

        //R2.17 Blend new pitch with old for Glissando. PI2 = 6.263
        if ((.1f < tPitchInc) && (Mod2_PitchInc[channel] < .1f))
            Mod2_PitchInc[channel] = tPitchInc;
        else
            Mod2_PitchInc[channel] = (Mod2_PitchInc[channel] * *Setting[e_Mod2Rate]) + ((PI2 / Mod2_PitchCnt[channel]) * (1.0f - *Setting[e_Mod2Rate]));

        Mod2_PitchCnt[channel] = 0; //R2.17 Reset our sample counter.
    }
    Mod2_B_Last[channel] = tS;

    //R2.17 Increment our sig gen and limit range to 0.0 - (X*PI)
    Mod2_Sin[channel] += Mod2_PitchInc[channel];
    if (PI4 < Mod2_Sin[channel]) Mod2_Sin[channel] -= PI4;

    //R2.17 Create the SIN wave gen signal. LPI = int(LP * 10)
    switch (Mod2_LPI)
    {
    case 1:tS2 = (sinf(Mod2_Sin[channel]) + sinf(Mod2_Sin[channel] * 2.0f)); break;
    case 2:tS2 = .75f * ((cosf(Mod2_Sin[channel]) + sinf(Mod2_Sin[channel] * 2.0f) + sinf(Mod2_Sin[channel] * 1.5833333f))); break;
    case 3: (0.0f < sinf(Mod2_Sin[channel])) ? tS2 = .5f : tS2 = -.5f;   break;
    case 4:
        (0.0f < sinf(Mod2_Sin[channel])) ? tS2 = 1.0f : tS2 = -1.0f;
        tS2 += sinf(Mod2_Sin[channel] * 4.0f);
        tS2 *= .333f;
        break;
    case 5:tS2 = sinf(Mod2_Sin[channel]) + sinf(Mod2_Sin[channel] * 1.5833333f); break;
    case 6:tS2 = .5f * (sinf(Mod2_Sin[channel]) + (Mod2_Sin[channel] * 2.0f) * .1f); break;
    case 7:tS2 = sinf(Mod2_Sin[channel] * 2.0f) + (sinf(Mod2_Sin[channel] * 4.0f) * .1f); break;
    case 8:tS2 = sinf(Mod2_Sin[channel]) + (sinf(Mod2_Sin[channel] * 2.0f) * .1f); break;
    case 9:tS2 = sinf(Mod2_Sin[channel] * .5f) + (sinf(Mod2_Sin[channel] * 4.0f) * .1f); break;
    //R2.17 Use for Case 0 and 10.
    default: tS2 = 1.5f * sinf(Mod2_Sin[channel]); break;
    }

    //R2.17 Scale the volume to our peak vol.
    tS2 *= Mod2_Peak[channel] * 10.0f;
    //tS2 *= .25f;

    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (tS2 * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

float MakoDist01AudioProcessor::Mako_FX_MoMoSyn2(float tSample, int channel)
{
    float tS = tSample;
    float tS2 = tSample;

    Mod2_Peak[channel] *= RATI20ms; //R4.00 Was .995
    if (Mod2_Peak[channel] < abs(tS)) Mod2_Peak[channel] = abs(tS);

    //R2.17 Update our Sample Count.
    Mod2_PitchCnt[channel]++;

    //R2.17 Low Pass filter on incoming signal. 
    //tS = (tS * .01f) + (Modulate2_B_Last[channel] * .99f);
    tS = Filter_Calc_BiQuad(tS, channel, &Mod2_Filt01);
    tS = Filter_Calc_BiQuad(tS, channel, &Mod2_Filt02);

    //R2.17 Find Rising Edge. Update Pitch change rate. Store last Sample value.
    if ((Mod2_B_Last[channel] < 0.0f) && (0.0f < tS))
    {
        //R2.17 Blend new pitch with old for Glissando. PI2 = 6.263
        Mod2_PitchInc[channel] = (Mod2_PitchInc[channel] * *Setting[e_Mod2Rate]) + ((SYN_MoMo2_Len / (2.0f * Mod2_PitchCnt[channel])) * (1.0f - *Setting[e_Mod2Rate]));
        Mod2_PitchCnt[channel] = 0; //R2.17 Reset our sample counter.
    }
    Mod2_B_Last[channel] = tS;

    //R2.17 Increment our sig gen and limit range to 0.0 - SYN_SampleLen
    Mod2_Sin[channel] += Mod2_PitchInc[channel];
    if (SYN_MoMo2_Len < Mod2_Sin[channel]) Mod2_Sin[channel] -= SYN_MoMo2_Len;

    tS2 = SYN_MoMo2[int(Mod2_Sin[channel])];

    //R2.17 Scale the volume to our peak vol.
    tS2 *= Mod2_Peak[channel] * 10.0f;

    //R2.18 TONE - Low Pass Filter.
    tS2 = (Mod2_B_Last2[channel] * (1.0f - *Setting[e_Mod2LP])) + (tS2 * *Setting[e_Mod2LP]);
    Mod2_B_Last2[channel] = tS2;

    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (tS2 * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

float MakoDist01AudioProcessor::Mako_FX_SammySyn2(float tSample, int channel)
{
    float tS = tSample;
    float tS2 = tSample;

    if (!Mod2_KeyDown[channel])
    {
        if (.01f < Mod2_Avg[channel])
        {
            Mod2_KeyDown[channel] = true;
            Mod2_Sin[channel] = 0;
        }
    }

    Mod2_Avg[channel] = (Mod2_Avg[channel] * RATI100ms) + (abs(tSample) * RAT100ms);

    if (1600 < Mod2_Sin[channel])
    {
        if (Mod2_Avg[channel] < (*Setting[e_Mod2Depth] * *Setting[e_Mod2Depth] * *Setting[e_Mod2Depth]))
            Mod2_KeyDown[channel] = false;
    }
       

    //R2.17 Update the AVG and PEAK values. 
    Mod2_Avg[channel] *= RATI100ms;
    Mod2_Peak[channel] *= RATI20ms; //R4.00 Was .995
    if (Mod2_Peak[channel] < abs(tS))
        Mod2_Peak[channel] = abs(tS);
    
    //R2.17 Update our Sample Count.
    Mod2_PitchCnt[channel]++;

    //R2.18 Low Pass filter on incoming signal. 
    tS = Filter_Calc_BiQuad(tS, channel, &Mod2_Filt01);
    tS = Filter_Calc_BiQuad(tS, channel, &Mod2_Filt02);

    //R2.17 Find Rising Edge. Update Pitch change rate. Store last Sample value.
    if ((Mod2_B_Last[channel] < 0.0f) && (0.0f < tS))
    {
        //R2.17 Blend new pitch with old for Glissando. PI2 = 6.263
        //Mod2_PitchInc[channel] = (Mod2_PitchInc[channel] * Mod2_Rate) + ((436.363636f / (2.0f * Mod2_PitchCnt[channel])) * (1.0f - Mod2_Rate));
        Mod2_PitchInc[channel] = (Mod2_PitchInc[channel] * *Setting[e_Mod2Rate]) + ((218.181818f / Mod2_PitchCnt[channel]) * (1.0f - *Setting[e_Mod2Rate]));
        Mod2_PitchCnt[channel] = 0; //R2.17 Reset our sample counter.
    }
    Mod2_B_Last[channel] = tS;

    //R2.17 Increment our sig gen and limit range to 0.0 - SYN_SampleLen
    Mod2_Sin[channel] += Mod2_PitchInc[channel];
    if (SYN_Sammy2_Len < Mod2_Sin[channel]) Mod2_Sin[channel] = 0;

    tS2 = SYN_Sammy2[int(Mod2_Sin[channel])];

    //R2.17 Scale the volume to our peak vol.
    tS2 *= Mod2_Peak[channel];

    //R2.18 TONE - Low Pass Filter.
    tS2 = (Mod2_B_Last2[channel] * (1.0f - *Setting[e_Mod2LP])) + (tS2 * *Setting[e_Mod2LP]);
    Mod2_B_Last2[channel] = tS2;

    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (tS2 * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel];
}

//R5.00 MOD2 - Modulated Wah
float MakoDist01AudioProcessor::Mako_FX_ModWahA2(float tSample, int channel)
{    
    float tS;
    int c = channel;

    Mod2_Wave[c] += Mod2_Wave_Ramp[c];

    if (Mod2_Wave[c] < .01f)
    {
        Mod2_Wave[c] = .01f;
        Mod2_Wave_Ramp[c] = Mod2_Var[1][0]; //Mod2_B_Rate_Up * *Setting[e_Mod2Rate] * 20.0f;   //R1.00 10 Hz max rate.
    }
    if (.99f < Mod2_Wave[c])
    {
        Mod2_Wave[c] = .99f;
        Mod2_Wave_Ramp[c] = Mod2_Var[1][1]; //Mod2_B_Rate_Up * *Setting[e_Mod2Rate] * -20.0f;   //R1.00 10 Hz max rate.
    }

    //R5.00 ReCalc the Filter.    
    Filter_BP_Coeffs_Fast(10.0f, (100.0f + (*Setting[e_Mod2LP] * 500.0f)) + (Mod2_Wave[c] * *Setting[e_Mod2Depth] * 2200.0f), .707f, &filMod2[0]);

    //R5.00 Apply the filter.
    tS = Filter_Calc_BiQuad(tSample, channel, &filMod2[0]);

    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + (tS * *Setting[e_Mod2Mix] * .2f) * Mod2_BalLR[c];
}


//R5.00 Modulating High and Low Pass filters.
float MakoDist01AudioProcessor::Mako_FX_ModWahB2(float tSample, int channel)
{
    float tS;

    //R1.00 Update our rotating index.
    Mod2_B_Idx2[channel] += Mod2_Var[0][channel];

    //R5.00 Limit Oscillation.
    if (1.0f < Mod2_B_Idx2[channel])
    {
        Mod2_B_Idx2[channel] = 1.0f;
        Mod2_Var[0][channel] = -Mod2_Var[0][channel];
    }
    else if (Mod2_B_Idx2[channel] < 0.01f)
    {
        Mod2_B_Idx2[channel] = 0.01f;
        Mod2_Var[0][channel] = -Mod2_Var[0][channel];
    }

    //R5.00 ReCalc filters every X number of samples to save CPU usage.
    Mod2_iVar[channel][0]++;
    if (20 < Mod2_iVar[channel][0])
    {
        Mod2_iVar[channel][0] = 0;
        if ((.5f < *Setting[e_Mod2LP]) && (channel))
            Filter_BP_Coeffs_Fast(Mod2_Var[1][0], 100.0f + ((1.0f - Mod2_B_Idx2[channel]) * 500.0f), .35f, &filMod2[channel]);
        else
            Filter_BP_Coeffs_Fast(Mod2_Var[1][0], 100.0f + ((Mod2_B_Idx2[channel]) * 500.0f), .35f, &filMod2[channel]);        
    }

    //R5.00 Apply and mix the mod filters.
    tS = Filter_Calc_BiQuad(tSample, channel, &filMod2[channel]);

    tS = (tSample * (1.0f - *Setting[e_Mod2Mix])) + ((tS * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel]);

    return tS;
}

float MakoDist01AudioProcessor::Mako_FX_ModWahC2(float tSample, int channel)
{
    float tS;
    float tS2;
    float fac;
    float Osc;

    //R1.00 Update our rotating index.
    Mod2_B_Idx2[channel] += Mod2_Var[0][channel];

    //R5.00 Limit Oscillation.
    if (1.0f < Mod2_B_Idx2[channel])
    {
        Mod2_B_Idx2[channel] = 1.0f;
        Mod2_Var[0][channel] = -Mod2_Var[0][channel];
    }
    else if (Mod2_B_Idx2[channel] < 0.01f)
    {
        Mod2_B_Idx2[channel] = 0.01f;
        Mod2_Var[0][channel] = -Mod2_Var[0][channel];
    }

    //R5.00 Invert Oscillation for Right channel.
    if (channel)
        Osc = Mod2_B_Idx2[channel];
    else
        Osc = 1.0f - Mod2_B_Idx2[channel];

    //R5.00 Simple 48 kHz Low Pass filter.
    fac = .9f + (Osc * .1f);
    tS = (tSample * (1.0f - fac)) + (Mod2_Var[2][channel] * fac);
    Mod2_Var[2][channel] = tS;

    //R5.00 Simple 48 kHz High Pass filter.
    //SampleNew = (FAC * SLast) + (FAC * (Sample - SLastRaw))
    fac = .65f + (Osc * .3f);
    tS2 = (Mod2_Var[3][channel] * fac) + (fac * (tSample - Mod2_Var[4][channel]));
    Mod2_Var[3][channel] = tS2;
    Mod2_Var[4][channel] = tSample;

    //R5.00 Combine the High and Low pass filters.
    tS = tS + tS2;

    //R5.00 Mix with the clean signal and set balance.
    return (tSample * (1.0f - *Setting[e_Mod2Mix])) + ((tS * *Setting[e_Mod2Mix]) * Mod2_BalLR[channel]);
}

//R5.00 Set the Reverb coefficients for the selected mode.
void MakoDist01AudioProcessor::Mako_FX_Reverb_CalcSize()
{   
    //R2.00 Set coefficients for largest room possible.
    //REVERB COUNT

    //R5.00 Get the Reverb Room Mode and setup reverb variables.
    //R5.00 Setting[e_RevMode] will be 0-19. List selectedID will be 1-20.
    int RM = int(*Setting[e_RevMode]);
    switch (RM)
    {
    case 0:Mako_FX_Reverb_SetMode0(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;    //R5.00 Basic
    case 1:Mako_FX_Reverb_SetMode1(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;    //R5.00 Slap
    case 2:Mako_FX_Reverb_SetMode2(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;    //R5.00 Haunted
    case 3:Mako_FX_Reverb_SetMode3(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;    //R5.00 Stereo
    case 4:Mako_FX_Reverb_SetMode4(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;    //R5.00 Springy
    case 5:Mako_FX_Reverb_SetMode5(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Flange;  break;    //R5.00 Flange Verb
    case 6:Mako_FX_Reverb_SetMode6(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;    //R5.00 Medium room
    case 7:Mako_FX_Reverb_SetMode7(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;    //R5.00 Small Room
    case 8:Mako_FX_Reverb_SetMode8(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;    //R5.00 Box
    case 9:Mako_FX_Reverb_SetMode9(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;    //R5.00 Nature
    case 10:Mako_FX_Reverb_SetMode10(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;  //R5.00 Fields
    case 11:Mako_FX_Reverb_SetMode11(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;  //R5.00 Garage
    case 12:Mako_FX_Reverb_SetMode12(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Mod;     break;  //R5.00 TremVerb
    case 13:Mako_FX_Reverb_SetMode13(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Flange;  break;  //R5.00 Flange Verb 2
    case 14:Mako_FX_Reverb_SetMode14(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;  //R5.00 Stereo 2
    case 15:Mako_FX_Reverb_SetMode15(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;  //R5.00 Garage 2
    case 16:Mako_FX_Reverb_SetMode16(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;  //R5.00 Inverted
    case 17:Mako_FX_Reverb_SetMode17(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;  //R5.00 Hanger
    case 18:Mako_FX_Reverb_SetMode18(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Flange;  break;  //R5.00 Inverted 2
    case 19:Mako_FX_Reverb_SetMode19(); this->fptr_Rev_FX = &MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus;  break;  //R5.00 Regent
    }

    //R4.30 Added echo volume adjustment.
    Rev_Echo_Gain = 2.0f;
    if (RM == 19) Rev_Echo_Gain = .9f;

    //R4.30 Added Buffer counts for Springy.
    Rev_Buffer_Count = 16;
    if (RM == 4) Rev_Buffer_Count = 8;

    //R5.00 Flanger values. These are based off of the Chorus value (250).
    //R5.00 If the chorus rate changes, these need adjusted.
    Rev_Flange_Rate = 150.0f / 250.0f;
    Rev_Flange_Limit = 80.0f;
    if (RM == 13)
    {
        Rev_Flange_Rate = 300.0f / 250.0f;
        Rev_Flange_Limit = 300.0f;
    }

    //R4.30 Reset our oscillator values.
    RevMod_Osc1[0] = .01f; RevMod_Osc1[1] = .01f;
    RevMod_B_Rate[0] = RevMod_B_Rate_Up; RevMod_B_Rate[1] = RevMod_B_Rate_Up;

    //R2.22 Calc our PreDelay. Max 200mS or 38400 samples. 
    PreDEnd = int(*Setting[e_RevPreD] * .001f * makoSampleRate);
    if (PreDMax < PreDEnd) PreDEnd = PreDMax;

    //R2.00 Calc the gain on DENSE verbs, used so we dont exceed gain of 1.
    float tG = 0.0f;
    for (int t = 0; t < 16; t++) tG = tG + abs(RevB_Gain[t]);  //R2.14 Added new Rev mode gain calcs.
    if (0.0f == tG)
        Reverb_Gain_Factor = 1.0f;
    else
        Reverb_Gain_Factor = 1.0f / tG;

    //R2.00 Reduce the Coeffs for smaller rooms. 
    float fac = *Setting[e_RevSize] * 4.0f;
    if (fac < .01f) fac = .01f;

    float tFac = *Setting[e_RevSize];
    if (tFac < .01f) tFac = .01f;
    for (int t = 0; t < 16; t++)
    {
        RevB_Max[0][t] = int(RevB_Max[0][t] * tFac);
        RevB_Max[1][t] = int(RevB_Max[1][t] * tFac);
    }

    //R1.00 Reset our buffer indexes.
    for (int t = 0; t < 16; t++)
    {
        RevB_Idx[0][t] = 0;
        RevB_Idx[1][t] = 0;
    }
}

//R5.00 Main Reverb processing function.
float MakoDist01AudioProcessor::Mako_FX_Reverb(float tSample, int channel)
{
    float tS_Delay;
        
    //R2.22 Deal with PreDelay. 
    tS_Delay = PreDBuff[channel][PreDCurrIdx[channel]];
    PreDBuff[channel][PreDCurrIdx[channel]] = tSample;
    PreDCurrIdx[channel]++; if (PreDEnd < PreDCurrIdx[channel]) PreDCurrIdx[channel] = 0;

    //R2.22 Keep track of our volume for ducking.
    if (DoRevDuck)
    {
        Reverb_Duck_Peak[channel] *= RATI1000ms;
        if (Reverb_Duck_Peak[channel] < abs(tS_Delay)) Reverb_Duck_Peak[channel] = abs(tS_Delay);
    }

    //R5.00 Render the reverb, passing in both the sample and the delayed sample (tS_Delay).
    tS_Delay = (this->*fptr_Rev_FX)(tSample, tS_Delay, channel);
   
    return tS_Delay;
}

//R5.00 Empty pass thru function.
float MakoDist01AudioProcessor::Mako_FX_Reverb_NoFX(float tSample, float tSVerb, int channel)
{
    return tSample;
}

//R5.00 REVERB WITH CHORUS EFFECT  - Calls the fixed setting Flange used in the reverb block.
float MakoDist01AudioProcessor::Mako_FX_Reverb_Chorus(float tSample, float tSVerb, int channel)
{
    float Echoes = 0.0f;

    //R2.22 Apply filters.
    float tS = Filter_Calc_BiQuad(tSVerb, channel, &fil_Rev_LP);
    if (50.001f < *Setting[e_RevHP]) tS = Filter_Calc_BiQuad(tS, channel, &fil_Rev_HP);

    //R4.30 Apply chorus.
    tS = Mako_FX_ReverbChorus(tS, channel) * .2f;

    //R4.30 Get current echoes. Store new echoes. Precalc Reverb Time and scaling.
    float Buffer_Fac = *Setting[e_RevTime] * .8f;
    for (int t = 0; t < Rev_Buffer_Count; t++)
    {
        //R4.30 Get current Echoes.
        Echoes += (Rev_Buffer[channel][t][RevB_Idx[channel][t]] * RevB_Gain[t]);

        //R4.30 Mix Buffer + New(tS)
        Rev_Buffer[channel][t][RevB_Idx[channel][t]] = (Rev_Buffer[channel][t][RevB_Idx[channel][t]] * Buffer_Fac) + tS;

        //R2.14 Inc buffer Index.
        RevB_Idx[channel][t]++;
        if (RevB_Max[channel][t] < RevB_Idx[channel][t]) RevB_Idx[channel][t] = 0;
    }
    
    //R5.00 Do ducking if required.
    if (DoRevDuck) Echoes = Mako_FX_Reverb_Ducking(Echoes, channel);

    //R5.00 Apply Modulation 2 effects here if selected.
    if (DoMod2Reverb) Echoes = Mako_Modulate2(Echoes, channel);

    //R4.30 Mix the dry and wet (reverb) signals. Apply Ducking.
    return (tSample * Reverb_Dry) + (Echoes * Rev_Echo_Gain * Reverb_Wet) * Reverb_BalLR[channel];
}

//R5.00 FLANGE BASED REVERB  - Calls the fixed setting Flange used in the reverb block.
float MakoDist01AudioProcessor::Mako_FX_Reverb_Flange(float tSample, float tSVerb, int channel)
{
    float Echoes = 0.0f;

    //R4.30 Apply filters.
    float tS = Filter_Calc_BiQuad(tSVerb, channel, &fil_Rev_LP);
    if (50.001f < *Setting[e_RevHP]) tS = Filter_Calc_BiQuad(tS, channel, &fil_Rev_HP);

    //R4.30 Scale for mixing with the delay buffers. tS + Buff should be 1.0 or less.
    tS *= .2f;

    //R4.30 Store the new signal in the delay buffers. Accumulate echoes as we go.
    float Buffer_Fac = *Setting[e_RevTime] * .8f;
    for (int t = 0; t < 16; t++)
    {
        //R4.30 Accumulate echoes.
        Echoes += Rev_Buffer[channel][t][RevB_Idx[channel][t]];

        //R4.30 Evenly mix Buffer + New(tS)
        Rev_Buffer[channel][t][RevB_Idx[channel][t]] = (Rev_Buffer[channel][t][RevB_Idx[channel][t]] * Buffer_Fac) + tS;

        //R2.14 Inc buffer Index.
        RevB_Idx[channel][t]++;
        if (RevB_Max[channel][t] < RevB_Idx[channel][t]) RevB_Idx[channel][t] = 0;
    }

    //R4.30 Apply Reverb Flange.
    Echoes = Mako_FX_ReverbFlange(Echoes, channel);

    //R5.00 Do ducking if required.
    if (DoRevDuck) Echoes = Mako_FX_Reverb_Ducking(Echoes, channel);

    //R5.00 Apply Modulation 2 effects here if selected.
    if (DoMod2Reverb) Echoes = Mako_Modulate2(Echoes, channel);

    //R4.30 Mix the dry and wet (reverb) signals. We need to add some vol for long decay times (x20).
    return (tSample * Reverb_Dry) + (Echoes * Reverb_Wet) * Reverb_BalLR[channel];
}


//R5.00 REVERB FLANGE - Fixed setting Flanger used in the reverb block.
float MakoDist01AudioProcessor::Mako_FX_ReverbFlange(float tSample, int channel)
{
    float idxf;
    int idx;
    int idx2;

    //R4.30 Store new sample in Ring buffer. 
    RevMod_B[channel][RevMod_B_Ring1[channel]] = tSample;

    //R5.00 Calc modulating index and the next sample to interpolate with.
    idxf = RevMod_B_Ring1[channel] - RevMod_B_Offset[channel];
    idx = int(idxf);
    float idxDiff = idxf - idx;
    idx = idx & 0x07FF;
    idx2 = idx - 1;
    idx2 = idx2 & 0x07FF;

    //R5.00 Interpolate between samples to remove crackle/disconinuity in modulated signal.
    float tModulated = (RevMod_B[channel][idx] * idxDiff) + (RevMod_B[channel][idx2] * (1.0f - idxDiff));

    //R4.30 Update our rotating index.
    RevMod_B_Offset[channel] += (RevMod_B_Rate[channel] * Rev_Flange_Rate);

    //R5.00 Alter our delay direction if needed.
    if (RevMod_B_Offset[channel] < 0.0f)
    {
        RevMod_B_Offset[channel] = 0.0f;              
        RevMod_B_Rate[channel] = RevMod_B_Rate_Up;
    }
    else if (Rev_Flange_Limit < RevMod_B_Offset[channel])
    {
        RevMod_B_Offset[channel] = Rev_Flange_Limit;  
        RevMod_B_Rate[channel] = RevMod_B_Rate_Down;
    }

    //R4.30 Update ring buffer position. Wrap around to 0 when we exceed the buffer size.
    RevMod_B_Ring1[channel] = (RevMod_B_Ring1[channel] + 1) & 0x07FF;

    //R4.30 Mix the dry and wet (chorus) signals. 
    return (tSample * (1.0f - *Setting[e_RevChor])) + (-tModulated * *Setting[e_RevChor]);
}

//R5.00 REVERB MODULATED - Tremolo effect used in the reverb block.
float MakoDist01AudioProcessor::Mako_FX_Reverb_Mod(float tSample, float tSVerb, int channel)
{
    float Echoes = 0.0f;

    //R2.22 Apply filters.
    float tS = tSVerb; //R2.22 Added PreDelay.
    tS = Filter_Calc_BiQuad(tS, channel, &fil_Rev_LP);
    if (50.001f < *Setting[e_RevHP]) tS = Filter_Calc_BiQuad(tS, channel, &fil_Rev_HP);

    //R4.30 Scale to (tS + Echo) to equal 1.0 with buffer below (.2 + .8).
    tS *= .2f;

    //R5.00 Store new echoes. Reduced to only 8 echoes instead of the full 16.
    float Buffer_Fac = *Setting[e_RevTime] * .8f;
    for (int t = 0; t < 8; t++)
    {
        //R4.30 Get current echoes.
        Echoes += Rev_Buffer[channel][t][RevB_Idx[channel][t]];

        //R4.30 Mix Buffer + New(tS).
        Rev_Buffer[channel][t][RevB_Idx[channel][t]] = (Rev_Buffer[channel][t][RevB_Idx[channel][t]] * Buffer_Fac) + tS;

        //R2.14 Inc buffer Index.
        RevB_Idx[channel][t]++;
        if (RevB_Max[channel][t] < RevB_Idx[channel][t]) RevB_Idx[channel][t] = 0;
    }

    //R4.30 Update the oscillator.
    RevMod_Osc1[channel] += RevMod_Osc1_Rate[channel] * *Setting[e_RevChor];

    //R4.30 Alter our oscillation direction if needed.
    if (RevMod_Osc1[channel] < 0.0f)
        RevMod_Osc1_Rate[channel] = RevMod_B_Rate_Up * .1f;   //R5.00 Based on Reverb Chorus Rate!
    else if (1.0f < RevMod_Osc1[channel])
        RevMod_Osc1_Rate[channel] = RevMod_B_Rate_Down * .1f; //R5.00 Based on Reverb Chorus Rate!

    //R4.30 Oscillate the echoes.
    Echoes = Echoes * RevMod_Osc1[channel];

    //R5.00 Do ducking if required.
    if (DoRevDuck) Echoes = Mako_FX_Reverb_Ducking(Echoes, channel);

    //R5.00 Apply Modulation 2 effects here if selected.
    if (DoMod2Reverb) Echoes = Mako_Modulate2(Echoes, channel);

    //R4.30 Mix the dry and wet (reverb) signals.
    return (tSample * Reverb_Dry) + (Echoes * Reverb_Wet) * Reverb_BalLR[channel];
}


//R5.00 REVERB CHORUS - Fixed setting Chorus used in the reverb block.
float MakoDist01AudioProcessor::Mako_FX_ReverbChorus(float tSample, int channel)
{
    float idxf;
    int idx;
    int idx2;

    //R1.00 Store new sample in Ring buffer. 
    RevMod_B[channel][RevMod_B_Ring1[channel]] = tSample;

    //R5.00 Calc modulating index and the next sample to interpolate with.
    idxf = RevMod_B_Ring1[channel] - RevMod_B_Offset[channel];
    idx = int(idxf);
    float idxDiff = idxf - idx;
    idx = idx & 0x07FF;
    idx2 = idx - 1;
    idx2 = idx2 & 0x07FF;

    //R5.00 Interpolate between samples to remove crackle/disconinuity in modulated signal.
    float tModulated = (RevMod_B[channel][idx] * idxDiff) + (RevMod_B[channel][idx2] * (1.0f - idxDiff));

    //R1.00 Update our rotating index.
    RevMod_B_Offset[channel] += RevMod_B_Rate[channel];

    //R1.00 Alter our delay direction if needed.
    if (RevMod_B_Offset[channel] < RevMod_B_Offset_Min[channel])
        RevMod_B_Rate[channel] = RevMod_B_Rate_Up;
    else if (RevMod_B_Offset_Max[channel] < RevMod_B_Offset[channel])
        RevMod_B_Rate[channel] = RevMod_B_Rate_Down;

    //R5.00 Update ring buffer position. Mask the values to keep it to 0-2048.
    RevMod_B_Ring1[channel] = (RevMod_B_Ring1[channel] + 1) & 0x7FF;

    //R4.00 Mix the dry and wet (chorus) signals. 
    return (tSample * (1.0f - *Setting[e_RevChor])) + (tModulated * *Setting[e_RevChor]);
}

//R5.00 Approximated Hyper Tangent function. Was slower than tanhf().
float MakoDist01AudioProcessor::Mako_TanH(float tSample)
{
    //R5.00 Get Absolute val and clip to 1.0f.
    //R5.00 Our math works best if the peak is 1/4 of normal.
    float tS = abs(tSample * .25f);

    //R5.00 Test for max value clipping.
    if (1.0f < tS)
        tS = 1.0f;
    else
       tS = (tS * 2.0f) - (tS * tS); //R5.00 Apply Approx TanH.

    //R5.00 Get the correct sign.
    if (tSample < 0.0f) tS = -tS;

    return tS;
}

//**********************************************************************
//S P E A K E R   I M P U L S E   R E S P O N S E 
//**********************************************************************
void MakoDist01AudioProcessor::Mako_IR_Set()
{
    //R5.00 Load both Left and Right speaker IRs.
    Mako_IR_Load_Left();
    Mako_IR_Load_Right();    
}

//R5.00 Get the left IR. Make RAW copy for mixing.
void MakoDist01AudioProcessor::Mako_IR_Load_Left()
{    
    Mako_SetIR_Fill(int(*Setting[e_IRL]), true, &TIRL[0]);
    for (int t = 0; t < 2048; t++) IRL_Raw[t] = TIRL[t];
}

//R5.00 Get the Right IR. Make RAW copy for mixing.
void MakoDist01AudioProcessor::Mako_IR_Load_Right()
{    
    Mako_SetIR_Fill(int(*Setting[e_IRR]), false, &TIRR[0]);
    for (int t = 0; t < 2048; t++) IRR_Raw[t] = TIRR[t];
}

//R5.00 Mix and save the Left IR.
void MakoDist01AudioProcessor::Mako_IR_Create_Left()
{   
    //R1.00 This sub uses TEMP vars in case they are being changed in EDITOR.
    float Max = 0.0f;
    float Max2 = 0.0f;
    float MixInv = 1.0f - *Setting[e_IRLVoice];
    float MixIR[2048];

    //R4.00 Get the raw LEFT and RIGHT IRs and then MIX them.
    //R4.00 If Shift is neg, shift base IR instead.
    
    //R5.00 Find possible alignment peaks for each.
    for (int t = 0; t < 250; t++)
    {
        if (Max < abs(IRL_Raw[t]))
        {
            Max = abs(IRL_Raw[t]);
            makoTempIRPeakL = t;
        }
        if (Max2 < abs(IRR_Raw[t]))
        {
            Max2 = abs(IRR_Raw[t]);
            makoTempIRPeakR = t;
        }
    }
    if (IRL_Raw[makoTempIRPeakL] < 0.0f)
        makoTempIRPeakLneg = true;
    else
        makoTempIRPeakLneg = false;

    if (IRR_Raw[makoTempIRPeakR] < 0.0f)
        makoTempIRPeakRneg = true;
    else
        makoTempIRPeakRneg = false;


    //R4.00 Mix the IRs together.
    int toff = *Setting[e_IRLSize];
    int Id;   
    float Phase = 1.0f; if (*Setting[e_IRLVol] < 0.0f) Phase = -1.0f;
    if (-1 < toff)
    {
        Id = -toff;
        for (int t = 0; t < 2048; t++)
        {
            if (Id < 0)
                TIRL[t] = (IRR_Raw[t] * *Setting[e_IRLVoice] * Phase);
            else
                TIRL[t] = (IRL_Raw[Id] * MixInv) + (IRR_Raw[t] * *Setting[e_IRLVoice] * Phase);
            Id++;            
        }

        for (int t = 0; t < toff; t++) IR_Vis_L1[t] = 0; 
        for (int t = toff; t < 100; t++) IR_Vis_L1[t] = IRL_Raw[t - toff];
        for (int t = 0; t < 100; t++) IR_Vis_L2[t] = IRR_Raw[t];
        makoEditorNeedsUpdated = true;
    }
    else
    {
        Id = toff;
        for (int t = 0; t < 2048; t++)
        {
            if (Id < 0)
                TIRL[t] = (IRL_Raw[t] * MixInv);
            else
                TIRL[t] = (IRL_Raw[t] * MixInv) + (IRR_Raw[Id] * *Setting[e_IRLVoice] * Phase);
            Id++;            
        }
        toff = abs(toff);
        for (int t = 0; t < toff; t++) IR_Vis_L2[t] = 0;
        for (int t = toff; t < 100; t++) IR_Vis_L2[t] = IRR_Raw[t - toff];
        for (int t = 0; t < 100; t++) IR_Vis_L1[t] = IRL_Raw[t];
        makoEditorNeedsUpdated = true;
    }   

    //R5.00 Normalize the newly created IR.
    Max = -9999.9f;
    for (int t = 0; t < 2048; t++)
    {
        if (Max < abs(TIRL[t])) Max = abs(TIRL[t]);
    }
    if (0.0f < Max)
    {
        float Fac = 1.0f / Max;
        for (int t = 0; t < 2048; t++) TIRL[t] = TIRL[t] * Fac;

    }
        
}

//R5.00 Mix and save the Left IR.
void MakoDist01AudioProcessor::Mako_IR_Create_Right()
{
    //R1.00 This sub uses TEMP vars in case they are being changed in EDITOR.
    float Max = 0.0f;
    float Max2 = 0.0f;
    float MixInv = 1.0f - *Setting[e_IRRVoice];
    float MixIR[2048];

    //R4.00 Get the raw LEFT and RIGHT IRs and then MIX them.
    //R4.00 If Shift is neg, shift base IR instead.
    
    //R5.00 Find possible alignment peaks for each.
    for (int t = 0; t < 250; t++)
    {
        if (Max < abs(IRL_Raw[t]))
        {
            Max = abs(IRL_Raw[t]);
            makoTempIRPeakL = t;
        }
        if (Max2 < abs(IRR_Raw[t]))
        {
            Max2 = abs(IRR_Raw[t]);
            makoTempIRPeakR = t;
        }
    }
    if (IRL_Raw[makoTempIRPeakL] < 0.0f)
        makoTempIRPeakLneg = true;
    else
        makoTempIRPeakLneg = false;

    if (IRR_Raw[makoTempIRPeakR] < 0.0f)
        makoTempIRPeakRneg = true;
    else
        makoTempIRPeakRneg = false;

    Max = 0.0f;


    //R4.00 Mix the IRs together.
    int toff = *Setting[e_IRRSize];
    int Id;
    float Phase = 1.0f; if (*Setting[e_IRRVol] < 0.0f) Phase = -1.0f;
    if (-1 < toff)
    {
        Id = -toff;
        for (int t = 0; t < 2048; t++)
        {
            if (Id < 0)
                TIRR[t] = (IRR_Raw[t] * *Setting[e_IRRVoice] * Phase);
            else
                TIRR[t] = (IRL_Raw[Id] * MixInv) + (IRR_Raw[t] * *Setting[e_IRRVoice] * Phase);
            Id++;
        }

        for (int t = 0; t < toff; t++) IR_Vis_R1[t] = 0;
        for (int t = toff; t < 100; t++) IR_Vis_R1[t] = IRL_Raw[t - toff];
        for (int t = 0; t < 100; t++) IR_Vis_R2[t] = IRR_Raw[t];
        makoEditorNeedsUpdated = true;
    }
    else
    {
        Id = toff;
        for (int t = 0; t < 2048; t++)
        {
            if (Id < 0)
                TIRR[t] = (IRR_Raw[t] * MixInv);
            else
                TIRR[t] = (IRL_Raw[t] * MixInv) + (IRR_Raw[Id] * *Setting[e_IRRVoice] * Phase);
            Id++;
        }
        toff = abs(toff);
        for (int t = 0; t < toff; t++) IR_Vis_R2[t] = 0;
        for (int t = toff; t < 100; t++) IR_Vis_R2[t] = IRR_Raw[t - toff];
        for (int t = 0; t < 100; t++) IR_Vis_R1[t] = IRL_Raw[t];
        makoEditorNeedsUpdated = true;
    }

    //R5.00 Normalize the newly created IR.
    Max = -9999.9f;
    for (int t = 0; t < 2048; t++)
    {
        if (Max < abs(TIRR[t])) Max = abs(TIRR[t]);
    }
    if (0.0f < Max)
    {
        float Fac = 1.0f / Max;
        for (int t = 0; t < 2048; t++) TIRR[t] = TIRR[t] * Fac;

    }
}

//R5.00 Setup CAB IR length/size in samples: 1024/2048.
void MakoDist01AudioProcessor::Mako_SetIRQual()
{
    if (*Setting[e_IRQual] < .5f)
    {
        IRL_Qual_Max = 1024;
        IRL_Qual_Mask = 1023; //R5.00 0x03FF
        IRR_Qual_Max = 1024;
        IRR_Qual_Mask = 1023; //R5.00 0x03FF
    }
    else
    {
        //R5.00 Setup Left IR.
        if (makoIRL_Len < 2048)
        {
            IRL_Qual_Max = 1024;
            IRL_Qual_Mask = 1023; //R5.00 0x03FF
        }
        else
        {
            IRL_Qual_Max = 2048;
            IRL_Qual_Mask = 2047; //R5.00 0x07FF
        }

        //R5.00 Setup Right IR.
        if (makoIRR_Len < 2048)
        {
            IRR_Qual_Max = 1024;
            IRR_Qual_Mask = 1023; //R5.00 0x03FF
        }
        else
        {
            IRR_Qual_Max = 2048;
            IRR_Qual_Mask = 2047; //R5.00 0x07FF
        }
    }

}

void MakoDist01AudioProcessor::Mako_SetIR_Fill(int Idx, bool IsLeft, float IR[2048])
{
    //R5.00 Clear the passed in IR.
    IR[0] = 1.0f;
    for (int t = 1; t < 2048; t++) IR[t] = 0.0f;

    //R5.00 if the program is uninitialized, load IRs from file (editor has not been loaded yet).
    //if ((EDITOR_Loaded) || (Idx < 20))
    //{
        switch (Idx)
        {
        case 0: IR[0] = 1.0f; break;
        case 1:  for (int t = 0; t < 1024; t++) IR[t] = TIR1[t]; break;
        case 2:  for (int t = 0; t < 1024; t++) IR[t] = TIR2[t]; break;
        case 3:  for (int t = 0; t < 1024; t++) IR[t] = TIR3[t]; break;
        case 4:  for (int t = 0; t < 1024; t++) IR[t] = TIR4[t]; break;
        case 5:  for (int t = 0; t < 1024; t++) IR[t] = TIR5[t]; break;
        case 6:  for (int t = 0; t < 1024; t++) IR[t] = TIR6[t]; break;
        case 7:  for (int t = 0; t < 1024; t++) IR[t] = TIR7[t]; break;
        case 8:  for (int t = 0; t < 1024; t++) IR[t] = TIR8[t]; break;
        case 9:  for (int t = 0; t < 1024; t++) IR[t] = TIR9[t]; break;
        case 10:  for (int t = 0; t < 1024; t++) IR[t] = TIR10[t]; break;
        case 11:  for (int t = 0; t < 1024; t++) IR[t] = TIR11[t]; break;
        case 12:  for (int t = 0; t < 1024; t++) IR[t] = TIR12[t]; break;
        case 13:  for (int t = 0; t < 1024; t++) IR[t] = TIR13[t]; break;
        case 14:  for (int t = 0; t < 1024; t++) IR[t] = TIR14[t]; break;
        case 15:  for (int t = 0; t < 1024; t++) IR[t] = TIR15[t]; break;
        case 16:  for (int t = 0; t < 1024; t++) IR[t] = TIR16[t]; break;
        case 17:  for (int t = 0; t < 1024; t++) IR[t] = TIR17[t]; break;
        case 18:  for (int t = 0; t < 1024; t++) IR[t] = TIR18[t]; break;
        case 19:  for (int t = 0; t < 1024; t++) IR[t] = TIR19[t]; break;
        default:
            if (IsLeft)
                FILE_Mako_IR_Load_Wave(DefIR_Path[Idx], Idx, &makoIRL_Len, &IR[0]);
            else
                FILE_Mako_IR_Load_Wave(DefIR_Path[Idx], Idx, &makoIRR_Len, &IR[0]);
            break;
        }
    
}


//R5.00 Load an IR file. 
void MakoDist01AudioProcessor::FILE_Mako_IR_Load_Wave(juce::String tFile, int index, int* IR_Len, float IR[2048])
{
    float max = 0.0f;
    float VScale = 1.0f;
    float tV;
    int maxIdx = 0;    
    int LIS = 0;

    //R5.00 handle empty IR slots.
    if (tFile == "")
    {
        for (int t = 0; t < 2048; t++) IR[t] = 0.0f;
        IR[0] = 1.0f;
        *IR_Len = 0;
        return;
    }


    //R5.00 Setup JUCE variables to read the WAVE file.
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::File jFile = juce::File::File(tFile);
    formatManager.registerBasicFormats();
    auto fileBuffer = juce::AudioBuffer < float >::AudioBuffer();
    std::unique_ptr<juce::AudioFormatReader> reader(formatManager.createReaderFor(jFile));

    //R5.00 Read the WAVE file.
    if (reader.get() != nullptr)
    {
        //R5.00 Left here in case we want to check duration.
        //auto duration = (float)reader->lengthInSamples / reader->sampleRate;              
        //if (duration < 1)

        auto SampCount = (float)reader->lengthInSamples;
        if ((SampCount < 3000) && (reader->sampleRate < 50000))
        {
            fileBuffer.setSize((int)reader->numChannels, (int)reader->lengthInSamples);
            reader->read(&fileBuffer, 0, (int)reader->lengthInSamples, 0, true, false);

            LIS = (int)reader->lengthInSamples;
            if (2048 < LIS) LIS = 2048;           //R5.00 Limit to 2048 samples.

            //R5.00 Get the IR Length.
            *IR_Len = 2048;
            if (LIS < 1200) *IR_Len = 1024;

            //R5.00 Get the max val in case we need to normalize the IR to 1.0 max.
            for (int t = 0; t < LIS; t++)
            {
                tV = fileBuffer.getSample(0, t);
                
                if (max < abs(tV))
                {
                    max = abs(tV);
                    maxIdx = t;
                }
            }

            //R5.00 Check for IR scale requirements.
            if (0.0f < max)  VScale = 1.0f / max;

            //R5.00 Store the WAVE file data into our Temporary IR buffer.
            for (int t = 0; t < LIS; t++) IR[t] = VScale * fileBuffer.getSample(0, t);
            for (int t = LIS; t < 2048; t++) IR[t] = 0.0f;
        }
        else
        {
            //R5.00 Handle File errors.            
            if (mako_Error_Level < 1)
            {
                mako_Error_Level = 1;
                mako_Error_String = "ERR: Speaker IR file (" + std::to_string(index) + ") size is invalid (1024/2048).";
            }

            for (int t = 0; t < 2048; t++) IR[t] = 0.0f;
            IR[0] = 1.0f;
            *IR_Len = 0;
        }
    }
    else
    {
        //R5.00 Handle File errors.
        if (mako_Error_Level < 2)
        {
            mako_Error_Level = 2;
            mako_Error_String = "ERR: Speaker IR file (" + std::to_string(index) + ") is missing or invalid.";
        }

        for (int t = 0; t < 2048; t++) IR[t] = 0.0f;
        IR[0] = 1.0f;
        *IR_Len = 0;
    }

}


//R4.00 BASIC.
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode0()
{
    RevB_Gain[0] = .372716f;
    RevB_Max[0][0] = 4670;
    RevB_Max[1][0] = 4751;
    RevB_Gain[1] = .494920f;
    RevB_Max[0][1] = 9147;
    RevB_Max[1][1] = 9702;
    RevB_Gain[2] = .587023f;
    RevB_Max[0][2] = 12843;
    RevB_Max[1][2] = 12903;
    RevB_Gain[3] = -.684522f;
    RevB_Max[0][3] = 17554;
    RevB_Max[1][3] = 18266;
    RevB_Gain[4] = -.700000f;
    RevB_Max[0][4] = 22666;
    RevB_Max[1][4] = 22768;
    RevB_Gain[5] = .8f;
    RevB_Max[0][5] = 26336;
    RevB_Max[1][5] = 27167;
    RevB_Gain[6] = -.956161f;
    RevB_Max[0][6] = 31599;
    RevB_Max[1][6] = 31934;
    RevB_Gain[7] = .955815f;
    RevB_Max[0][7] = 35322;
    RevB_Max[1][7] = 36631;
    RevB_Gain[8] = .846753f;
    RevB_Max[0][8] = 39810;
    RevB_Max[1][8] = 40362;
    RevB_Gain[9] = -.706537f;
    RevB_Max[0][9] = 44722;
    RevB_Max[1][9] = 44254;
    RevB_Gain[10] = .607946f;
    RevB_Max[0][10] = 49358;
    RevB_Max[1][10] = 49851;
    RevB_Gain[11] = -.538731f;
    RevB_Max[0][11] = 53735;
    RevB_Max[1][11] = 53649;
    RevB_Gain[12] = .467733f;
    RevB_Max[0][12] = 59242;
    RevB_Max[1][12] = 57869;
    RevB_Gain[13] = -.349330f;
    RevB_Max[0][13] = 62550;
    RevB_Max[1][13] = 62473;
    RevB_Gain[14] = .278476f;
    RevB_Max[0][14] = 66834;
    RevB_Max[1][14] = 66767;
    RevB_Gain[15] = -.156921f;
    RevB_Max[0][15] = 71706;
    RevB_Max[1][15] = 71826;


}

//R4.00 SLAP SMEAR.
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode1()
{
    RevB_Gain[0] = -1.185651E-03f;
    RevB_Max[0][0] = 4332;
    RevB_Max[1][0] = 5132;
    RevB_Gain[1] = .1188914f;
    RevB_Max[0][1] = 8402;
    RevB_Max[1][1] = 9239;
    RevB_Gain[2] = -.3848826f;
    RevB_Max[0][2] = 13317;
    RevB_Max[1][2] = 14223;
    RevB_Gain[3] = .3194438f;
    RevB_Max[0][3] = 17367;
    RevB_Max[1][3] = 18007;
    RevB_Gain[4] = .1176973f;
    RevB_Max[0][4] = 22903;
    RevB_Max[1][4] = 22174;
    RevB_Gain[5] = -.5027322f;
    RevB_Max[0][5] = 26266;
    RevB_Max[1][5] = 26931;
    RevB_Gain[6] = .7059703f;
    RevB_Max[0][6] = 32144;
    RevB_Max[1][6] = 30791;
    RevB_Gain[7] = -.7168727f;
    RevB_Max[0][7] = 35775;
    RevB_Max[1][7] = 36704;
    RevB_Gain[8] = .992442f;
    RevB_Max[0][8] = 39802;
    RevB_Max[1][8] = 39754;
    RevB_Gain[9] = -1.0f;
    RevB_Max[0][9] = 45444;
    RevB_Max[1][9] = 45392;
    RevB_Gain[10] = .6304718f;
    RevB_Max[0][10] = 49529;
    RevB_Max[1][10] = 49081;
    RevB_Gain[11] = -.2074285f;
    RevB_Max[0][11] = 53819;
    RevB_Max[1][11] = 54077;
    RevB_Gain[12] = -4.904115E-02f;
    RevB_Max[0][12] = 58918;
    RevB_Max[1][12] = 58958;
    RevB_Gain[13] = .3219758f;
    RevB_Max[0][13] = 63431;
    RevB_Max[1][13] = 62385;
    RevB_Gain[14] = -.5606492f;
    RevB_Max[0][14] = 66935;
    RevB_Max[1][14] = 66956;
    RevB_Gain[15] = .6529667f;
    RevB_Max[0][15] = 72664;
    RevB_Max[1][15] = 71883;

}

//R4.00 HAUNTED.
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode2()
{
    RevB_Gain[0] = .732154f;
    RevB_Max[0][0] = 5120;
    RevB_Max[1][0] = 4996;
    RevB_Gain[1] = 1.000000f;
    RevB_Max[0][1] = 9632;
    RevB_Max[1][1] = 9089;
    RevB_Gain[2] = -.832007f;
    RevB_Max[0][2] = 13652;
    RevB_Max[1][2] = 13571;
    RevB_Gain[3] = .266124f;
    RevB_Max[0][3] = 18270;
    RevB_Max[1][3] = 18463;
    RevB_Gain[4] = -.451646f;
    RevB_Max[0][4] = 22544;
    RevB_Max[1][4] = 23226;
    RevB_Gain[5] = .425845f;
    RevB_Max[0][5] = 27680;
    RevB_Max[1][5] = 26979;
    RevB_Gain[6] = -1.000000f;
    RevB_Max[0][6] = 31133;
    RevB_Max[1][6] = 31925;
    RevB_Gain[7] = .909631f;
    RevB_Max[0][7] = 36568;
    RevB_Max[1][7] = 36737;
    RevB_Gain[8] = -.404365f;
    RevB_Max[0][8] = 39961;
    RevB_Max[1][8] = 40003;
    RevB_Gain[9] = -.325968f;
    RevB_Max[0][9] = 45518;
    RevB_Max[1][9] = 45709;
    RevB_Gain[10] = -.152019f;
    RevB_Max[0][10] = 49961;
    RevB_Max[1][10] = 49634;
    RevB_Gain[11] = -.265898f;
    RevB_Max[0][11] = 54105;
    RevB_Max[1][11] = 53382;
    RevB_Gain[12] = .393216f;
    RevB_Max[0][12] = 59009;
    RevB_Max[1][12] = 58661;
    RevB_Gain[13] = -.455110f;
    RevB_Max[0][13] = 62892;
    RevB_Max[1][13] = 62291;
    RevB_Gain[14] = -.869183f;
    RevB_Max[0][14] = 67850;
    RevB_Max[1][14] = 66811;
    RevB_Gain[15] = .700000f;
    RevB_Max[0][15] = 71294;
    RevB_Max[1][15] = 72407;

}

//R4.00 Stereo
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode3()
{
    RevB_Gain[0] = -1.000000f;
    RevB_Max[0][0] = 2207;
    RevB_Max[1][0] = 4148;
    RevB_Gain[1] = .934283f;
    RevB_Max[0][1] = 5433;
    RevB_Max[1][1] = 8914;
    RevB_Gain[2] = .798198f;
    RevB_Max[0][2] = 9496;
    RevB_Max[1][2] = 13077;
    RevB_Gain[3] = -.678104f;
    RevB_Max[0][3] = 12133;
    RevB_Max[1][3] = 17725;
    RevB_Gain[4] = -.405933f;
    RevB_Max[0][4] = 20202;
    RevB_Max[1][4] = 22917;
    RevB_Gain[5] = .368131f;
    RevB_Max[0][5] = 26615;
    RevB_Max[1][5] = 23149;
    RevB_Gain[6] = -.782931f;
    RevB_Max[0][6] = 28192;
    RevB_Max[1][6] = 29536;
    RevB_Gain[7] = -.263157f;
    RevB_Max[0][7] = 31367;
    RevB_Max[1][7] = 35442;
    RevB_Gain[8] = -.263157f;
    RevB_Max[0][8] = 35541;
    RevB_Max[1][8] = 40677;
    RevB_Gain[9] = -.882931f;
    RevB_Max[0][9] = 38252;
    RevB_Max[1][9] = 47732;
    RevB_Gain[10] = .368131f;
    RevB_Max[0][10] = 42212;
    RevB_Max[1][10] = 49420;
    RevB_Gain[11] = -.405933f;
    RevB_Max[0][11] = 45629;
    RevB_Max[1][11] = 53663;
    RevB_Gain[12] = -.678104f;
    RevB_Max[0][12] = 56612;
    RevB_Max[1][12] = 58514;
    RevB_Gain[13] = .798198f;
    RevB_Max[0][13] = 61840;
    RevB_Max[1][13] = 60425;
    RevB_Gain[14] = .934283f;
    RevB_Max[0][14] = 70520;
    RevB_Max[1][14] = 63592;
    RevB_Gain[15] = -.30000f;
    RevB_Max[0][15] = 71582;
    RevB_Max[1][15] = 72646;

}

//R4.30 Springy
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode4()
{
    RevB_Gain[0] = -.704351f;
    RevB_Max[0][0] = 4798;
    RevB_Max[1][0] = 4040;
    RevB_Gain[1] = -.984522f;
    RevB_Max[0][1] = 9266;
    RevB_Max[1][1] = 9391;
    RevB_Gain[2] = -1.000000f;
    RevB_Max[0][2] = 13637;
    RevB_Max[1][2] = 13944;
    RevB_Gain[3] = .756161f;
    RevB_Max[0][3] = 17666;
    RevB_Max[1][3] = 18729;
    RevB_Gain[4] = -.701780f;
    RevB_Max[0][4] = 21887;
    RevB_Max[1][4] = 21776;
    RevB_Gain[5] = .603781f;
    RevB_Max[0][5] = 27295;
    RevB_Max[1][5] = 27338;
    RevB_Gain[6] = -.417887f;
    RevB_Max[0][6] = 30946;
    RevB_Max[1][6] = 31312;
    RevB_Gain[7] = .364175f;
    RevB_Max[0][7] = 35922;
    RevB_Max[1][7] = 35631;
    RevB_Gain[8] = .308302f;
    RevB_Max[0][8] = 40421;
    RevB_Max[1][8] = 41200;
    RevB_Gain[9] = -.235045f;
    RevB_Max[0][9] = 44692;
    RevB_Max[1][9] = 44390;
    RevB_Gain[10] = .128516f;
    RevB_Max[0][10] = 48807;
    RevB_Max[1][10] = 48926;
    RevB_Gain[11] = .083362f;
    RevB_Max[0][11] = 53744;
    RevB_Max[1][11] = 54419;
    RevB_Gain[12] = -.075837f;
    RevB_Max[0][12] = 59040;
    RevB_Max[1][12] = 58146;
    RevB_Gain[13] = .047945f;
    RevB_Max[0][13] = 62703;
    RevB_Max[1][13] = 63561;
    RevB_Gain[14] = .020879f;
    RevB_Max[0][14] = 67931;
    RevB_Max[1][14] = 66898;
    RevB_Gain[15] = -.05000f;
    RevB_Max[0][15] = 71547;
    RevB_Max[1][15] = 71602;

}

//R4.00 Flange verb
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode5()
{
    RevB_Gain[0] = .747714f;
    RevB_Max[0][0] = 4820;
    RevB_Max[1][0] = 4701;
    RevB_Gain[1] = -1.000000f;
    RevB_Max[0][1] = 9601;
    RevB_Max[1][1] = 8925;
    RevB_Gain[2] = .509121f;
    RevB_Max[0][2] = 13416;
    RevB_Max[1][2] = 13457;
    RevB_Gain[3] = -.597189f;
    RevB_Max[0][3] = 18072;
    RevB_Max[1][3] = 17674;
    RevB_Gain[4] = .511270f;
    RevB_Max[0][4] = 23059;
    RevB_Max[1][4] = 22736;
    RevB_Gain[5] = -.238252f;
    RevB_Max[0][5] = 27485;
    RevB_Max[1][5] = 26555;
    RevB_Gain[6] = .380602f;
    RevB_Max[0][6] = 30927;
    RevB_Max[1][6] = 30971;
    RevB_Gain[7] = .313804f;
    RevB_Max[0][7] = 36641;
    RevB_Max[1][7] = 35888;
    RevB_Gain[8] = .321968f;
    RevB_Max[0][8] = 39908;
    RevB_Max[1][8] = 40466;
    RevB_Gain[9] = -.304256f;
    RevB_Max[0][9] = 44715;
    RevB_Max[1][9] = 44861;
    RevB_Gain[10] = -.236970f;
    RevB_Max[0][10] = 48778;
    RevB_Max[1][10] = 49363;
    RevB_Gain[11] = .197365f;
    RevB_Max[0][11] = 54377;
    RevB_Max[1][11] = 54183;
    RevB_Gain[12] = .165404f;
    RevB_Max[0][12] = 57755;
    RevB_Max[1][12] = 58975;
    RevB_Gain[13] = -.174817f;
    RevB_Max[0][13] = 63285;
    RevB_Max[1][13] = 63105;
    RevB_Gain[14] = -.144482f;
    RevB_Max[0][14] = 66932;
    RevB_Max[1][14] = 67997;
    RevB_Gain[15] = .102314f;
    RevB_Max[0][15] = 72446;
    RevB_Max[1][15] = 71318;

}

//R4.00 MEDIUM ROOM
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode6()
{
    RevB_Gain[0] = -.050745f;
    RevB_Max[0][0] = 4332;
    RevB_Max[1][0] = 3893;
    RevB_Gain[1] = -.395454f;
    RevB_Max[0][1] = 8348;
    RevB_Max[1][1] = 8723;
    RevB_Gain[2] = -.540994f;
    RevB_Max[0][2] = 13905;
    RevB_Max[1][2] = 13843;
    RevB_Gain[3] = -.617648f;
    RevB_Max[0][3] = 17359;
    RevB_Max[1][3] = 18476;
    RevB_Gain[4] = .536837f;
    RevB_Max[0][4] = 23159;
    RevB_Max[1][4] = 22413;
    RevB_Gain[5] = .713308f;
    RevB_Max[0][5] = 27025;
    RevB_Max[1][5] = 27724;
    RevB_Gain[6] = -.712319f;
    RevB_Max[0][6] = 31055;
    RevB_Max[1][6] = 31690;
    RevB_Gain[7] = -.867768f;
    RevB_Max[0][7] = 35678;
    RevB_Max[1][7] = 36690;
    RevB_Gain[8] = -.697008f;
    RevB_Max[0][8] = 40761;
    RevB_Max[1][8] = 40136;
    RevB_Gain[9] = -.357715f;
    RevB_Max[0][9] = 45025;
    RevB_Max[1][9] = 44470;
    RevB_Gain[10] = -.325792f;
    RevB_Max[0][10] = 49834;
    RevB_Max[1][10] = 49549;
    RevB_Gain[11] = .526544f;
    RevB_Max[0][11] = 54267;
    RevB_Max[1][11] = 54680;
    RevB_Gain[12] = -.568473f;
    RevB_Max[0][12] = 58774;
    RevB_Max[1][12] = 58897;
    RevB_Gain[13] = .712998f;
    RevB_Max[0][13] = 63591;
    RevB_Max[1][13] = 63475;
    RevB_Gain[14] = 1.000000f;
    RevB_Max[0][14] = 67954;
    RevB_Max[1][14] = 67531;
    RevB_Gain[15] = -.542133f;
    RevB_Max[0][15] = 72039;
    RevB_Max[1][15] = 71955;

}

//R4.00 SMALL ROOM
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode7()
{
    RevB_Gain[0] = -.542133f;
    RevB_Max[0][0] = 4033;
    RevB_Max[1][0] = 4061;
    RevB_Gain[1] = 1.000000f;
    RevB_Max[0][1] = 8521;
    RevB_Max[1][1] = 9164;
    RevB_Gain[2] = .712998f;
    RevB_Max[0][2] = 14200;
    RevB_Max[1][2] = 14106;
    RevB_Gain[3] = -.568473f;
    RevB_Max[0][3] = 17625;
    RevB_Max[1][3] = 17514;
    RevB_Gain[4] = .526544f;
    RevB_Max[0][4] = 22038;
    RevB_Max[1][4] = 22799;
    RevB_Gain[5] = -.325792f;
    RevB_Max[0][5] = 27296;
    RevB_Max[1][5] = 27122;
    RevB_Gain[6] = -.357715f;
    RevB_Max[0][6] = 32227;
    RevB_Max[1][6] = 31573;
    RevB_Gain[7] = -.697008f;
    RevB_Max[0][7] = 36334;
    RevB_Max[1][7] = 35306;
    RevB_Gain[8] = -.867768f;
    RevB_Max[0][8] = 40153;
    RevB_Max[1][8] = 41232;
    RevB_Gain[9] = -.712319f;
    RevB_Max[0][9] = 45416;
    RevB_Max[1][9] = 44256;
    RevB_Gain[10] = .713308f;
    RevB_Max[0][10] = 49093;
    RevB_Max[1][10] = 49919;
    RevB_Gain[11] = .536837f;
    RevB_Max[0][11] = 54212;
    RevB_Max[1][11] = 54680;
    RevB_Gain[12] = -.617648f;
    RevB_Max[0][12] = 57766;
    RevB_Max[1][12] = 58945;
    RevB_Gain[13] = -.540994f;
    RevB_Max[0][13] = 63377;
    RevB_Max[1][13] = 62828;
    RevB_Gain[14] = -.395454f;
    RevB_Max[0][14] = 67762;
    RevB_Max[1][14] = 67005;
    RevB_Gain[15] = -.050745f;
    RevB_Max[0][15] = 72421;
    RevB_Max[1][15] = 71393;

}

//R4.00 BOX
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode8()
{
    RevB_Gain[0] = -.704351f;
    RevB_Max[0][0] = 4798;
    RevB_Max[1][0] = 4040;
    RevB_Gain[1] = -.984522f;
    RevB_Max[0][1] = 9266;
    RevB_Max[1][1] = 9391;
    RevB_Gain[2] = -1.000000f;
    RevB_Max[0][2] = 13637;
    RevB_Max[1][2] = 13944;
    RevB_Gain[3] = .756161f;
    RevB_Max[0][3] = 17666;
    RevB_Max[1][3] = 18729;
    RevB_Gain[4] = -.701780f;
    RevB_Max[0][4] = 21887;
    RevB_Max[1][4] = 21776;
    RevB_Gain[5] = .603781f;
    RevB_Max[0][5] = 27295;
    RevB_Max[1][5] = 27338;
    RevB_Gain[6] = -.417887f;
    RevB_Max[0][6] = 30946;
    RevB_Max[1][6] = 31312;
    RevB_Gain[7] = .364175f;
    RevB_Max[0][7] = 35922;
    RevB_Max[1][7] = 35631;
    RevB_Gain[8] = .308302f;
    RevB_Max[0][8] = 40421;
    RevB_Max[1][8] = 41200;
    RevB_Gain[9] = -.235045f;
    RevB_Max[0][9] = 44692;
    RevB_Max[1][9] = 44390;
    RevB_Gain[10] = .128516f;
    RevB_Max[0][10] = 48807;
    RevB_Max[1][10] = 48926;
    RevB_Gain[11] = .083362f;
    RevB_Max[0][11] = 53744;
    RevB_Max[1][11] = 54419;
    RevB_Gain[12] = -.075837f;
    RevB_Max[0][12] = 59040;
    RevB_Max[1][12] = 58146;
    RevB_Gain[13] = .047945f;
    RevB_Max[0][13] = 62703;
    RevB_Max[1][13] = 63561;
    RevB_Gain[14] = .020879f;
    RevB_Max[0][14] = 67931;
    RevB_Max[1][14] = 66898;
    RevB_Gain[15] = .000000f;
    RevB_Max[0][15] = 71547;
    RevB_Max[1][15] = 71602;

}

//R4.00 Room 2 Nature
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode9()
{
    RevB_Gain[0] = .363553f;
    RevB_Max[0][0] = 4570;
    RevB_Max[1][0] = 4725;
    RevB_Gain[1] = .781771f;
    RevB_Max[0][1] = 8709;
    RevB_Max[1][1] = 9560;
    RevB_Gain[2] = -1.000000f;
    RevB_Max[0][2] = 13127;
    RevB_Max[1][2] = 13973;
    RevB_Gain[3] = .854110f;
    RevB_Max[0][3] = 17578;
    RevB_Max[1][3] = 17492;
    RevB_Gain[4] = .752091f;
    RevB_Max[0][4] = 22596;
    RevB_Max[1][4] = 22649;
    RevB_Gain[5] = -.652835f;
    RevB_Max[0][5] = 27675;
    RevB_Max[1][5] = 27695;
    RevB_Gain[6] = -.672523f;
    RevB_Max[0][6] = 31374;
    RevB_Max[1][6] = 31529;
    RevB_Gain[7] = .584632f;
    RevB_Max[0][7] = 35271;
    RevB_Max[1][7] = 36082;
    RevB_Gain[8] = -.447742f;
    RevB_Max[0][8] = 40568;
    RevB_Max[1][8] = 40761;
    RevB_Gain[9] = .400295f;
    RevB_Max[0][9] = 44510;
    RevB_Max[1][9] = 44935;
    RevB_Gain[10] = .469205f;
    RevB_Max[0][10] = 50172;
    RevB_Max[1][10] = 49330;
    RevB_Gain[11] = .524922f;
    RevB_Max[0][11] = 54031;
    RevB_Max[1][11] = 53558;
    RevB_Gain[12] = .814592f;
    RevB_Max[0][12] = 58624;
    RevB_Max[1][12] = 57894;
    RevB_Gain[13] = .994497f;
    RevB_Max[0][13] = 63459;
    RevB_Max[1][13] = 62793;
    RevB_Gain[14] = -.700032f;
    RevB_Max[0][14] = 67233;
    RevB_Max[1][14] = 67490;
    RevB_Gain[15] = .151264f;
    RevB_Max[0][15] = 71271;
    RevB_Max[1][15] = 72428;

}

//R4.00 Fields
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode10()
{
    //GOOD Fields
    RevB_Gain[0] = .009332f;
    RevB_Max[0][0] = 4343;
    RevB_Max[1][0] = 3764;
    RevB_Gain[1] = -.013183f;
    RevB_Max[0][1] = 9015;
    RevB_Max[1][1] = 8878;
    RevB_Gain[2] = .027363f;
    RevB_Max[0][2] = 12972;
    RevB_Max[1][2] = 13549;
    RevB_Gain[3] = -.042631f;
    RevB_Max[0][3] = 18523;
    RevB_Max[1][3] = 18641;
    RevB_Gain[4] = -.068719f;
    RevB_Max[0][4] = 22195;
    RevB_Max[1][4] = 22211;
    RevB_Gain[5] = -.072181f;
    RevB_Max[0][5] = 26412;
    RevB_Max[1][5] = 27219;
    RevB_Gain[6] = .096924f;
    RevB_Max[0][6] = 32099;
    RevB_Max[1][6] = 31463;
    RevB_Gain[7] = -.132279f;
    RevB_Max[0][7] = 36640;
    RevB_Max[1][7] = 35961;
    RevB_Gain[8] = .220779f;
    RevB_Max[0][8] = 40977;
    RevB_Max[1][8] = 40892;
    RevB_Gain[9] = .295687f;
    RevB_Max[0][9] = 44537;
    RevB_Max[1][9] = 45088;
    RevB_Gain[10] = .422045f;
    RevB_Max[0][10] = 49012;
    RevB_Max[1][10] = 48921;
    RevB_Gain[11] = -.451307f;
    RevB_Max[0][11] = 53432;
    RevB_Max[1][11] = 53339;
    RevB_Gain[12] = .743298f;
    RevB_Max[0][12] = 57827;
    RevB_Max[1][12] = 58642;
    RevB_Gain[13] = 1.000000f;
    RevB_Max[0][13] = 63136;
    RevB_Max[1][13] = 62496;
    RevB_Gain[14] = -.710352f;
    RevB_Max[0][14] = 67422;
    RevB_Max[1][14] = 67533;
    RevB_Gain[15] = -.263777f;
    RevB_Max[0][15] = 72315;
    RevB_Max[1][15] = 71783;

}

//R4.00 Garage
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode11()
{
    RevB_Gain[0] = -1.185651E-03f;
    RevB_Max[0][0] = 4332;
    RevB_Max[1][0] = 5132;
    RevB_Gain[1] = .1188914f;
    RevB_Max[0][1] = 8402;
    RevB_Max[1][1] = 9239;
    RevB_Gain[2] = -.3848826f;
    RevB_Max[0][2] = 13317;
    RevB_Max[1][2] = 14223;
    RevB_Gain[3] = .3194438f;
    RevB_Max[0][3] = 17367;
    RevB_Max[1][3] = 18007;
    RevB_Gain[4] = .1176973f;
    RevB_Max[0][4] = 22903;
    RevB_Max[1][4] = 22174;
    RevB_Gain[5] = -.5027322f;
    RevB_Max[0][5] = 26266;
    RevB_Max[1][5] = 26931;
    RevB_Gain[6] = .7059703f;
    RevB_Max[0][6] = 32144;
    RevB_Max[1][6] = 30791;
    RevB_Gain[7] = -.7168727f;
    RevB_Max[0][7] = 35775;
    RevB_Max[1][7] = 36704;
    RevB_Gain[8] = .992442f;
    RevB_Max[0][8] = 39802;
    RevB_Max[1][8] = 39754;
    RevB_Gain[9] = -1.0f;
    RevB_Max[0][9] = 45444;
    RevB_Max[1][9] = 45392;
    RevB_Gain[10] = .6304718f;
    RevB_Max[0][10] = 49529;
    RevB_Max[1][10] = 49081;
    RevB_Gain[11] = -.2074285f;
    RevB_Max[0][11] = 53819;
    RevB_Max[1][11] = 54077;
    RevB_Gain[12] = -4.904115E-02f;
    RevB_Max[0][12] = 58918;
    RevB_Max[1][12] = 58958;
    RevB_Gain[13] = .3219758f;
    RevB_Max[0][13] = 63431;
    RevB_Max[1][13] = 62385;
    RevB_Gain[14] = -.5606492f;
    RevB_Max[0][14] = 66935;
    RevB_Max[1][14] = 66956;
    RevB_Gain[15] = .6529667f;
    RevB_Max[0][15] = 72664;
    RevB_Max[1][15] = 71883;
}

//R4.00 TremVerb
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode12()
{
    RevB_Gain[0] = -1.185651E-03f;
    RevB_Max[0][0] = 4332;
    RevB_Max[1][0] = 5132;
    RevB_Gain[1] = .1188914f;
    RevB_Max[0][1] = 8402;
    RevB_Max[1][1] = 9239;
    RevB_Gain[2] = -.3848826f;
    RevB_Max[0][2] = 13317;
    RevB_Max[1][2] = 14223;
    RevB_Gain[3] = .3194438f;
    RevB_Max[0][3] = 17367;
    RevB_Max[1][3] = 18007;
    RevB_Gain[4] = .1176973f;
    RevB_Max[0][4] = 22903;
    RevB_Max[1][4] = 22174;
    RevB_Gain[5] = -.5027322f;
    RevB_Max[0][5] = 26266;
    RevB_Max[1][5] = 26931;
    RevB_Gain[6] = .7059703f;
    RevB_Max[0][6] = 32144;
    RevB_Max[1][6] = 30791;
    RevB_Gain[7] = -.7168727f;
    RevB_Max[0][7] = 35775;
    RevB_Max[1][7] = 36704;
    RevB_Gain[8] = .992442f;
    RevB_Max[0][8] = 39802;
    RevB_Max[1][8] = 39754;
    RevB_Gain[9] = -1.0f;
    RevB_Max[0][9] = 45444;
    RevB_Max[1][9] = 45392;
    RevB_Gain[10] = .6304718f;
    RevB_Max[0][10] = 49529;
    RevB_Max[1][10] = 49081;
    RevB_Gain[11] = -.2074285f;
    RevB_Max[0][11] = 53819;
    RevB_Max[1][11] = 54077;
    RevB_Gain[12] = -4.904115E-02f;
    RevB_Max[0][12] = 58918;
    RevB_Max[1][12] = 58958;
    RevB_Gain[13] = .3219758f;
    RevB_Max[0][13] = 63431;
    RevB_Max[1][13] = 62385;
    RevB_Gain[14] = -.5606492f;
    RevB_Max[0][14] = 66935;
    RevB_Max[1][14] = 66956;
    RevB_Gain[15] = .6529667f;
    RevB_Max[0][15] = 72664;
    RevB_Max[1][15] = 71883;

}

//R4.00 MEDIUM TILE
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode13()
{
    RevB_Gain[0] = -.3509227f;
    RevB_Max[0][0] = 5117;
    RevB_Max[1][0] = 4444;
    RevB_Gain[1] = -.1050734f;
    RevB_Max[0][1] = 8476;
    RevB_Max[1][1] = 8995;
    RevB_Gain[2] = 1.0f;
    RevB_Max[0][2] = 14120;
    RevB_Max[1][2] = 13104;
    RevB_Gain[3] = -.6315676f;
    RevB_Max[0][3] = 18359;
    RevB_Max[1][3] = 17634;
    RevB_Gain[4] = -2.099007E-02f;
    RevB_Max[0][4] = 22219;
    RevB_Max[1][4] = 22141;
    RevB_Gain[5] = .2094507f;
    RevB_Max[0][5] = 26623;
    RevB_Max[1][5] = 26586;
    RevB_Gain[6] = -.1916206f;
    RevB_Max[0][6] = 30998;
    RevB_Max[1][6] = 31768;
    RevB_Gain[7] = .3985071f;
    RevB_Max[0][7] = 35725;
    RevB_Max[1][7] = 35703;
    RevB_Gain[8] = -.4198231f;
    RevB_Max[0][8] = 40251;
    RevB_Max[1][8] = 40072;
    RevB_Gain[9] = 9.180727E-02f;
    RevB_Max[0][9] = 45498;
    RevB_Max[1][9] = 45205;
    RevB_Gain[10] = .0670765f;
    RevB_Max[0][10] = 50160;
    RevB_Max[1][10] = 49975;
    RevB_Gain[11] = -3.344628E-02f;
    RevB_Max[0][11] = 53268;
    RevB_Max[1][11] = 53831;
    RevB_Gain[12] = -4.036823E-02f;
    RevB_Max[0][12] = 57851;
    RevB_Max[1][12] = 58572;
    RevB_Gain[13] = -6.195487E-02f;
    RevB_Max[0][13] = 63347;
    RevB_Max[1][13] = 63363;
    RevB_Gain[14] = .1139222f;
    RevB_Max[0][14] = 67821;
    RevB_Max[1][14] = 67838;
    RevB_Gain[15] = -.08f;
    RevB_Max[0][15] = 71401;
    RevB_Max[1][15] = 71525;
}

//R4.00 Dinner Plate
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode14()
{
    RevB_Gain[0] = .882653f;
    RevB_Max[0][0] = 2797;
    RevB_Max[1][0] = 8253;
    RevB_Gain[1] = 1.000000f;
    RevB_Max[0][1] = 4495;
    RevB_Max[1][1] = 19103;
    RevB_Gain[2] = .834467f;
    RevB_Max[0][2] = 9303;
    RevB_Max[1][2] = 24031;
    RevB_Gain[3] = -.827415f;
    RevB_Max[0][3] = 13646;
    RevB_Max[1][3] = 32061;
    RevB_Gain[4] = .657762f;
    RevB_Max[0][4] = 17070;
    RevB_Max[1][4] = 42189;
    RevB_Gain[5] = .668796f;
    RevB_Max[0][5] = 21673;
    RevB_Max[1][5] = 47350;
    RevB_Gain[6] = .502950f;
    RevB_Max[0][6] = 23964;
    RevB_Max[1][6] = 51095;
    RevB_Gain[7] = .478121f;
    RevB_Max[0][7] = 26564;
    RevB_Max[1][7] = 56727;
    RevB_Gain[8] = -.904287f; //3
    RevB_Max[0][8] = 29061;
    RevB_Max[1][8] = 60993;
    RevB_Gain[9] = .236036f;
    RevB_Max[0][9] = 33681;
    RevB_Max[1][9] = 64820;
    RevB_Gain[10] = -.182936f;
    RevB_Max[0][10] = 36324;
    RevB_Max[1][10] = 69460;
    RevB_Gain[11] = .090437f;
    RevB_Max[0][11] = 43384;
    RevB_Max[1][11] = 70272;
    RevB_Gain[12] = -.059889f;
    RevB_Max[0][12] = 47660;
    RevB_Max[1][12] = 75748;
    RevB_Gain[13] = .030914f;
    RevB_Max[0][13] = 59515;
    RevB_Max[1][13] = 62274;
    RevB_Gain[14] = .016609f;
    RevB_Max[0][14] = 69846;
    RevB_Max[1][14] = 66988;
    RevB_Gain[15] = -.020000f;
    RevB_Max[0][15] = 72771;
    RevB_Max[1][15] = 72454;
}

//R4.00 Garage 2
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode15()
{
    RevB_Gain[0] = 1.000000f;
    RevB_Max[0][0] = 4582;
    RevB_Max[1][0] = 4125;
    RevB_Gain[1] = -.789672f;
    RevB_Max[0][1] = 9198;
    RevB_Max[1][1] = 9032;
    RevB_Gain[2] = -.257851f;
    RevB_Max[0][2] = 13401;
    RevB_Max[1][2] = 14091;
    RevB_Gain[3] = .237319f;
    RevB_Max[0][3] = 17413;
    RevB_Max[1][3] = 17424;
    RevB_Gain[4] = -.310135f;
    RevB_Max[0][4] = 22990;
    RevB_Max[1][4] = 22406;
    RevB_Gain[5] = .129198f;
    RevB_Max[0][5] = 27092;
    RevB_Max[1][5] = 27383;
    RevB_Gain[6] = .164248f;
    RevB_Max[0][6] = 30997;
    RevB_Max[1][6] = 32097;
    RevB_Gain[7] = -.072691f;
    RevB_Max[0][7] = 35253;
    RevB_Max[1][7] = 35574;
    RevB_Gain[8] = .021599f;
    RevB_Max[0][8] = 40780;
    RevB_Max[1][8] = 41063;
    RevB_Gain[9] = .125907f;
    RevB_Max[0][9] = 45292;
    RevB_Max[1][9] = 45028;
    RevB_Gain[10] = -.083202f;
    RevB_Max[0][10] = 50082;
    RevB_Max[1][10] = 49038;
    RevB_Gain[11] = -.005068f;
    RevB_Max[0][11] = 53597;
    RevB_Max[1][11] = 54298;
    RevB_Gain[12] = .014442f;
    RevB_Max[0][12] = 58091;
    RevB_Max[1][12] = 58928;
    RevB_Gain[13] = -.023028f;
    RevB_Max[0][13] = 63543;
    RevB_Max[1][13] = 63478;
    RevB_Gain[14] = .013807f;
    RevB_Max[0][14] = 66868;
    RevB_Max[1][14] = 68024;
    RevB_Gain[15] = .003245f;
    RevB_Max[0][15] = 71359;
    RevB_Max[1][15] = 71604;
}

//R4.00 INVERTED
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode16()
{
    RevB_Gain[0] = -.002118f;
    RevB_Max[0][0] = 4076;
    RevB_Max[1][0] = 3934;
    RevB_Gain[1] = -.059591f;
    RevB_Max[0][1] = 8904;
    RevB_Max[1][1] = 9517;
    RevB_Gain[2] = .100794f;
    RevB_Max[0][2] = 13141;
    RevB_Max[1][2] = 12783;
    RevB_Gain[3] = .008219f;
    RevB_Max[0][3] = 18593;
    RevB_Max[1][3] = 17609;
    RevB_Gain[4] = .122832f;
    RevB_Max[0][4] = 21753;
    RevB_Max[1][4] = 22156;
    RevB_Gain[5] = -.049918f;
    RevB_Max[0][5] = 27725;
    RevB_Max[1][5] = 27334;
    RevB_Gain[6] = -.237285f;
    RevB_Max[0][6] = 31590;
    RevB_Max[1][6] = 31984;
    RevB_Gain[7] = .035933f;
    RevB_Max[0][7] = 36600;
    RevB_Max[1][7] = 36011;
    RevB_Gain[8] = -.184627f;
    RevB_Max[0][8] = 41039;
    RevB_Max[1][8] = 40074;
    RevB_Gain[9] = .062678f;
    RevB_Max[0][9] = 44392;
    RevB_Max[1][9] = 44328;
    RevB_Gain[10] = .420404f;
    RevB_Max[0][10] = 48878;
    RevB_Max[1][10] = 49065;
    RevB_Gain[11] = 1.000000f;
    RevB_Max[0][11] = 53774;
    RevB_Max[1][11] = 54494;
    RevB_Gain[12] = -.245439f;
    RevB_Max[0][12] = 58324;
    RevB_Max[1][12] = 58770;
    RevB_Gain[13] = -.010151f;
    RevB_Max[0][13] = 62400;
    RevB_Max[1][13] = 62759;
    RevB_Gain[14] = -.453049f;
    RevB_Max[0][14] = 67969;
    RevB_Max[1][14] = 67886;
    RevB_Gain[15] = -.241916f;
    RevB_Max[0][15] = 71280;
    RevB_Max[1][15] = 71816;
}

//R2.14 HANGAR
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode17()
{
    RevB_Gain[0] = .747714f;
    RevB_Max[0][0] = 4820;
    RevB_Max[1][0] = 4701;
    RevB_Gain[1] = -1.000000f;
    RevB_Max[0][1] = 9601;
    RevB_Max[1][1] = 8925;
    RevB_Gain[2] = .509121f;
    RevB_Max[0][2] = 13416;
    RevB_Max[1][2] = 13457;
    RevB_Gain[3] = -.597189f;
    RevB_Max[0][3] = 18072;
    RevB_Max[1][3] = 17674;
    RevB_Gain[4] = .511270f;
    RevB_Max[0][4] = 23059;
    RevB_Max[1][4] = 22736;
    RevB_Gain[5] = -.238252f;
    RevB_Max[0][5] = 27485;
    RevB_Max[1][5] = 26555;
    RevB_Gain[6] = .680602f; //3
    RevB_Max[0][6] = 30927;
    RevB_Max[1][6] = 30971;
    RevB_Gain[7] = -.813804f; //3
    RevB_Max[0][7] = 36641;
    RevB_Max[1][7] = 35888;
    RevB_Gain[8] = .321968f;
    RevB_Max[0][8] = 39908;
    RevB_Max[1][8] = 40466;
    RevB_Gain[9] = -.304256f;
    RevB_Max[0][9] = 44715;
    RevB_Max[1][9] = 44861;
    RevB_Gain[10] = -.236970f;
    RevB_Max[0][10] = 48778;
    RevB_Max[1][10] = 49363;
    RevB_Gain[11] = .197365f;
    RevB_Max[0][11] = 54377;
    RevB_Max[1][11] = 54183;
    RevB_Gain[12] = .165404f;
    RevB_Max[0][12] = 57755;
    RevB_Max[1][12] = 58975;
    RevB_Gain[13] = -.174817f;
    RevB_Max[0][13] = 63285;
    RevB_Max[1][13] = 63105;
    RevB_Gain[14] = -.144482f;
    RevB_Max[0][14] = 66932;
    RevB_Max[1][14] = 67997;
    RevB_Gain[15] = .102314f;
    RevB_Max[0][15] = 72446;
    RevB_Max[1][15] = 71318;
}

//R4.00 INVERTED 2
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode18()
{
    RevB_Gain[0] = .102314f;
    RevB_Max[0][0] = 3969;
    RevB_Max[1][0] = 4816;
    RevB_Gain[1] = -.144482f;
    RevB_Max[0][1] = 9071;
    RevB_Max[1][1] = 9577;
    RevB_Gain[2] = -.174817f;
    RevB_Max[0][2] = 12774;
    RevB_Max[1][2] = 12947;
    RevB_Gain[3] = .165404f;
    RevB_Max[0][3] = 17914;
    RevB_Max[1][3] = 18709;
    RevB_Gain[4] = .197365f;
    RevB_Max[0][4] = 22765;
    RevB_Max[1][4] = 22680;
    RevB_Gain[5] = -.236970f;
    RevB_Max[0][5] = 27465;
    RevB_Max[1][5] = 27177;
    RevB_Gain[6] = -.304256f;
    RevB_Max[0][6] = 31873;
    RevB_Max[1][6] = 31697;
    RevB_Gain[7] = .321968f;
    RevB_Max[0][7] = 35774;
    RevB_Max[1][7] = 36050;
    RevB_Gain[8] = .313804f;
    RevB_Max[0][8] = 40734;
    RevB_Max[1][8] = 40053;
    RevB_Gain[9] = .380602f;
    RevB_Max[0][9] = 44267;
    RevB_Max[1][9] = 45266;
    RevB_Gain[10] = -.238252f;
    RevB_Max[0][10] = 48874;
    RevB_Max[1][10] = 49639;
    RevB_Gain[11] = .511270f;
    RevB_Max[0][11] = 53364;
    RevB_Max[1][11] = 53285;
    RevB_Gain[12] = -.597189f;
    RevB_Max[0][12] = 58762;
    RevB_Max[1][12] = 58017;
    RevB_Gain[13] = .509121f;
    RevB_Max[0][13] = 62972;
    RevB_Max[1][13] = 63106;
    RevB_Gain[14] = -1.000000f;
    RevB_Max[0][14] = 68240;
    RevB_Max[1][14] = 67634;
    RevB_Gain[15] = .747714f;
    RevB_Max[0][15] = 71849;
    RevB_Max[1][15] = 72172;
}

//R4.00 REGENT
void MakoDist01AudioProcessor::Mako_FX_Reverb_SetMode19()
{

    RevB_Gain[0] = 0.5f;
    RevB_Max[0][0] = 1210;
    RevB_Max[1][0] = 2210;
    RevB_Gain[1] = 6.0f;
    RevB_Max[0][1] = 210;
    RevB_Max[1][1] = 410;
    RevB_Gain[2] = .75f;
    RevB_Max[0][2] = 158;
    RevB_Max[1][2] = 358;
    RevB_Gain[3] = .625f;
    RevB_Max[0][3] = 561;
    RevB_Max[1][3] = 761;
    RevB_Gain[4] = .625f;
    RevB_Max[0][4] = 410;
    RevB_Max[1][4] = 610;
    RevB_Gain[5] = .7f;
    RevB_Max[0][5] = 908;
    RevB_Max[1][5] = 1108;
    RevB_Gain[6] = .7f;
    RevB_Max[0][6] = 1343;
    RevB_Max[1][6] = 1543;
    RevB_Gain[7] = .3f;
    RevB_Max[0][7] = 995;
    RevB_Max[1][7] = 1195;
    RevB_Gain[8] = .3f;
    RevB_Max[0][8] = 6590;
    RevB_Max[1][8] = 6790;
    RevB_Gain[9] = .5f;
    RevB_Max[0][9] = 3931;
    RevB_Max[1][9] = 4131;
    RevB_Gain[10] = .5f;
    RevB_Max[0][10] = 2664;
    RevB_Max[1][10] = 2864;
    RevB_Gain[11] = .3f;
    RevB_Max[0][11] = 4641;
    RevB_Max[1][11] = 4841;
    RevB_Gain[12] = .3f;
    RevB_Max[0][12] = 5505;
    RevB_Max[1][12] = 5705;
    RevB_Gain[13] = .25f;
    RevB_Max[0][13] = 9300;
    RevB_Max[1][13] = 9500;
    RevB_Gain[14] = .25f;
    RevB_Max[0][14] = 12300;
    RevB_Max[1][14] = 12500;
    RevB_Gain[15] = .2f;
    RevB_Max[0][15] = 14500;
    RevB_Max[1][15] = 14700;

    for (int t = 0; t < 16; t++)
    {
        RevB_Max[0][t] *= 5;
        RevB_Max[1][t] *= 5;
    }

}


