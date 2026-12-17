/*
  ==============================================================================

    This file contains the basic framework code for a JUCE plugin processor.

  ==============================================================================
*/

#pragma once

#include <JuceHeader.h>


//R1.00 Structure to hold our FILTER CALC VARS.

struct tp_coeffs {
    float a0 = 0.0f;
    float a1 = 0.0f;
    float a2 = 0.0f;
    float b1 = 0.0f;
    float b2 = 0.0f;
    float c0 = 0.0f;
    float d0 = 0.0f;
};

struct tp_filter {
    float a0 = 0.0f;
    float a1 = 0.0f;
    float a2 = 0.0f;
    float b1 = 0.0f;
    float b2 = 0.0f;
    float c0 = 0.0f;
    float d0 = 0.0f;
    float xn0[2] = {};
    float xn1[2] = {};
    float xn2[2] = {};
    float yn1[2] = {};
    float yn2[2] = {};
    float offset[2] = {}; 
    float K = 0.0f;    
};

struct tp_PedalFilter
{
    float Gain = 0.0f;
    float Freq = 0.0f;
    float FreqNorm = 0.0f;   //R2.00 Normalized setting 0-1.
    float Q = 0.0f;
    int FMin = 0;
    int FRange = 0;
    bool Enabled = false;
};

struct tp_AmpEQ
{
    bool Enabled = false;
    //bool Changed;    //R2.00 Flag our values have changed. 
    float Gain = 0.0f;
    float GainLast = 0.0f;
    float RangedB = 0.0f;   //R2.00 - and + range (2x range). +/-12dB = 24.0 range.
    float Freq = 0.0f;
    float Q = 0.0f;
};


struct tp_Pedal
{
    int Mode = 0;                //R2.00 Pedal in use.
    int Mode_Last = 0;
    int Style = 0;               //R2.00 0-Dist, 1-OD, 2-Comp
    bool SettingsChanged = false;
    bool Enabled = false;    
    float Mix = 0.0f;
    float Gain = 0.0f;
    float Drive1 = 0.0f;
    float Drive2 = 0.0f;
    float Drive3 = 0.0f;
    float Drive4 = 0.0f;
    tp_PedalFilter F1_Def = {};
    tp_PedalFilter F2_Def = {};
    tp_PedalFilter F3_Def = {};
    tp_PedalFilter F4_Def = {};
    tp_filter Filter1 = {};
    tp_filter Filter2 = {};
    tp_filter Filter3 = {};
    tp_filter Filter4 = {};
    tp_filter Filter5 = {};
    tp_filter Filter6 = {};
    tp_filter Filter7 = {};
    tp_filter Filter8 = {};
    float Var1[2] = {};            //R2.00 Variables used to do internal calcs on audio streams.
    float Var2[2] = {};
    float Var3[2] = {};
    float Var4[2] = {};
    float Var5[2] = {};
};

//==============================================================================
/**
*/
class MakoDist01AudioProcessor : public juce::AudioProcessor
#if JucePlugin_Enable_ARA
    , public juce::AudioProcessorARAExtension
#endif
{

public:
    //==============================================================================
    MakoDist01AudioProcessor();
    ~MakoDist01AudioProcessor() override;

    //==============================================================================
    void prepareToPlay(double sampleRate, int samplesPerBlock) override;
    void releaseResources() override;

#ifndef JucePlugin_PreferredChannelConfigurations
    bool isBusesLayoutSupported(const BusesLayout& layouts) const override;
#endif

    void EQ_Set_0();
    void EQ_Set_1();
    void EQ_Set_2();
    void EQ_Set_3();
    void EQ_Set_4();
    void EQ_Set_5();
    void EQ_Set_6();
    void EQ_Set_7();
    void EQ_Set_8();
    void EQ_Set_9();
    void EQ_Set_10();
    void EQ_Set_11();
    void EQ_Set_12();
    void EQ_Set_13();
    void EQ_Set_14();
    void EQ_Set_15();
    void EQ_Set_16();
    void EQ_Set_17();
    void EQ_Set_18();
    void EQ_Set_19();
    void EQ_Set_Filters();
    void EQ_Set_Values();

    void Mako_SettingsUpdate(bool UpdateParms);
    void Mako_UpdateLastVar(int idx);

    void processBlock(juce::AudioBuffer<float>&, juce::MidiBuffer&) override;


    //==============================================================================
    juce::AudioProcessorEditor* createEditor() override;
    bool hasEditor() const override;

    //==============================================================================
    const juce::String getName() const override;

    bool acceptsMidi() const override;
    bool producesMidi() const override;
    bool isMidiEffect() const override;
    double getTailLengthSeconds() const override;

    //==============================================================================
    int getNumPrograms() override;
    int getCurrentProgram() override;
    void setCurrentProgram(int index) override;
    const juce::String getProgramName(int index) override;
    void changeProgramName(int index, const juce::String& newName) override;

    //==============================================================================

    //R1.00 DAW SAVE/LOAD PARAMETERS
    void getStateInformation(juce::MemoryBlock& destData) override;
    void setStateInformation(const void* data, int sizeInBytes) override;
    juce::AudioProcessorValueTreeState parameters;
    
    //R5.00 A discombobulated mess of initialization.
    void Mako_Program_Init();
    void Mako_Program_Construct();
    void Mako_Program_Update(bool ForceUpdate);
    bool PrePlay = false;
    bool MakoExternalData_Loaded = false;
    void Mako_ExternalData_Load(bool ForceUpdate);
    void Mako_ExternalData_Save();
    float FILE_ClipFloat(float val, float min, float max);
    int FILE_ClipInt(int val, int min, int max);

    //R3.00 Amplifier Database.
    int DefAmp_Current = 0;
    juce::String DefAmp_File[200] = {};
    juce::String DefAmp_Path[200] = {};
    float DefAmp_GainSetting[200] = {};
    bool DefAmp_PreGain[200] = {};    
    int DefAmp_Reload = 0;               //R3.00 0-Nothing, 1-Reload req, 2-Reload Complete.
    bool DefAmp_Save = false;            //R3.00 Tell Proc to save our latest database edits.

    //R3.00 IR Database.
    int DefIR_Current = 0;
    juce::String DefIR_File[200] = {};
    juce::String DefIR_Path[200] = {};

    const float PI2 = 6.2831853f;
    const float PI2inv = 1.0f / 6.2831853f;
    const float PI4 = 12.566371f;

    //****************************************************************************************************************
    //R1.00 MAKO vars.
    //****************************************************************************************************************
    float makoSampleRate = 48000.0f;   //R2.00 Pick a default rate. Gets updated in processor. 
    float makoSampleRateInv = 1.0f / 48000.0f;
    int makoEditMode = 0;              //R5.00 Track editor mode for DAW reset.
    int makoSettingsChanged = 0;       //R1.00 FLAG that editor has changed vars that need updated in processor.
    int makoSettingsClearbuffers = 0;  //R1.00 FLAG that editor has changed vars that need updated in processor.
    int makoEditorNeedsUpdated = 0;    //R2.00 Tell EDITOR our vars have changed and GUI needs updated.


    //R1.00 VU meter and debugging vars.
    int makoUIStyle = 0;
    int makoVUHide = 0;
    int makoClipStage = 0;
    int makoClip_Display = 0;
    int makoClip_Display_Last = 0;
    int makoClip_Display2 = 0;
    float makoClip_Display3 = 0;
    float makoClip_Peak = {};
    float makoClip_Peak2 = 0.0f;
    float makoClip_Output[2] = {};      //R5.00 Added.
    float makoClip_Input[2] = {};
    bool makoClip_InputGate[2] = {};
    int mako_Error_Level = 0;
    juce::String mako_Error_String = "";

    long long Process_Block_Timer;

    //R5.00 Used to display triggers etc.
    int Indicator[10] = {};       
    int IndicatorLast[10] = {};
    int Indicator_Mod[3] = {};
    int IndicatorLast_Mod[3] = {};

    //R1.00 Vars used to display Debug info in Editor.
    int makoDBG_Int = 0;
    float makoDBG_Float = 0;
   
    float Amp_Chan = 0;        //R2.00 Amp Channel - 0-Clean,1-Edge,2-Rock,3-Metal
    float Amp_Chan_Last = 0;
    float Amp_EQ_Mode = 0;     //R2.00 0-Five Band EQ.
    float Amp_Pre_Gain = 1.0f; //R5.00 PreCalc gain for speed optimization.
    float Amp_Pre_Clean = 0.0f;

    int Mod1_Type = 1;
    int Mod1_Type_Last = 1;

    int Mod2_Type = 1;
    int Mod2_Type_Last = 1;

    float Delay_Mix = .0f;
    float Delay_Mix_Last = .0f;
    float Delay_Dry = 1.0f;
    float Delay_Wet = .0f;
    float Delay_Bal = .5f;
    float Delay_BalLR[2] = { 1.0f, 1.0f };
    float Delay_LastSample[2] = {};          //R5.00 Added for Tone.

    float Reverb_Mix = .0f;
    float Reverb_Dry = 1.0f;
    float Reverb_Wet = .6f;
    float Reverb_Bal = .5f;
    float Reverb_BalLR[2] = { 1.0f, 1.0f };


    float SYN_MoMo1[5000] = {};                          //R2.17 Sample for MoMo Synth.
    int SYN_MoMo1_Len = 4800;
    juce::String Syn_MoMo1_File = "";
    juce::String Syn_MoMo1_Path = "";
    float SYN_MoMo2[5000] = {};                          //R2.17 Sample for MoMo Synth.
    int SYN_MoMo2_Len = 4800;
    juce::String Syn_MoMo2_File = "";
    juce::String Syn_MoMo2_Path = "";

    float SYN_Sammy1[1000000] = {};                       //R2.17 Sample for Sammy Synth.
    int SYN_Sammy1_Len = 4800;
    juce::String Syn_Sammy1_File = "";
    juce::String Syn_Sammy1_Path = "";
    float SYN_Sammy2[1000000] = {};                       //R2.17 Sample for Sammy Synth.
    int SYN_Sammy2_Len = 4800;
    juce::String Syn_Sammy2_File = "";
    juce::String Syn_Sammy2_Path = "";

    float SYN_Harpy1[1000000] = {};                       //R2.17 Sample for Sammy Synth.
    int SYN_Harpy1_Len = 4800;
    juce::String Syn_Harpy1_File = "";
    juce::String Syn_Harpy1_Path = "";
    float SYN_Harpy2[1000000] = {};                       //R2.17 Sample for Sammy Synth.
    int SYN_Harpy2_Len = 4800;
    juce::String Syn_Harpy2_File = "";
    juce::String Syn_Harpy2_Path = "";

    float Out_Bal_Val = .5f;              //R2.00 Added.   
    float Out_Bal[2] = { 1.0f, 1.0f };

    //R1.00 Frequency Test
    int   makoFreqTest = 0;
    int   makoFreqTestStart = 0;
    int   makoFreqTest_F[2] = { };
    float makoFreqTest_A[2] = { };
    float makoFreqTest_Stp[2] = { };
    float makoFreqTestMax = 0.0f;
    int   makoFreqGfxStart = 0;
    int   makoFreqGfxStop = 0;
    float makoFreqGfxAmpl[20002] = { };

    //R2.11 IR Pulse option.
    bool makoTriggerIR[2] = { false, false };
    int makoIRPulse = 0;          //R5.00 State of the IR Pulse.
    int makoIRPulse_Count = 0;    //R5.00 How many samples have been processed.
    
    //R1.00 Tuner A
    bool  makoTune = false;
    int   makoTuneNote = 1; //R1.00       E,      A,        D,       G,        B,         E,        C,       Eb,       Db,        B,       EB,     AE,       DA,
    //float makoTuneF1[20] = { 0.0f, 164.814f, 220.0f, 293.664f, 195.998f, 246.942f, 329.628f, 261.626f, 155.563f, 138.591f, 123.471f,  82.407f, 110.0f,  73.416f, };
    float makoTuneF1[20] = { 0.0f, 82.407f, 110.0f, 146.832, 195.998f, 123.471f, 164.814f, 130.813f, 155.563f, 138.591f, 123.471f,  82.407f, 110.0f,  73.416f, };
    float makoTuneH1[20] = { 0.0f,     0.0f,    .0f,     0.0f,     0.0f,     0.0f,     0.0f,     0.0f,     0.0f,     0.0f,     0.0f,     3.0f,   3.0f,     3.0f, };
    bool  makoTuneTestStart = 0;
    float makoTuneA1[2] = { };
    float makoTuneStp1[2] = { };
    char Tune_Disp1[40] = "";

    int makoTempIRPeakL = 0;
    bool makoTempIRPeakLneg = false;
    int makoTempIRPeakR = 0;
    bool makoTempIRPeakRneg = false;

    //R2.23 Added Amp loading.
    juce::String Amp_File = "";
    juce::String Amp_Path = "";
    juce::String IR_File = "";
    juce::String IR_Path = "";

    //R1.00 Impulse Response Variables.
    float makoIRL = 2.0f;               //R1.00 IR Cabinet selector.
    float makoIRL_Last = 2.0f;
    float makoIRR = 3.0f;
    float makoIRR_Last = 3.0f;
    float makoIRLMix = .5f;            //R2.21 Changed IR Voice adjustment.
    float makoIRLMix_Last = .5f;
    float makoIRRMix = .5f;
    float makoIRRMix_Last = .5f;
    float makoIRLSize = .5f;           //R1.00 IR Speaker Size.
    float makoIRLSize_Last = .5f;
    float makoIRRSize = .5f;
    float makoIRRSize_Last = .5f;
    int makoIRL_Len = 1024;
    int makoIRR_Len = 1024;
    //float makoIRLVol = 1.0f;           //R1.00 IR Volume.
    //float makoIRLVol_Last = 1.0f;
    //float makoIRRVol = 1.0f;
    //float makoIRRVol_Last = 1.0f;
    //int makoIR_DoingMax = 0;

    juce::String makoIRL_Name = "";
    juce::String makoIRR_Name = "";
    juce::String makoIRL_Path = "";
    juce::String makoIRR_Path = "";


    //R3.10 Our public variables.
    int SettingsChanged = 0;
    int SettingsType = 0;

    //R5.00 Changed to pointer method. float Setting[210] = {};
    std::atomic<float>* Setting[260] = { nullptr }; //R5.00 Never adjust these vals. Read Only!
    float Setting_Last[260] = {};
    bool SettingRqd[260] = {};
    bool SettingPed[9] = {};

    bool InputEQ_4xOS = false;
    bool EDITOR_Loaded = false;

    //****************************************************************************************************************
    // E N D   O F   P U B L I C
    //****************************************************************************************************************

private: 
    //==============================================================================
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(MakoDist01AudioProcessor)

        int makoGetParmValue_int(juce::String Pstring);
    float makoGetParmValue_float(juce::String Pstring);

    std::unique_ptr<juce::FileChooser> myChooser;

    //R5.00 Frequency Sweep test stages.
    enum enFreqTestStage { e_FToff, e_FTrunning, e_FTcomplete, e_FTdisplay };

    //R5.00 Funcs called at startup to get IRs loaded before the editor is loaded.    
    void Mako_Amp_Set();
    void FILE_Mako_Amp_Load_Wave(juce::String tFile);
    void Mako_IR_Set();
    void Mako_IR_Load_Left();
    void Mako_IR_Load_Right();
    void FILE_Mako_IR_Load_Wave(juce::String tFile, int index, int* IR_Len, float IR[2048]);
    

    //R5.00 Amp Quality and optimization vars.
    int   Amp_Qual_Max = 1024;       //IR IR render size.
    float Amp_Vol = .30f;            //R2.00 NEEDS TO BE FLOAT for gradual change to work!!!
    float Amp_Vol_Setting = .30f;    //R2.00 Used to gradually change volumes. 
    float Amp_Opt_Thump = 0.0f;      //R5.00 Optimized Thump calc.
    float Amp_Opt_Air = 0.0f;        //R5.00 Optimized Air calc.
    float Amp_Opt_Power = 0.0f;      //R5.00 Optimized Power calc.
    tp_filter fil_AmpThump = {};     //R5.00 Thump Filter.
    tp_filter fil_AmpAir = {};       //R5.00 Air Filter.
    
    float InputEQ_MaxGain_New = 0.0f;   //R5.00 Used in Sag.
    float InputEQ_MaxGain = 0.0f;
    float InputEQ_SagScaler = 1.0f;

    //R2.00 AMPLIFIER EQs    
    tp_AmpEQ Amp_EQ1 = {};
    tp_AmpEQ Amp_EQ2 = {};
    tp_AmpEQ Amp_EQ3 = {};
    tp_AmpEQ Amp_EQ4 = {};
    tp_AmpEQ Amp_EQ5 = {};
    tp_AmpEQ Amp_EQ6 = {};
    tp_AmpEQ Amp_EQ7 = {};
    tp_AmpEQ Amp_EQ8 = {};
 
    //R5.00 MIX 2 VARIABLES
    float Mix2_P1Vol[2] = { 1.0f, 1.0f };
    float Mix2_P2Vol[2] = { 0.0f, 0.0f };
    
    //R5.00 Noise gate operational variables.. 
    float In_NGateLim = 0;
    float In_NGateAvg[3] = {};    
    float In_FGateLim = 0;
    float In_FGateAvg[3] = {};
    float In_FGateLast[3] = {};
    float In_NGate_Fac[2] = { 0.0f };
      
    //R5.00 Modulation Effect #1 Settings.
    int   Mod1_LPI = 0;                      //R2.17 Int version of LP. MoPho Synth voice.
    float Mod1_Bal_Val = .5f;  
    float Mod1_BalLR[2] = { 1.0f, 1.0f };
    float Mod1_Vol = 0.5f;

    //R4.00 Modulation Filters.
    tp_filter filMod1[5] = {};
    tp_filter filMod1B[5] = {};
    tp_filter filMod2[5] = {};
    tp_filter filMod2B[5] = {};

    //R5.00 Modulation Effect #2 Settings.    
    int   Mod2_LPI = 0;                     //R2.17 Int version of LP. MoPho Synth voice.
    float Mod2_Bal_Val = .5f;
    float Mod2_BalLR[2] = { 1.0f, 1.0f };
    float Mod2_Vol = 0.5f;

    //R5.00 Delay Settings.
    float Delay_Duck_Fac[2] = {};
    float Delay_Duck_Peak[2] = {};

    //R5.00 Reverb Settings.
    tp_filter fil_Rev_LP = { };
    tp_filter fil_Rev_HP = { };
          
    //R5.00 Optimization flags that are precalculated.
    bool DoInEffects = false;
    bool DoInAttack = false;
    bool DoMix1 = false;
    bool DoMix2 = false;
    int DoMod1Loc = 1;
    int DoMod2Loc = 2;
    bool DoMod1 = false;
    bool DoMod1Delay = false;
    bool DoMod2 = false;
    bool DoMod2Reverb = false;
    bool DoPed1Enabled = false;
    bool DoPed2Enabled = false;
    bool DoPed3Enabled = false;
    bool DoPed4Enabled = false;
    bool DoPed5Enabled = false;
    bool DoPed6Enabled = false;
    bool DoPed7Enabled = false;
    bool DoPed8Enabled = false;
    bool DoAmp = false;
    bool DoAmpSlope = true;
    bool DoAmpSag = false;
    bool DoAmpBoom = false;
    bool DoAmpCrisp = false;
    bool DoAmpThump = false;
    bool DoAmpAir = false;
    bool DoAmpPower = false;    
    bool DoAmpLP = false;
    bool DoAmpComp = false;
    bool DoAmpEQ1 = false;
    bool DoAmpEQ2 = false;
    bool DoAmpEQ3 = false;
    bool DoAmpEQ4 = false;
    bool DoAmpEQ5 = false;
    bool DoAmpEQ6 = false;
    bool DoIR = false;
    bool DoIRLR[2] = { false, false };    
    bool DoDelDuck = false;
    bool DoDelMix = false;
    bool DoRevDuck = false;
    bool DoRevMix = false;
    bool DoOutLP = false;

    //R5.00 Sample Rate based calcs for various time functions.
    float RAT2ms;
    float RATI2ms;
    float RAT5ms;
    float RATI5ms;
    float RAT20ms;
    float RATI20ms;
    float RAT50ms;
    float RATI50ms;
    float RAT100ms;
    float RATI100ms;
    float RAT1000ms;
    float RATI1000ms;


    //R2.10 TUNER VARS
    void Mako_Tuner(float tSample);
    tp_filter tp_Tune[10] = {};
    float Tune_Last[10] = {};
    float Tune_Avg[10] = {};
    float Tune_Max[10] = {};
    long Tune_Cross[10] = {};
    long Tune_Count[10] = {};
    char Tune_Note[10] = { 'E','A','D','G','B','E',' ',' ',' ' ,' ' };
    float Tune_Freq[10] = { 82.407f ,110.0f, 146.832f, 195.998f, 246.942f, 329.628f, 0.0f, 0.0f, 0.0f, 0.0f };

    //R5.00 MODULATION SETUP/INITIALIZATION FUNCTIONS.
    void Setup_Mod1(int Mode);
    void Setup_Mod2(int Mode);
    void Setup_Mod1_Chorus();
    void Setup_Mod2_Chorus();
    void Setup_Mod1_UniChorus();
    void Setup_Mod2_UniChorus();
    void Setup_Mod1_Flange();
    void Setup_Mod2_Flange();
    void Setup_Mod1_Tremolo();
    void Setup_Mod2_Tremolo();
    void Setup_Mod1_ModFilter();
    void Setup_Mod2_ModFilter();
    void Setup_Mod1_ModFilterB();
    void Setup_Mod2_ModFilterB();
    void Setup_Mod1_Pitch();
    void Setup_Mod2_Pitch();
    void Setup_Mod1_VideoGame();
    void Setup_Mod2_VideoGame();
    void Setup_Mod1_WideLoad();
    void Setup_Mod2_WideLoad();
    void Setup_Mod1_MiniVerb();
    void Setup_Mod2_MiniVerb();
    void Setup_Mod1_AmbienceA();
    void Setup_Mod2_AmbienceA();
    void Setup_Mod1_AmbienceB();
    void Setup_Mod2_AmbienceB();
    void Setup_Mod1_FunctionPointer(int Mode);
    void Setup_Mod2_FunctionPointer(int Mode);
    
    juce::String makoIRs[20] = { "None","Grandma","Train","Tweedle","Divine 13","DlxCl","Matches","Dr Zzzs","DumbO","AC30c",
                                 "SupaLead", "England Fire","JM War 10","BoGo Sheba","Orangutan","JoSox","Reverend Red","Crank It",
                                 "515 III","J8 223"
                               };
       
    //R5.00 KPS must match editor!!!    
    enum enKnobIndexes {
    e_InEnabled, e_InGate, e_InGateF, e_InGain,
    e_OutLP, e_OutHP,
    e_AmpMode, e_AmpEnabled, e_AmpQual, e_AmpGain, e_AmpChan, e_AmpLP, e_AmpSlope, e_AmpThump, e_AmpAir, e_AmpAirF, e_AmpBoom, e_AmpCrisp, e_AmpPower, e_AmpSag, e_AmpClean, e_AmpVol, e_AmpEQmode, e_AmpEQ1, e_AmpEQ2, e_AmpEQ3, e_AmpEQ4, e_AmpEQ5, e_AmpEQ6,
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
    e_Final,
    e_Syn_MoMo1_Path, e_Syn_MoMo2_Path, e_Syn_Sammy1_Path, e_Syn_Sammy2_Path, e_Syn_Harpy1_Path, e_Syn_Harpy2_Path,
    e_End
    };

    int PedalLUT[9] = { 0,e_P1Mode, e_P2Mode, e_P3Mode, e_P4Mode, e_P5Mode, e_P6Mode, e_P7Mode, e_P8Mode };

    
    //***************************************************************************************************
    //R1.00 DSP Filter calculations - Poorly hacked up by me. 
    //R1.00 Based on Will Pirkle book "Designing Audio Effect Plugins in C++" Chap 11.3 BiQuad Filters
    //R1.00 y(n) = a0*x(n) + a1*x(n-1) + a2*x(n-2) - b*y(n-1) + b2*y(n-2)
    //R1.00 https://en.wikipedia.org/wiki/Digital_biquad_filter
    //R1.00 Many types of filters can be made by calculating coefficients used in BiQuad. 
    //R1.00 Coeff routines calc the coeffs for each type of filter.  
    //R1.00 Based on https://github.com/dimtass/dsp-c-filters     
    //***************************************************************************************************
        
    //R1.00 Phaser All Pass Filters
    //R1.00 Pirkle design uses 6, we used 4.
    void F10_Phaser_Init();                                                                        
    void F10a_Phaser_coeffs(float fc);
    void F10b_Phaser_coeffs(float fc);
    void F10c_Phaser_coeffs(float fc);
    void F10d_Phaser_coeffs(float fc);
    void F10e_Phaser_coeffs(float fc);
    void F10f_Phaser_coeffs(float fc);

    //R1.00 Phaser 2 All Pass Filters
    void F10_Phaser2_Init();
    void F10a_Phaser2_coeffs(float fc);
    void F10b_Phaser2_coeffs(float fc);
    void F10c_Phaser2_coeffs(float fc);
    void F10d_Phaser2_coeffs(float fc);
    //void F10e_Phaser2_coeffs(float fc);
    //void F10f_Phaser2_coeffs(float fc);

    //R1.00 MOD FILTER WAH and AUTOWAH use the same variables. 
    //void F11_AutoWah_coeffs(float Q, float fc, int chan, tp_filter* fn);
    //void F11_AutoWah2_coeffs(float Q, float fc, int chan);
    
    //R2.00 FILTERS
    float Filter_Calc_BiQuad(float tSample, int channel, tp_filter* fn);
    float Filter_Calc_BiQuad_Bypass(bool DoCalcs, float tSample, int channel, tp_filter* fn);
    void Filter_BP_Coeffs(float Gain_dB, float Fc, float Q, tp_filter* fn);
    void Filter_BP_Coeffs_Fast(float Gain_Actual, float Fc, float Q, tp_filter* fn);
    void Filter_BP_Coeffs_GainOnly(float Gain_dB, float Fc, float Q, tp_filter* fn);
    void Filter_LP_Coeffs(float fc, tp_filter* fn);
    void Filter_LP_Coeffs_4xOS(float fc, tp_filter* fn);
    void Filter_HP_Coeffs(float fc, tp_filter* fn);
    void Filter_Shelf_HP_Coeffs(float Gain_dB, float Fc, float Slope, tp_filter* fn);
    void Filter_Shelf_LP_Coeffs(float Gain_dB, float Fc, float Slope, tp_filter* fn);
    void Filter_FO_HP_Coeffs(float fc, tp_filter* fn);
    void Filter_FO_LP_Coeffs(float fc, tp_filter* fn);

    //R5.00 Over Sampling filter.
    tp_filter fil_AmpOverSamp;

    //R2.00 PEDAL 1 Filters
    tp_Pedal makoPedal[9] = {};          //R2.00 1-8 locations
    enum enLookUp : int { opt0, opt1, opt2, opt3, opt4, opt5, opt6, opt7, opt8, opt9, opt10, opt11, opt12, opt13, opt14, opt15,
        opt16, opt17, opt18, opt19, opt20, opt21, opt22, opt23, opt24,
    };
    enum enLookUpMinus1 : int { LUM1_00, LUM1_0, LUM1_1, LUM1_2, LUM1_3, LUM1_4, LUM1_5, LUM1_6, LUM1_7, LUM1_8, LUM1_9, LUM1_10, LUM1_11, LUM1_12, LUM1_13, LUM1_14,
        LUM1_15, LUM1_16, LUM1_17, LUM1_18, LUM1_19, LUM1_20, LUM1_21, LUM1_22, LUM1_23, LUM1_24, LUM1_25, LUM1_26, LUM1_27, LUM1_28, LUM1_29, LUM1_30, LUM1_31, LUM1_32,
        LUM1_33, LUM1_34, LUM1_35, LUM1_36, 
    };
    void Mako_PEDAL_01_Coeffs(int idx, int id);  //R2.00 Mako OD
    void Mako_PEDAL_02_Coeffs(int idx, int id);  //R2.00 Distorty
    void Mako_PEDAL_03_Coeffs(int idx, int id);  //R2.00 Space Fuzz
    void Mako_PEDAL_04_Coeffs(int idx, int id);  //R2.00 Chimera
    void Mako_PEDAL_05_Coeffs(int idx, int id);  //R2.00 Comp
    void Mako_PEDAL_06_Coeffs(int idx, int id);  //R2.00 Bright Comp
    void Mako_PEDAL_07_Coeffs(int idx, int id);  //R2.00 Synth Drive
    void Mako_PEDAL_08_Coeffs(int idx, int id);  //R2.00 Super Fuzz
    void Mako_PEDAL_09_Coeffs(int idx, int id);  //R2.00 Dist EQ
    void Mako_PEDAL_10_Coeffs(int idx, int id);  //R2.00 Dist EQ 2
    void Mako_PEDAL_11_Coeffs(int idx, int id);  //R2.00 De-Esser
    void Mako_PEDAL_12_Coeffs(int idx, int id);  //R2.00 Dist+EnvFilter
    void Mako_PEDAL_13_Coeffs(int idx, int id);  //R2.00 Distorty2
    void Mako_PEDAL_14_Coeffs(int idx, int id);  //R2.00 Distorty3
    void Mako_PEDAL_15_Coeffs(int idx, int id);  //R2.00 Enhancer
    void Mako_PEDAL_16_Coeffs(int idx, int id);  //R2.10 Simple OD
    void Mako_PEDAL_17_Coeffs(int idx, int id);  //R2.16 70s Crunch
    void Mako_PEDAL_18_Coeffs(int idx, int id);  //R5.00 Bass Bronzer
    void Mako_PEDAL_19_Coeffs(int idx, int id);  //R2.16 90s Metal
    void Mako_PEDAL_20_Coeffs(int idx, int id);  //R2.21 Chimera 2
    void Mako_PEDAL_21_Coeffs(int idx, int id);  //R4.00 Fangorn
    void Mako_PEDAL_22_Coeffs(int idx, int id);  //R4.00 Speaker Sim
    void Mako_PEDAL_23_Coeffs(int idx, int id);  //R4.00 Amp Sim
    void Mako_PEDAL_24_Coeffs(int idx, int id);  //R4.00 6 Band EQ
    void Mako_PEDAL_25_Coeffs(int idx, int id);  //R4.00 5 Band EQ
    void Mako_PEDAL_26_Coeffs(int idx, int id);  //R4.00 Stereo EQ
    void Mako_PEDAL_27_Coeffs(int idx, int id);  //R4.00 Para EQ
    void Mako_PEDAL_28_Coeffs(int idx, int id);  //R4.00 Treble Boost
    void Mako_PEDAL_29_Coeffs(int idx, int id);  //R4.00 Noise gate
    void Mako_PEDAL_30_Coeffs(int idx, int id);  //R5.00 Bronzer
    void Mako_PEDAL_31_Coeffs(int idx, int id);  //R5.00 Swell Attack
    void Mako_PEDAL_32_Coeffs(int idx, int id);  //R5.00 Overdrive EQ 2
    void Mako_PEDAL_33_Coeffs(int idx, int id);  //R5.00 Poster Boy
    void Mako_PEDAL_34_Coeffs(int idx, int id);  //R5.00 Shelf EQ
    void Mako_PEDAL_35_Coeffs(int idx, int id);  //R5.00 Tilted Amp
    void Mako_PEDAL_36_Coeffs(int idx, int id);  //R5.00 Stereo Enhancer
    float Mako_PEDAL_Audio(float tSample, int channel, int idx);
    float Mako_PEDAL_Audio_00(float tSample, int channel, int idx, int id); //R5.00 Added.
    float Mako_PEDAL_Audio_01(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_02(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_03(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_04(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_05(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_06(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_07(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_08(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_09(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_10(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_11(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_12(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_13(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_14(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_15(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_16(float tSample, int channel, int idx, int id);
    float Mako_PEDAL_Audio_17(float tSample, int channel, int idx, int id); //R2.16 70s Crunch
    float Mako_PEDAL_Audio_18(float tSample, int channel, int idx, int id); //R5.00 Bass Bronzer
    float Mako_PEDAL_Audio_19(float tSample, int channel, int idx, int id); //R2.16 90s Metal
    float Mako_PEDAL_Audio_20(float tSample, int channel, int idx, int id); //R2.21 Chimera 2
    float Mako_PEDAL_Audio_21(float tSample, int channel, int idx, int id); //R4.00 Fangorn
    float Mako_PEDAL_Audio_22(float tSample, int channel, int idx, int id); //R4.00 Speaker Sim
    float Mako_PEDAL_Audio_23(float tSample, int channel, int idx, int id); //R4.00 Amp Sim
    float Mako_PEDAL_Audio_24(float tSample, int channel, int idx, int id); //R4.00 6 band EQ
    float Mako_PEDAL_Audio_25(float tSample, int channel, int idx, int id); //R4.00 5 band EQ
    float Mako_PEDAL_Audio_26(float tSample, int channel, int idx, int id); //R4.00 Stereo EQ
    float Mako_PEDAL_Audio_27(float tSample, int channel, int idx, int id); //R4.00 Para EQ
    float Mako_PEDAL_Audio_28(float tSample, int channel, int idx, int id); //R4.00 Treble Boost
    float Mako_PEDAL_Audio_29(float tSample, int channel, int idx, int id); //R4.00 Noise Gate
    float Mako_PEDAL_Audio_30(float tSample, int channel, int idx, int id); //R5.00 Bronzer
    float Mako_PEDAL_Audio_31(float tSample, int channel, int idx, int id); //R5.00 Swell Attack
    float Mako_PEDAL_Audio_32(float tSample, int channel, int idx, int id); //R5.00 Overdrive EQ 2
    float Mako_PEDAL_Audio_33(float tSample, int channel, int idx, int id); //R5.00 Poster Boy
    float Mako_PEDAL_Audio_34(float tSample, int channel, int idx, int id); //R5.00 Shelf EQ
    float Mako_PEDAL_Audio_35(float tSample, int channel, int idx, int id); //R5.00 Tilted Amp
    float Mako_PEDAL_Audio_36(float tSample, int channel, int idx, int id); //R5.00 Stereo Enhancer

    float (MakoDist01AudioProcessor::* fptr_Mako_Pedal_Audio[9])(float tSample, int channel, int idx, int id);
    float (MakoDist01AudioProcessor::* fptr_Mod1_Audio)(float tSample, int channel);
    float (MakoDist01AudioProcessor::* fptr_Mod2_Audio)(float tSample, int channel);
    float (MakoDist01AudioProcessor::* fptr_Amp_Audio)(float tSample, int channel);
    float (MakoDist01AudioProcessor::* fptr_Rev_FX)(float tSample, float tS, int channel);
   
    float Mako_EQ_Output_Filters(float tSample, int channel);
    
    float Mako_Clip(float tSample);
    float Mako_Clip_Mod(float tSample, int ModNum);
    float Mako_TanH(float tSample);

    float Mako_FX_InputEffects(float tSample, int channel);    
    float Mako_FX_Boom(float tSample, int channel);      //R2.23 Added.
    float Mako_FX_Crisp(float tSample, int channel);     //R2.23 Added.
    float Mako_FX_Thump(float tSample, int channel);     //R3.00 Added.
    float Mako_FX_Air(float tSample, int channel);       //R3.00 Added.
    
    float Mako_Amp_EQ(float tSample, int channel);
    float Mako_Amp_Sag(float tSample, int channel);

    float Mako_FX_Delay(float tSample, int channel);
    float Mako_FX_Delay_Ducking(float tSample, int channel); //R2.22 Added.

    float Mako_FX_Reverb(float tSample, int channel);

    float Mako_FX_Reverb_NoFX(float tSample, float tSVerb, int channel);
    float Mako_FX_Reverb_Chorus(float tSample, float tSVerb, int channel);
    float Mako_FX_Reverb_Flange(float tSample, float tSVerb, int channel);
    float Mako_FX_Reverb_Mod(float tSample, float tSVerb, int channel);

    float Mako_FX_ReverbChorus(float tSample, int channel);
    float Mako_FX_ReverbFlange(float tSample, int channel);
    
    void Mako_FX_Reverb_SetMode0();   //R5.00 Basic
    void Mako_FX_Reverb_SetMode1();   //R5.00 Slap Smear
    void Mako_FX_Reverb_SetMode2();   //R5.00 Haunted
    void Mako_FX_Reverb_SetMode3();   //R5.00 Stereo
    void Mako_FX_Reverb_SetMode4();   //R5.00 Springy
    void Mako_FX_Reverb_SetMode5();   //R5.00 Flangeverb
    void Mako_FX_Reverb_SetMode6();   //R5.00 Medium Room
    void Mako_FX_Reverb_SetMode7();   //R5.00 Small Room
    void Mako_FX_Reverb_SetMode8();   //R5.00 Box
    void Mako_FX_Reverb_SetMode9();   //R5.00 Nature
    void Mako_FX_Reverb_SetMode10();  //R5.00 Fields
    void Mako_FX_Reverb_SetMode11();  //R5.00 Garage
    void Mako_FX_Reverb_SetMode12();  //R5.00 TremVerb
    void Mako_FX_Reverb_SetMode13();  //R5.00 FlangeVerb 2
    void Mako_FX_Reverb_SetMode14();  //R5.00 Stereo 2
    void Mako_FX_Reverb_SetMode15();  //R5.00 Garage 2
    void Mako_FX_Reverb_SetMode16();  //R5.00 Inverted
    void Mako_FX_Reverb_SetMode17();  //R5.00 Hangar
    void Mako_FX_Reverb_SetMode18();  //R5.00 Inverted 2
    void Mako_FX_Reverb_SetMode19();  //R5.00 Regent
    void Mako_FX_Reverb_CalcSize();
    float Mako_FX_Reverb_Ducking(float tSample, int channel); //R2.22 Added.

    float Mako_FX_None(float tSample, int channel); 
    float Mako_Modulate(float tSample, int channel);
    float Mako_FX_Chorus1(float tSample, int channel);
    float Mako_FX_Tremolo1(float tSample, int channel);    
    float Mako_FX_Phaser1(float tSample, int channel);
    float Mako_FX_AutoWah1(float tSample, int channel);
    float Mako_FX_ModWahA1(float tSample, int channel);
    float Mako_FX_ModWahB1(float tSample, int channel);
    float Mako_FX_ModWahC1(float tSample, int channel);
    float Mako_FX_OctaWaver1(float tSample, int channel);
    float Mako_FX_Organa1(float tSample, int channel);
    float Mako_FX_Flange1(float tSample, int channel);
    float Mako_FX_Fiffy(float tSample, int channel);
    float Mako_FX_UniChorus(float tSample, int channel);
    float Mako_FX_WideLoad1(float tSample, int channel);
    float Mako_FX_WideLoad(float tSample, int channel);
    float Mako_FX_MoPhoSyn(float tSample, int channel);
    float Mako_FX_MoMoSyn(float tSample, int channel);
    float Mako_FX_SammySyn(float tSample, int channel);
    float Mako_FX_HarpySyn(float tSample, int channel);
    float Mako_FX_RotoBox(float tSample, int channel);
    float Mako_FX_MiniEcho(float tSample, int channel);
    float Mako_FX_MiniVerb(float tSample, int channel);
    float Mako_FX_AmbienceA(float tSample, int channel);
    float Mako_FX_AmbienceB(float tSample, int channel);
    float Mako_FX_VideoGame1(float tSample, int channel);
    float Mako_FX_DoubleChorus1(float tSample, int channel);

    float Mako_Modulate2(float tSample, int channel);
    float Mako_FX_Chorus2(float tSample, int channel);
    float Mako_FX_Tremolo2(float tSample, int channel);
    float Mako_FX_ModWahA2(float tSample, int channel);
    float Mako_FX_ModWahB2(float tSample, int channel);
    float Mako_FX_ModWahC2(float tSample, int channel);
    float Mako_FX_Phaser2(float tSample, int channel);
    float Mako_FX_AutoWah2(float tSample, int channel);
    float Mako_FX_OctaWaver2(float tSample, int channel);
    float Mako_FX_Organa2(float tSample, int channel);
    float Mako_FX_Flange2(float tSample, int channel);
    float Mako_FX_Fiffy2(float tSample, int channel);
    float Mako_FX_UniChorus2(float tSample, int channel);
    float Mako_FX_WideLoad2(float tSample, int channel);
    float Mako_FX_MoPhoSyn2(float tSample, int channel);
    float Mako_FX_MoMoSyn2(float tSample, int channel);
    float Mako_FX_SammySyn2(float tSample, int channel);
    float Mako_FX_HarpySyn2(float tSample, int channel);
    float Mako_FX_RotoBox2(float tSample, int channel);
    float Mako_FX_MiniEcho2(float tSample, int channel);
    float Mako_FX_MiniVerb2(float tSample, int channel);
    float Mako_FX_AmbienceA2(float tSample, int channel);
    float Mako_FX_AmbienceB2(float tSample, int channel);
    float Mako_FX_VideoGame2(float tSample, int channel);
    float Mako_FX_DoubleChorus2(float tSample, int channel);

    //R1.00 Impulse Response routines. 
    float Mako_CabSim(float tSample, int channel);
    void Mako_IR_Create_Left();
    void Mako_IR_Create_Right();
    void Mako_SetIR_Fill(int Idx, bool IsLeft, float IR[2048]);
    void Mako_SetIRQual();
    int IRL_Qual_Max = 2048;
    int IRL_Qual_Mask = 2047; //R5.00 0x07FF
    int IRR_Qual_Max = 2048;
    int IRR_Qual_Mask = 2047; //R5.00 0x07FF

    float Mako_Volume_Final(float tSample, int channel);

    float Mako_FreqTest(int channel);

    //R2.17 Get rate and array of RATES * 100000 to create int versions.
    float Mako_FX_PitchRateQuantize(float tRate);
    int PitchRates[13] = { 100000, 105945, 112245, 118920, 125993, 133484, 141420, 149832, 158741, 168180, 178180, 188775, 200000 };

    //****************************************************************************************************************
    //R1.00 IR CABS left and Right.
    //****************************************************************************************************************
    float TIRL[2049] = {};  //R1.00 LEFT speaker.
    float TIRR[2049] = {};  //R1.00 RIGHT speaker.
    float IRL_Raw[2048] = {}; //R5.00 The raw untouched IRs.
    float IRR_Raw[2048] = {};
    float TIRT[2049] = {};  //R1.00 Temp array for building edited IRs. Faster than allocating in function???

    //*****************************************************************
    // MAKO VARIABLES
    // Vars that process audio must be at least an array [2] since they
    // handle two channels (chan 0-left and 1-right) of audio.
    //*****************************************************************
    float pi = 3.14159265f;
    float pi2 = float(3.14159265 * 2.0);
    float sqrt2 = float(2.0 * 0.70710678);
    float sqrt2over2 = 0.70710678f;

    //bool SETUPS_AllowLoading = false;

    float TuneTime = 0.0f;
    long TuneCross0 = 0;
    long TuneCross1 = 0;
    long TuneCross2 = 0;
    long TuneCross3 = 0;
    float TuneLast = -1.0f;
    float TuneLPLast = -1.0f;
    long TuneCount = 0;
    float TuneMax = 0.0f;

    tp_filter fil_Out_LP = { };  //R2.00 Output Hi Cut.
    tp_filter fil_Out_HP = { };  //R2.00 Output Lo Cut.
    
    tp_filter fil_Amp_Boom = { };  //R2.23 BOOM High Pass Boom.
    tp_filter fil_Amp_Crisp = { }; //R2.23 CRISP Low Pass Boom.
    tp_filter fil_Amp_LP = { };       //R2.00 Amp Low Pass after Clipping stage.
    tp_filter fil_Amp_EQ1 = { };
    tp_filter fil_Amp_EQ2 = { };
    tp_filter fil_Amp_EQ3 = { };
    tp_filter fil_Amp_EQ4 = { };
    tp_filter fil_Amp_EQ5 = { };
    tp_filter fil_Amp_EQ6 = { };
    tp_filter fil_Amp_EQ7 = { };
    //tp_filter fil_Amp_EQ8 = { };

    //R2.00 PHASERS
    float f10a_xn[2] = {}, f10a_xnz1[2] = {}, f10a_xnz2[2] = {}, f10a_ynz1[2] = {}, f10a_ynz2[2] = {}, f10a_offset[2] = {};
    float f10b_xn[2] = {}, f10b_xnz1[2] = {}, f10b_xnz2[2] = {}, f10b_ynz1[2] = {}, f10b_ynz2[2] = {}, f10b_offset[2] = {};
    float f10c_xn[2] = {}, f10c_xnz1[2] = {}, f10c_xnz2[2] = {}, f10c_ynz1[2] = {}, f10c_ynz2[2] = {}, f10c_offset[2] = {};
    float f10d_xn[2] = {}, f10d_xnz1[2] = {}, f10d_xnz2[2] = {}, f10d_ynz1[2] = {}, f10d_ynz2[2] = {}, f10d_offset[2] = {};
    float f10e_xn[2] = {}, f10e_xnz1[2] = {}, f10e_xnz2[2] = {}, f10e_ynz1[2] = {}, f10e_ynz2[2] = {}, f10e_offset[2] = {};
    float f10f_xn[2] = {}, f10f_xnz1[2] = {}, f10f_xnz2[2] = {}, f10f_ynz1[2] = {}, f10f_ynz2[2] = {}, f10f_offset[2] = {};
    float fM2_10a_xn[2] = {}, fM2_10a_xnz1[2] = {}, fM2_10a_xnz2[2] = {}, fM2_10a_ynz1[2] = {}, fM2_10a_ynz2[2] = {}, fM2_10a_offset[2] = {};
    float fM2_10b_xn[2] = {}, fM2_10b_xnz1[2] = {}, fM2_10b_xnz2[2] = {}, fM2_10b_ynz1[2] = {}, fM2_10b_ynz2[2] = {}, fM2_10b_offset[2] = {};
    float fM2_10c_xn[2] = {}, fM2_10c_xnz1[2] = {}, fM2_10c_xnz2[2] = {}, fM2_10c_ynz1[2] = {}, fM2_10c_ynz2[2] = {}, fM2_10c_offset[2] = {};
    float fM2_10d_xn[2] = {}, fM2_10d_xnz1[2] = {}, fM2_10d_xnz2[2] = {}, fM2_10d_ynz1[2] = {}, fM2_10d_ynz2[2] = {}, fM2_10d_offset[2] = {};
        
    //R1.00 PHASER
    tp_coeffs f10a_coeffs = {};   
    tp_coeffs f10b_coeffs = {};
    tp_coeffs f10c_coeffs = {};
    tp_coeffs f10d_coeffs = {};
    tp_coeffs f10e_coeffs = {};
    tp_coeffs f10f_coeffs = {};
    tp_coeffs fM2_10a_coeffs = {};  
    tp_coeffs fM2_10b_coeffs = {};
    tp_coeffs fM2_10c_coeffs = {};
    tp_coeffs fM2_10d_coeffs = {};

    //R1.00 Pre Calc some Linear amplitude calcs.
    float LinearGain_3dB = pow(10.0f, 3.0f / 20.0f);
    float LinearGain_6dB = pow(10.0f, 6.0f / 20.0f);
    float LinearGain_12dB = pow(10.0f, 12.0f / 20.0f);
    float LinearGain_20dB = pow(10.0f, 20.0f / 20.0f);
    float LinearGain_3dB_Inv = 1.0f / pow(10.0f, 3.0f / 20.0f);
    float LinearGain_6dB_Inv = 1.0f / pow(10.0f, 6.0f / 20.0f);
    float LinearGain_12dB_Inv = 1.0f / pow(10.0f, 12.0f / 20.0f);
    float LinearGain_20dB_Inv = 1.0f / pow(10.0f, 20.0f / 20.0f);

    float Release_100mS = 0.0f;
    float Release_200mS = 0.0f;
    float Release_300mS = 0.0f;
    float Release_400mS = 0.0f;
    float Release_500mS = 0.0f;

    float Signal_Last[2] = {};
    float Signal_AVG[2] = {};
    float Signal_AVG_Acc[2] = {};
    int Signal_AVG_Cnt[2] = {};
    float Signal_Max[2] = {};
    float Signal_VolFade[2] = {};
    bool Signal_VolFadeOn[2] = { false, false };
    bool Signal_VolFadeReset[2] = { false, false };

    float DFG = 0.0f;
    float makoTreble_Last = .5f;
    float makoBass_Last = .5f;
    float makoTrebleCut_Last = 1500.0f;
    float makoBassCut_Last = 150.0f;
    float Chan0_Sample = 0.0f;
    float FrenzyVol[2] = { .0f };

    float MixHP_Sample[2] = {};
    float MixHP_SampleRaw[2] = {};

    //R5.00 REVERB variables. 
    float Reverb_Gain_Factor = 0.0f;
    float Reverb_B[2][192010] = {};
    float Reverb_B_Last[2] = {};
    int   Reverb_B_Ring1[2][64] = {};
    float Reverb_B_Ring1_Gain[64] = {};
    float Reverb_B_Ring1_GainInv[64] = {};
    int   Reverb_B_Ring1_Max[2] = {};
    float RevMod_B[2][8010] = {};
    int   RevMod_B_Ring1[2] = {};
    int   RevMod_B_Ring1_Max[2] = {};
    float RevMod_B_Offset[2] = {};
    float RevMod_B_Offset_Min[2] = {};
    float RevMod_B_Offset_Max[2] = {};

    //R5.00 Added.    
    float RevMod_B_Rate[2] = {};
    float RevMod_B_Rate_Up = 0.0f;
    float RevMod_B_Rate_Down = 0.0f;
    float RevMod_Osc1[2] = {};
    float RevMod_Osc1_Rate[2] = { .001f, .001f };
    float Rev_Flange_Rate = 40.0f / 250.0f; //R5.00 Based on chorus rate (250).
    float Rev_Flange_Limit = 80.0f;


    //R2.22 Added PreDelay and Ducking to reverb.
    float PreDBuff[2][76810] = {};
    int PreDMax = 76800;
    int PreDCurrIdx[2] = {};
    int PreDEnd = 0;
    float Reverb_PreD = 0.0f;       //R2.22 Must be float or editor calls are bad.
    float Reverb_PreD_Last = 0.0f;
    float Reverb_Duck = 0.0f;
    float Reverb_Duck_Fac[2] = {};
    float Reverb_Duck_Peak[2] = {};

    //R5.00 16 Buffer Verb vars.
    float Rev_Buffer[2][16][80000] = {};
    float RevB_Gain[16] = { };
    int RevB_Idx[2][16] = { };
    int RevB_Max[2][16] = { };
    float Rev_Echo_Gain = 2.0f;  //R5.00 Added to dial in Verb volumes.
    int Rev_Buffer_Count = 16;   //R5.00 Added for Springy verb.

    //R5.00 DELAY Variables.
    float Delay_B[2][192010] = { };   //R1.00 T192000 is used to clear buffers in Settings Update. 
    int Delay_B_Ring1[2] = { };
    int Delay_B_Ring1_Max[2] = { };

    //R5.00 MODULATION 1 Variables.
    float Mod1_B[2][38010] = {  };
    float Mod1_B_Last[2] = {  };
    float Mod1_B_Last2[2] = {  };    
    int Mod1_B_Ring1[2] = { };
    int Mod1_B_Ring1_Max[2] = { };
    float Mod1_B_Offset1[2] = { };
    float Mod1_B_Offset2[2] = { };
    float Mod1_B_Offset_Min[2] = { };
    float Mod1_B_Offset_Max[2] = { };
    float Mod1_B_Rate1[2] = { };
    float Mod1_B_Rate2[2] = { };
    float Mod1_B_Rate_Up = 0.0f;
    float Mod1_B_Rate_Down = 0.0f;
    float Mod1_Wave[2] = {  };
    float Mod1_Wave_Ramp[2] = { 1.0f, 1.0f };
    float Mod1_Wave_RampVal[2] = {  };
    float Mod1_Peak[2] = {  };
    float Mod1_Peak_Last[2] = {  };
    int Mod1_Peak_HoldCnt[2] = {  };         //R2.17 Sample Count since last event. Used for how long to wait after an event.
    float Mod1_Avg[2] = {  };                //R2.17 Avg volume to find when we are playing and when we are not. 
    float Mod1_KeyDown[2] = {  };     
    float Mod1_Var[5][2] = {};               //R5.00 PreCalc vars to speed up processing.
    int Mod1_iVar[2][9] = {};                //R5.00 Reverb Array indexes.    
    tp_filter Mod1_Filt01 = {};
    tp_filter Mod1_Filt02 = {};

    int Mod1_BufferEnd[2] = { 32700, 32700 };  //R5.00 Reverb/Delay buffer end points. 

    struct t_VideoGameDef
    {
        int cnt;
        float Rate[8];
        int Depth[8];
    };
    t_VideoGameDef VideoGameDef1;
    t_VideoGameDef VideoGameDef2;
    
    int   Mod1_PitchCnt[2] = {  };               //R2.17 How many samples per Zero Crossing.
    float Mod1_PitchInc[2] = {  };               //R2.17 How many samples to make a SIN wave over.    
    float Mod1_Sin[2] = {  };                    //R2.17 Current angle of our sin wave generator. 
    float Mod1_Phase_Last_Sample[2] = { };
    float Mod1_B_Idx2[2] = { };              //R2.00 Added for Octaver, Organa
    float Mod1_B_Fac[2] = { };               //R2.00 Added for Octaver, Organa
    float Mod1_B_tS[2] = { };                //R2.00 Added for Octaver, Organa

    float Mod1_B_Idx1[2] = { };              //R5.00 Organa Double mod.
    //float Mod1_B_Rate1[2] = {};

    int Mod1_PolyDown[2][16] = {};
    float Mod1_PolyVol[2][16] = {};
    int Mod1_PolyVoiceNext[2] = {};
    int Mod1_PolyVoiceCurr[2] = {};
    int Mod1_PolyVCount[2] = {};       
    float Mod1_PolyInc[2][16] = {};
    float Mod1_PolySample[2][16] = {};

    //R5.00 MODULATION 2 Variables.
    float Mod2_B[2][38010] = {  };
    float Mod2_B_Last[2] = {  };
    float Mod2_B_Last2[2] = {  };
    int Mod2_B_Ring1[2] = { 0 };
    int Mod2_B_Ring1_Max[2] = { 0 };
    float Mod2_B_Offset1[2] = {  };
    float Mod2_B_Offset2[2] = {  };
    float Mod2_B_Offset_Min[2] = {  };
    float Mod2_B_Offset_Max[2] = {  };
    float Mod2_B_Rate[2] = {};
    float Mod2_B_Rate_Up = 0.0f;
    float Mod2_B_Rate_Down = 0.0f;
    float Mod2_Wave[2] = {  };
    float Mod2_Wave_Ramp[2] = { 1.0f, 1.0f };
    float Mod2_Wave_RampVal[2] = {  };
    float Mod2_Peak[2] = {  };
    float Mod2_Peak_Last[2] = {  };
    int   Mod2_PitchCnt[2] = {  };                 //R2.17 How many samples per Zero Crossing.
    float Mod2_PitchInc[2] = {  };                 //R2.17 How many samples to make a SIN wave over.
    float Mod2_Sin[2] = {  };                      //R2.17 Current angle of our sin wave generator. 
    float Mod2_Phase_Last_Sample[2] = {  };
    float Mod2_B_Idx2[2] = { };              //R2.00 Added for Octaver, Organa
    float Mod2_B_Fac[2] = { };               //R2.00 Added for Octaver, Organa
    float Mod2_B_tS[2] = { };                //R2.00 Added for Octaver, Organa
    
    float Mod2_B_Idx1[2] = { };              //R5.00 Organa Double mod.
    float Mod2_B_Rate1[2] = {};
    float Mod2_B_Rate2[2] = {};

    int   Mod2_Peak_HoldCnt[2] = {  };            //R2.17 Sample Count since last event. Used for how long to wait after an event.
    float Mod2_Avg[2] = {  };                     //R2.17 Avg volume to find when we are playing and when we are not. 
    float Mod2_KeyDown[2] = {  };
    float Mod2_Var[5][2] = {};                 //R5.00 PreCalc vars to speed up processing.
    int Mod2_iVar[2][9] = {};                  //R5.00 Reverb Array indexes.
    tp_filter Mod2_Filt01 = {};
    tp_filter Mod2_Filt02 = {};

    int Mod2_BufferEnd[2] = { 32700, 32700 };  //R5.00 Reverb/Delay buffer end points. 

    int   Mod2_PolyDown[2][16] = {};
    float Mod2_PolyVol[2][16] = {};
    int   Mod2_PolyVoiceNext[2] = {};
    int   Mod2_PolyVoiceCurr[2] = {};
    int   Mod2_PolyVCount[2] = {};
    float Mod2_PolyInc[2][16] = {};
    float Mod2_PolySample[2][16] = {};

    float Reverb_Mod_Wave[2] = {  };
    float Reverb_Mod_Wave_Ramp[2] = {  };
    float Reverb_Mod_B_Last[2] = {  };

    float IRB[2][2048] = {  };
    int IRB_Ring1[2] = {  };

    float InEQ_AudioBuffer[2][2048] = {  };
    int InEQB_Ring1[2] = {  };
    float AmpSample_Last = 0.0f;            //R5.00 Added for up sampling interpolation.

    //R2.22 Added Input IR amp styles.
    float Mako_Amp_InputIR(float tSample, int channel);
    float Mako_Amp_InputIR_4x(float tSample, int channel);
    float Mako_Amp_Off(float tSample, int channel);
    float InputEQ[1024] = { };
    
    //**************************************************



    
public:
    float makoIRPulse_Data[2060];
    float InputEQ_FromFile[2049] = {1.0f, };
    float InputEQ_LastUsed[2049] = { 1.0f, };  //R3.00 Last Used amp from loaded Preset.
    float InputEQ_VOffset = 0.0f;
    float InputEQ_GainRange = .25f;    //R2.22 Need adjustable gain to match IR gain.
    float InputEQ_IRGain = .25f;
    bool  InputEQ_PreEQ = false;
    
    //***************************************************************
    // IR CABS FROM HERE ON OUT
    //***************************************************************

private:

    const float InputEQ_J8223[1024] = {
0.91557f, -0.153018f, -0.124307f, -0.100982f, -0.082033f, -0.066638f, -0.054132f, -0.043971f, -0.035717f, -0.029011f,
-0.023563f, -0.019137f, -0.015542f, -0.012621f, -0.010247f, -0.008319f, -0.006753f, -0.005481f, -0.004447f, -0.003607f,
-0.002925f, -0.002371f, -0.00192f, -0.001554f, -0.001257f, -0.001016f, -0.00082f, -0.00066f, -0.000531f, -0.000426f,
-0.00034f, -0.000271f, -0.000214f, -0.000169f, -0.000131f, -0.000101f, -0.000077f, -0.000057f, -0.00004f, -0.000027f,
-0.000017f, -0.000008f, -0.000001f, 0.000005f, 0.00001f, 0.000013f, 0.000016f, 0.000019f, 0.000021f, 0.000023f,
0.000024f, 0.000025f, 0.000026f, 0.000027f, 0.000027f, 0.000028f, 0.000028f, 0.000028f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.000029f, 0.000029f, 0.000029f, 0.000029f,
    };

 
    const float InputEQ_5153[1024] = {
        0.000004f, 0.00007f, 0.000646f, 0.003767f, 0.015672f, 0.049651f, 0.124972f, 0.257786f, 0.446548f, 0.662761f,
0.856957f, 0.978829f, 1.0f, 0.926084f, 0.790692f, 0.634911f, 0.486053f, 0.349619f, 0.216986f, 0.07963f,
-0.061156f, -0.194032f, -0.304897f, -0.3857f, -0.438551f, -0.472647f, -0.497175f, -0.516195f, -0.528786f, -0.532662f,
-0.527405f, -0.515382f, -0.5006f, -0.486447f, -0.473687f, -0.460363f, -0.443815f, -0.422789f, -0.397704f, -0.369595f,
-0.339327f, -0.307467f, -0.274252f, -0.23968f, -0.204048f, -0.168412f, -0.134176f, -0.102221f, -0.072704f, -0.045649f,
-0.021256f, 0.000427f, 0.019617f, 0.036358f, 0.05041f, 0.061757f, 0.070806f, 0.077912f, 0.083138f, 0.086678f,
0.089043f, 0.090596f, 0.091325f, 0.091272f, 0.090739f, 0.089859f, 0.088319f, 0.085729f, 0.081917f, 0.076764f,
0.070118f, 0.062129f, 0.053404f, 0.04461f, 0.036159f, 0.02842f, 0.021942f, 0.017191f, 0.014207f, 0.012674f,
0.012207f, 0.012435f, 0.012972f, 0.013531f, 0.014043f, 0.014475f, 0.014574f, 0.014015f, 0.012801f, 0.011216f,
0.009385f, 0.007218f, 0.004767f, 0.002293f, 0.000001f, -0.001998f, -0.003479f, -0.00421f, -0.004254f, -0.003872f,
-0.003156f, -0.00204f, -0.000645f, 0.000707f, 0.001841f, 0.002813f, 0.003613f, 0.004073f, 0.004114f, 0.003831f,
0.003281f, 0.002415f, 0.00131f, 0.00023f, -0.000663f, -0.001468f, -0.002284f, -0.002986f, -0.003406f, -0.003556f,
-0.003493f, -0.003152f, -0.002544f, -0.001953f, -0.001703f, -0.001868f, -0.002375f, -0.00322f, -0.004371f, -0.005624f,
-0.006742f, -0.007653f, -0.008339f, -0.008607f, -0.008193f, -0.007072f, -0.005523f, -0.003865f, -0.002306f, -0.001014f,
-0.000131f, 0.000366f, 0.000639f, 0.000748f, 0.000598f, 0.000149f, -0.000467f, -0.001096f, -0.001644f, -0.002014f,
-0.002093f, -0.001878f, -0.001503f, -0.001103f, -0.000712f, -0.000282f, 0.000236f, 0.000812f, 0.00133f, 0.001658f,
0.001731f, 0.00155f, 0.001186f, 0.000778f, 0.000452f, 0.000211f, -0.000006f, -0.000179f, -0.000202f, -0.000018f,
0.00033f, 0.00078f, 0.001301f, 0.001847f, 0.002316f, 0.002618f, 0.002737f, 0.002694f, 0.002491f, 0.002166f,
0.001837f, 0.001625f, 0.001519f, 0.001434f, 0.001381f, 0.001474f, 0.001754f, 0.002133f, 0.002547f, 0.003029f,
0.003571f, 0.004069f, 0.004447f, 0.004715f, 0.00485f, 0.004772f, 0.004509f, 0.004236f, 0.004082f, 0.003992f,
0.003882f, 0.003788f, 0.003773f, 0.003817f, 0.003914f, 0.00418f, 0.004697f, 0.005328f, 0.00584f, 0.006132f,
0.006226f, 0.006127f, 0.005874f, 0.005619f, 0.005467f, 0.005304f, 0.004966f, 0.004521f, 0.004218f, 0.004203f,
0.004427f, 0.004794f, 0.005217f, 0.005572f, 0.005784f, 0.005967f, 0.006274f, 0.006622f, 0.006748f, 0.006553f,
0.006198f, 0.005867f, 0.005614f, 0.005444f, 0.005359f, 0.005305f, 0.005216f, 0.005185f, 0.0054f, 0.005883f,
0.006423f, 0.006833f, 0.007114f, 0.007317f, 0.007423f, 0.007436f, 0.007415f, 0.007321f, 0.007006f, 0.006467f,
0.005932f, 0.00559f, 0.005386f, 0.005197f, 0.005043f, 0.005016f, 0.005133f, 0.005379f, 0.005768f, 0.006236f,
0.006589f, 0.006695f, 0.00665f, 0.006628f, 0.006628f, 0.006531f, 0.006325f, 0.006111f, 0.00591f, 0.005681f,
0.005515f, 0.005571f, 0.005818f, 0.006066f, 0.006242f, 0.006424f, 0.006609f, 0.006697f, 0.006704f, 0.006742f,
0.006788f, 0.006676f, 0.006362f, 0.005999f, 0.005724f, 0.005538f, 0.005423f, 0.005407f, 0.005452f, 0.005442f,
0.005387f, 0.005466f, 0.00577f, 0.006122f, 0.006297f, 0.006267f, 0.006144f, 0.005992f, 0.005824f, 0.005666f,
0.005493f, 0.005213f, 0.004813f, 0.004452f, 0.004297f, 0.004335f, 0.004438f, 0.004553f, 0.004721f, 0.004955f,
0.005201f, 0.005423f, 0.005625f, 0.005775f, 0.005811f, 0.005747f, 0.005671f, 0.005609f, 0.005487f, 0.00527f,
0.005035f, 0.004872f, 0.004798f, 0.004803f, 0.004888f, 0.005028f, 0.005154f, 0.005229f, 0.005272f, 0.005289f,
0.005249f, 0.005134f, 0.004982f, 0.00484f, 0.004708f, 0.004551f, 0.004343f, 0.004078f, 0.003793f, 0.003587f,
0.003558f, 0.003719f, 0.003972f, 0.004182f, 0.004264f, 0.004232f, 0.004179f, 0.004198f, 0.004296f, 0.004394f,
0.004387f, 0.004229f, 0.003955f, 0.003645f, 0.003382f, 0.003215f, 0.003142f, 0.003133f, 0.003167f, 0.003227f,
0.003295f, 0.003353f, 0.003416f, 0.003514f, 0.003648f, 0.00378f, 0.00385f, 0.003812f, 0.003652f, 0.003407f,
0.003162f, 0.002993f, 0.002927f, 0.002944f, 0.003f, 0.003047f, 0.003062f, 0.003051f, 0.003048f, 0.00309f,
0.003173f, 0.003235f, 0.003202f, 0.003064f, 0.00288f, 0.00272f, 0.002612f, 0.002554f, 0.002506f, 0.00242f,
0.002292f, 0.002194f, 0.0022f, 0.002298f, 0.002413f, 0.002489f, 0.00251f, 0.002477f, 0.002425f, 0.002417f,
0.002458f, 0.002453f, 0.002305f, 0.002036f, 0.001756f, 0.001546f, 0.001422f, 0.001367f, 0.001334f, 0.001263f,
0.001158f, 0.001119f, 0.001232f, 0.001444f, 0.001608f, 0.001643f, 0.001577f, 0.001479f, 0.001403f, 0.001405f,
0.001508f, 0.001637f, 0.001659f, 0.001523f, 0.00131f, 0.001124f, 0.001004f, 0.000957f, 0.000994f, 0.001075f,
0.001099f, 0.001009f, 0.000866f, 0.000765f, 0.000726f, 0.000724f, 0.000758f, 0.000816f, 0.000823f, 0.000723f,
0.000589f, 0.000543f, 0.000594f, 0.000655f, 0.000693f, 0.00074f, 0.000789f, 0.000798f, 0.000777f, 0.000769f,
0.000761f, 0.000712f, 0.000636f, 0.000583f, 0.000543f, 0.000465f, 0.000357f, 0.000292f, 0.000293f, 0.000286f,
0.000202f, 0.000062f, -0.00007f, -0.000163f, -0.000197f, -0.00015f, -0.000061f, -0.000036f, -0.00013f, -0.000272f,
-0.000351f, -0.000348f, -0.000307f, -0.000257f, -0.000221f, -0.000251f, -0.000365f, -0.000496f, -0.000553f, -0.000526f,
-0.000486f, -0.000495f, -0.00057f, -0.000693f, -0.000806f, -0.000828f, -0.000724f, -0.000573f, -0.000495f, -0.000516f,
-0.000556f, -0.000526f, -0.000422f, -0.000302f, -0.000234f, -0.000255f, -0.000355f, -0.000468f, -0.000521f, -0.000515f,
-0.000509f, -0.000549f, -0.00062f, -0.000684f, -0.000724f, -0.000739f, -0.000722f, -0.000676f, -0.000625f, -0.000606f,
-0.000644f, -0.000742f, -0.000888f, -0.001043f, -0.001152f, -0.001185f, -0.001185f, -0.001213f, -0.00128f, -0.001344f,
-0.001369f, -0.001357f, -0.001321f, -0.001272f, -0.00122f, -0.001168f, -0.001114f, -0.001072f, -0.001078f, -0.001147f,
-0.001236f, -0.001278f, -0.001264f, -0.001266f, -0.001357f, -0.001528f, -0.001687f, -0.001735f, -0.001639f, -0.001456f,
-0.001304f, -0.001274f, -0.001346f, -0.001409f, -0.001365f, -0.001222f, -0.001082f, -0.001042f, -0.001121f, -0.001266f,
-0.001408f, -0.001496f, -0.001525f, -0.001527f, -0.001543f, -0.001575f, -0.001586f, -0.001555f, -0.001493f, -0.001424f,
-0.001345f, -0.001252f, -0.00116f, -0.001103f, -0.001111f, -0.001192f, -0.001324f, -0.001462f, -0.001545f, -0.001545f,
-0.001509f, -0.001521f, -0.001612f, -0.001721f, -0.001756f, -0.001678f, -0.001512f, -0.001331f, -0.001224f, -0.001245f,
-0.001352f, -0.001444f, -0.00146f, -0.001433f, -0.001449f, -0.001559f, -0.001745f, -0.001934f, -0.002041f, -0.002015f,
-0.001881f, -0.001726f, -0.00164f, -0.001641f, -0.001667f, -0.001643f, -0.001543f, -0.001397f, -0.001277f, -0.001264f,
-0.001395f, -0.001613f, -0.001802f, -0.00188f, -0.001862f, -0.001819f, -0.001796f, -0.001796f, -0.001803f, -0.001786f,
-0.001703f, -0.00154f, -0.00135f, -0.001205f, -0.00114f, -0.001151f, -0.00122f, -0.001306f, -0.001347f, -0.001323f,
-0.001293f, -0.001334f, -0.001445f, -0.001551f, -0.001586f, -0.001537f, -0.001436f, -0.001334f, -0.001274f, -0.001269f,
-0.001287f, -0.001288f, -0.001276f, -0.001293f, -0.001358f, -0.001447f, -0.001531f, -0.001606f, -0.001678f, -0.001735f,
-0.001764f, -0.001759f, -0.001717f, -0.001632f, -0.001529f, -0.00146f, -0.001452f, -0.001467f, -0.001455f, -0.001412f,
-0.001384f, -0.0014f, -0.001458f, -0.001535f, -0.001602f, -0.001623f, -0.001595f, -0.001571f, -0.001607f, -0.001671f,
-0.00166f, -0.001518f, -0.001291f, -0.001081f, -0.000975f, -0.001005f, -0.001119f, -0.001201f, -0.001163f, -0.001047f,
-0.00099f, -0.001095f, -0.00133f, -0.001576f, -0.00172f, -0.001709f, -0.001564f, -0.001392f, -0.001321f, -0.00139f,
-0.001497f, -0.0015f, -0.001349f, -0.001118f, -0.00093f, -0.000884f, -0.00101f, -0.001233f, -0.001406f, -0.00142f,
-0.001305f, -0.001178f, -0.001126f, -0.001158f, -0.001238f, -0.001312f, -0.001312f, -0.001205f, -0.001043f, -0.000934f,
-0.000943f, -0.001042f, -0.001171f, -0.001275f, -0.001306f, -0.001246f, -0.001143f, -0.001096f, -0.00115f, -0.001261f,
-0.001347f, -0.001363f, -0.001299f, -0.001168f, -0.001007f, -0.00088f, -0.000828f, -0.000829f, -0.000845f, -0.000865f,
-0.000892f, -0.000911f, -0.000912f, -0.000923f, -0.000979f, -0.001071f, -0.00115f, -0.001185f, -0.001183f, -0.001155f,
-0.001102f, -0.00104f, -0.000992f, -0.000966f, -0.000946f, -0.000928f, -0.000924f, -0.000929f, -0.00091f, -0.000855f,
-0.000804f, -0.000793f, -0.000803f, -0.000788f, -0.000741f, -0.000687f, -0.000648f, -0.000638f, -0.000661f, -0.000702f,
-0.000729f, -0.000727f, -0.000729f, -0.000766f, -0.000823f, -0.000857f, -0.000859f, -0.000856f, -0.000876f, -0.000909f,
-0.000925f, -0.000901f, -0.000833f, -0.000742f, -0.000664f, -0.000633f, -0.000649f, -0.000668f, -0.000654f, -0.000614f,
-0.000573f, -0.000535f, -0.000505f, -0.000506f, -0.000554f, -0.000624f, -0.000673f, -0.000681f, -0.000662f, -0.000642f,
-0.000644f, -0.000687f, -0.000762f, -0.000824f, -0.000824f, -0.000762f, -0.000687f, -0.000638f, -0.000607f, -0.00057f,
-0.000512f, -0.000437f, -0.000359f, -0.000302f, -0.000287f, -0.000295f, -0.000285f, -0.00024f, -0.000198f, -0.000211f,
-0.000293f, -0.000414f, -0.00052f, -0.000565f, -0.000538f, -0.000478f, -0.000455f, -0.000503f, -0.000578f, -0.000599f,
-0.000535f, -0.000429f, -0.000352f, -0.000341f, -0.000388f, -0.000451f, -0.000473f, -0.000413f, -0.000297f, -0.000193f,
-0.000148f, -0.000159f, -0.000211f, -0.000291f, -0.000364f, -0.000383f, -0.000336f, -0.000267f, -0.000231f, -0.000254f,
-0.000334f, -0.000448f, -0.000538f, -0.000542f, -0.000457f, -0.000354f, -0.000311f, -0.000334f, -0.000371f, -0.000367f,
-0.000298f, -0.00018f, -0.000075f, -0.000049f, -0.000106f, -0.000168f, -0.000155f, -0.000074f, 0.000004f, 0.000021f,
-0.000022f, -0.000094f, -0.000157f, -0.000185f, -0.000179f, -0.000169f, -0.000182f, -0.000203f, -0.000203f, -0.000191f,
-0.000204f, -0.000246f, -0.000271f, -0.000237f, -0.000159f, -0.00009f, -0.000073f, -0.000113f, -0.000174f, -0.000186f,
-0.000104f, 0.000037f, 0.000139f, 0.00014f, 0.000072f, 0.000008f, -0.000021f, -0.00003f, -0.000041f, -0.000066f,
-0.000107f, -0.000158f, -0.0002f, -0.000222f, -0.000235f, -0.000237f, -0.000199f, -0.000107f, 0.000002f, 0.000066f,
0.000052f, -0.000014f, -0.000083f, -0.000114f, -0.000091f, -0.00003f, 0.000021f, 0.000018f, -0.000029f, -0.000068f,
-0.000053f, 0.000012f, 0.000089f, 0.000136f, 0.000139f, 0.00012f, 0.000115f, 0.000142f, 0.000175f, 0.000174f,
0.000131f, 0.000074f, 0.000039f, 0.000032f, 0.000035f, 0.000027f, 0.000004f, -0.00002f, -0.000022f, 0.000017f,
0.00009f, 0.000163f, 0.000208f, 0.000214f, 0.000194f, 0.000165f, 0.000138f, 0.000113f, 0.00008f, 0.000031f,
-0.000031f, -0.000094f, -0.00014f, -0.000159f, -0.000149f, -0.000112f, -0.000054f, 0.000009f, 0.000062f, 0.000104f,
0.000146f, 0.000195f, 0.000255f, 0.000311f, 0.000336f, 0.000301f, 0.000209f, 0.000105f, 0.000046f, 0.000064f,
0.000147f, 0.000232f, 0.000244f, 0.000168f, 0.000073f, 0.000054f, 0.000146f, 0.000296f, 0.000411f, 0.000425f,
0.000342f, 0.000224f, 0.000136f, 0.000099f, 0.000078f, 0.00003f, -0.000048f, -0.000118f, -0.000147f, -0.000132f,
-0.000083f, -0.000011f, 0.000072f, 0.00016f, 0.00025f, 0.00033f, 0.000378f, 0.00038f, 0.000351f, 0.000317f,
0.000293f, 0.000276f, 0.000253f, 0.000208f, 0.000143f, 0.00008f, 0.000051f, 0.000066f, 0.000105f, 0.000138f,
0.000152f, 0.000171f, 0.00022f, 0.000292f, 0.00034f, 0.000325f, 0.000247f, 0.000143f, 0.000063f, 0.000042f,
0.000075f, 0.000118f, 0.000126f, 0.000092f, 0.000043f, 0.000022f, 0.000059f, 0.000151f, 0.00026f, 0.000324f,
0.000306f, 0.000228f, 0.000151f, 0.000131f, 0.000173f, 0.000238f, 0.000272f, 0.000238f, 0.000145f, 0.000057f,
0.000044f, 0.000114f, 0.000206f, 0.000249f,
    };


    const float InputEQ_RevRed[1024] = {
        0.0f, 0.000875f, 0.01075f, 0.060354f, 0.205083f, 0.471838f, 0.783538f, 0.988485f, 1.0f, 0.849156f,
0.589413f, 0.251798f, -0.094808f, -0.354586f, -0.493057f, -0.540554f, -0.52457f, -0.459341f, -0.378956f, -0.326174f,
-0.312113f, -0.314914f, -0.312586f, -0.299425f, -0.276998f, -0.246287f, -0.21062f, -0.176886f, -0.150166f, -0.130515f,
-0.115796f, -0.105584f, -0.100962f, -0.100755f, -0.100086f, -0.094489f, -0.084492f, -0.074215f, -0.066654f, -0.062377f,
-0.060702f, -0.059882f, -0.057707f, -0.053199f, -0.046557f, -0.037629f, -0.025944f, -0.011369f, 0.006018f, 0.025193f,
0.04366f, 0.059148f, 0.070903f, 0.078434f, 0.080605f, 0.077099f, 0.06963f, 0.061057f, 0.054027f, 0.050281f,
0.050045f, 0.051849f, 0.053528f, 0.053211f, 0.049653f, 0.043021f, 0.035172f, 0.028058f, 0.022411f, 0.018288f,
0.015576f, 0.013709f, 0.011915f, 0.009495f, 0.005477f, -0.000877f, -0.008539f, -0.014678f, -0.017156f, -0.016142f,
-0.012543f, -0.006634f, 0.000547f, 0.006249f, 0.008281f, 0.007437f, 0.005962f, 0.004093f, 0.000229f, -0.005519f,
-0.010747f, -0.01418f, -0.016653f, -0.018167f, -0.017131f, -0.013264f, -0.008235f, -0.002912f, 0.00295f, 0.008093f,
0.010382f, 0.010365f, 0.010458f, 0.010583f, 0.008475f, 0.004109f, 0.000263f, -0.001299f, -0.001539f, -0.001835f,
-0.001901f, -0.000714f, 0.001608f, 0.00384f, 0.005118f, 0.005517f, 0.005469f, 0.005294f, 0.005412f, 0.006683f,
0.009849f, 0.014376f, 0.018571f, 0.021293f, 0.022981f, 0.024317f, 0.024363f, 0.021372f, 0.015451f, 0.0087f,
0.002831f, -0.001475f, -0.003455f, -0.002754f, -0.000435f, 0.002307f, 0.005573f, 0.00964f, 0.013536f, 0.015821f,
0.016003f, 0.01452f, 0.012049f, 0.009435f, 0.007624f, 0.007108f, 0.007642f, 0.008356f, 0.008162f, 0.007055f,
0.006838f, 0.008733f, 0.010839f, 0.010592f, 0.008881f, 0.008505f, 0.009511f, 0.009659f, 0.008467f, 0.00708f,
0.005584f, 0.004157f, 0.00467f, 0.007253f, 0.008448f, 0.006696f, 0.005392f, 0.006727f, 0.008013f, 0.007488f,
0.007419f, 0.008789f, 0.009311f, 0.008183f, 0.007286f, 0.00734f, 0.006862f, 0.005068f, 0.003471f, 0.003761f,
0.005126f, 0.00558f, 0.005343f, 0.006144f, 0.007726f, 0.008123f, 0.007056f, 0.006515f, 0.007779f, 0.009314f,
0.008751f, 0.006597f, 0.005539f, 0.005741f, 0.00481f, 0.002974f, 0.003226f, 0.005771f, 0.007295f, 0.006184f,
0.004484f, 0.004371f, 0.00554f, 0.006573f, 0.007079f, 0.007471f, 0.007487f, 0.006337f, 0.00431f, 0.002954f,
0.003213f, 0.004146f, 0.004119f, 0.003018f, 0.002346f, 0.002947f, 0.003942f, 0.004471f, 0.00492f, 0.005552f,
0.005728f, 0.005363f, 0.005254f, 0.005442f, 0.005208f, 0.004643f, 0.004393f, 0.004328f, 0.003915f, 0.003186f,
0.002463f, 0.001986f, 0.002185f, 0.003201f, 0.003974f, 0.003393f, 0.002334f, 0.002522f, 0.003632f, 0.00411f,
0.004019f, 0.004144f, 0.003801f, 0.002426f, 0.001302f, 0.001427f, 0.001887f, 0.001593f, 0.000671f, -0.000069f,
0.000306f, 0.001976f, 0.003458f, 0.003126f, 0.001632f, 0.00103f, 0.001891f, 0.002987f, 0.003367f, 0.003159f,
0.002501f, 0.001234f, -0.000076f, -0.000253f, 0.00072f, 0.001303f, 0.000651f, -0.000055f, 0.000372f, 0.001159f,
0.00111f, 0.000752f, 0.001122f, 0.001756f, 0.001636f, 0.000897f, 0.000342f, 0.000305f, 0.000505f, 0.000321f,
-0.000582f, -0.001604f, -0.001836f, -0.001329f, -0.000859f, -0.000588f, 0.000053f, 0.001074f, 0.001497f, 0.000772f,
-0.000156f, -0.000078f, 0.000852f, 0.001546f, 0.001286f, 0.000094f, -0.00148f, -0.002665f, -0.002871f, -0.001981f,
-0.000653f, -0.000232f, -0.001298f, -0.002476f, -0.002014f, -0.000276f, 0.000701f, -0.000042f, -0.001325f, -0.001658f,
-0.001183f, -0.001054f, -0.001435f, -0.001489f, -0.001263f, -0.001713f, -0.002753f, -0.003292f, -0.003087f, -0.002626f,
-0.001857f, -0.00092f, -0.000789f, -0.001538f, -0.001856f, -0.001383f, -0.001135f, -0.001199f, -0.000754f, -0.00038f,
-0.001439f, -0.00318f, -0.003465f, -0.002364f, -0.002082f, -0.003216f, -0.003884f, -0.002943f, -0.001698f, -0.001622f,
-0.002104f, -0.001828f, -0.001343f, -0.002012f, -0.003119f, -0.002844f, -0.001512f, -0.001157f, -0.002438f, -0.004027f,
-0.004566f, -0.00398f, -0.003099f, -0.002544f, -0.002333f, -0.002508f, -0.003133f, -0.003375f, -0.00227f, -0.000799f,
-0.000951f, -0.002442f, -0.003075f, -0.002372f, -0.002013f, -0.002769f, -0.00357f, -0.00363f, -0.003415f, -0.00334f,
-0.003048f, -0.002398f, -0.002152f, -0.002911f, -0.003847f, -0.003596f, -0.0024f, -0.001923f, -0.002638f, -0.003187f,
-0.002891f, -0.002837f, -0.003652f, -0.004168f, -0.003377f, -0.002201f, -0.002146f, -0.003184f, -0.003941f, -0.003532f,
-0.002579f, -0.002259f, -0.002579f, -0.002495f, -0.001942f, -0.002154f, -0.003191f, -0.003384f, -0.00237f, -0.001986f,
-0.002995f, -0.003856f, -0.003677f, -0.003397f, -0.003417f, -0.002991f, -0.00237f, -0.002724f, -0.003671f, -0.003577f,
-0.002429f, -0.001841f, -0.002307f, -0.002823f, -0.002961f, -0.003169f, -0.003336f, -0.00292f, -0.002277f, -0.002381f,
-0.003211f, -0.00353f, -0.002733f, -0.002012f, -0.002496f, -0.003169f, -0.002685f, -0.001994f, -0.002477f, -0.003096f,
-0.002339f, -0.001215f, -0.001542f, -0.002826f, -0.003269f, -0.002662f, -0.002267f, -0.002616f, -0.003007f, -0.00285f,
-0.002347f, -0.001913f, -0.001734f, -0.002041f, -0.002957f, -0.003725f, -0.003183f, -0.001572f, -0.000633f, -0.001401f,
-0.002987f, -0.003872f, -0.003423f, -0.002095f, -0.001003f, -0.001053f, -0.00196f, -0.002668f, -0.002686f, -0.002191f,
-0.001537f, -0.001339f, -0.00198f, -0.002783f, -0.002773f, -0.001993f, -0.001235f, -0.001062f, -0.00159f, -0.002358f,
-0.002376f, -0.001455f, -0.000948f, -0.001716f, -0.00253f, -0.002141f, -0.001333f, -0.00131f, -0.001781f, -0.001978f,
-0.002021f, -0.002197f, -0.00207f, -0.001246f, -0.000376f, -0.000527f, -0.001676f, -0.002508f, -0.00207f, -0.001076f,
-0.00074f, -0.00094f, -0.000816f, -0.000457f, -0.000625f, -0.001314f, -0.001734f, -0.001471f, -0.001035f, -0.001126f,
-0.001615f, -0.001638f, -0.000889f, -0.000234f, -0.000475f, -0.001089f, -0.00108f, -0.000593f, -0.000537f, -0.000968f,
-0.001107f, -0.000855f, -0.000986f, -0.001709f, -0.002166f, -0.001676f, -0.000698f, -0.000196f, -0.000444f, -0.000896f,
-0.00106f, -0.000978f, -0.000847f, -0.000682f, -0.000407f, -0.000123f, -0.000115f, -0.000429f, -0.000692f, -0.000641f,
-0.000515f, -0.000623f, -0.00085f, -0.000926f, -0.000844f, -0.000684f, -0.000352f, 0.000162f, 0.000471f, 0.000207f,
-0.000259f, -0.000182f, 0.000358f, 0.000556f, 0.000193f, -0.000234f, -0.000528f, -0.000776f, -0.000722f, -0.000185f,
0.000259f, -0.000067f, -0.000837f, -0.000997f, -0.000158f, 0.000959f, 0.001505f, 0.001279f, 0.000485f, -0.000422f,
-0.000595f, 0.000431f, 0.00165f, 0.001467f, -0.000158f, -0.001604f, -0.00159f, -0.0003f, 0.001116f, 0.001479f,
0.000598f, -0.00034f, -0.000083f, 0.001054f, 0.001637f, 0.001082f, 0.000252f, -0.000072f, -0.00018f, -0.00021f,
0.000426f, 0.001334f, 0.000973f, -0.000533f, -0.001005f, 0.000236f, 0.001232f, 0.000725f, -0.000125f, -0.000066f,
0.000495f, 0.000749f, 0.000815f, 0.001113f, 0.001405f, 0.001156f, 0.000521f, 0.000285f, 0.000626f, 0.000749f,
0.000248f, -0.000108f, 0.00032f, 0.000916f, 0.000821f, 0.00026f, 0.000112f, 0.000696f, 0.001465f, 0.001741f,
0.001537f, 0.001367f, 0.001325f, 0.001111f, 0.000741f, 0.000425f, 0.000217f, 0.000272f, 0.000683f, 0.001034f,
0.000868f, 0.000384f, 0.000218f, 0.000726f, 0.001593f, 0.002173f, 0.002126f, 0.00161f, 0.001011f, 0.000603f,
0.000456f, 0.000619f, 0.001043f, 0.001302f, 0.001042f, 0.000625f, 0.000597f, 0.00076f, 0.000638f, 0.000508f,
0.000994f, 0.001844f, 0.002097f, 0.001503f, 0.000925f, 0.001061f, 0.001483f, 0.00151f, 0.001255f, 0.001093f,
0.000832f, 0.000274f, -0.000072f, 0.000241f, 0.000702f, 0.000725f, 0.000787f, 0.00143f, 0.001955f, 0.001638f,
0.001221f, 0.00149f, 0.001706f, 0.001208f, 0.000868f, 0.001308f, 0.001582f, 0.000968f, 0.000218f, 0.000083f,
0.000342f, 0.000693f, 0.001105f, 0.00134f, 0.001252f, 0.00111f, 0.001078f, 0.001071f, 0.001167f, 0.001401f,
0.001422f, 0.001095f, 0.00095f, 0.0013f, 0.001549f, 0.0012f, 0.000744f, 0.000714f, 0.000769f, 0.000544f,
0.000515f, 0.001147f, 0.001863f, 0.001774f, 0.001041f, 0.000699f, 0.001194f, 0.001805f, 0.00178f, 0.001413f,
0.001248f, 0.000961f, 0.000294f, 0.000114f, 0.000967f, 0.00175f, 0.00137f, 0.000484f, 0.000329f, 0.000937f,
0.001493f, 0.001649f, 0.001623f, 0.001449f, 0.001018f, 0.000653f, 0.000803f, 0.00128f, 0.001484f, 0.001193f,
0.000636f, 0.000224f, 0.000361f, 0.00092f, 0.001126f, 0.000685f, 0.000401f, 0.000907f, 0.001557f, 0.001409f,
0.000671f, 0.000329f, 0.000682f, 0.001075f, 0.001033f, 0.00085f, 0.000781f, 0.000581f, 0.000324f, 0.000591f,
0.00128f, 0.001471f, 0.000906f, 0.00036f, 0.000348f, 0.000666f, 0.001056f, 0.001365f, 0.001383f, 0.001123f,
0.000846f, 0.000591f, 0.000261f, 0.000198f, 0.000741f, 0.001259f, 0.000899f, 0.00024f, 0.000583f, 0.001616f,
0.001706f, 0.000663f, 0.000161f, 0.000922f, 0.001593f, 0.001145f, 0.000408f, 0.000366f, 0.000618f, 0.000499f,
0.000347f, 0.000602f, 0.000812f, 0.000592f, 0.000497f, 0.000881f, 0.00103f, 0.000448f, -0.00016f, -0.000109f,
0.000313f, 0.000707f, 0.001062f, 0.001138f, 0.000736f, 0.000399f, 0.000612f, 0.000917f, 0.000804f, 0.000565f,
0.000564f, 0.000673f, 0.000726f, 0.000738f, 0.000712f, 0.00063f, 0.00044f, 0.000081f, -0.000269f, -0.000217f,
0.000386f, 0.001138f, 0.001299f, 0.000485f, -0.000643f, -0.000913f, -0.000136f, 0.000731f, 0.001085f, 0.001131f,
0.000895f, 0.000245f, -0.000269f, -0.000031f, 0.000532f, 0.000627f, 0.000357f, 0.000321f, 0.000565f, 0.000704f,
0.00054f, 0.000176f, -0.000071f, 0.000115f, 0.000577f, 0.000787f, 0.000587f, 0.000225f, -0.000134f, -0.000227f,
0.000242f, 0.000774f, 0.000423f, -0.000532f, -0.000718f, 0.000155f, 0.000893f, 0.000816f, 0.000458f, 0.000185f,
-0.000127f, -0.000162f, 0.000411f, 0.000897f, 0.000475f, -0.000335f, -0.000479f, -0.000025f, 0.000251f, 0.000282f,
0.000464f, 0.000601f, 0.000271f, -0.000277f, -0.000476f, -0.000242f, 0.000155f, 0.000451f, 0.000362f, -0.000111f,
-0.000334f, 0.000145f, 0.000729f, 0.000641f, 0.000088f, -0.000256f, -0.000289f, -0.000268f, -0.000182f, 0.000021f,
0.000077f, -0.000174f, -0.000379f, -0.000177f, 0.000184f, 0.000214f, -0.000103f, -0.000396f, -0.000389f, -0.000061f,
0.000346f, 0.000496f, 0.0003f, -0.000097f, -0.000559f, -0.000852f, -0.000599f, 0.000135f, 0.000589f, 0.000258f,
-0.000265f, -0.000173f, 0.000302f, 0.000413f, 0.000169f, 0.000117f, 0.000223f, 0.00001f, -0.000405f, -0.000449f,
-0.000158f, -0.000069f, -0.000207f, -0.000232f, -0.000289f, -0.000624f, -0.000762f, -0.000242f, 0.000356f, 0.000235f,
-0.000343f, -0.000608f, -0.000461f, -0.000254f, -0.000054f, 0.000157f, 0.000109f, -0.000302f, -0.000636f, -0.000455f,
0.000044f, 0.000295f, 0.000053f, -0.000413f, -0.000694f, -0.000614f, -0.000286f, 0.000079f, 0.000313f, 0.000209f,
-0.000308f, -0.000808f, -0.000769f, -0.000361f, -0.000126f, -0.000159f, -0.000237f, -0.0003f, -0.000343f, -0.000272f,
-0.000155f, -0.000215f, -0.000475f, -0.000668f, -0.000535f, -0.00013f, 0.000128f, -0.000098f, -0.000578f, -0.000789f,
-0.000543f, -0.000081f, 0.000186f, -0.000031f, -0.000488f, -0.000567f, -0.000192f, 0.000013f, -0.000173f, -0.000309f,
-0.000327f, -0.000554f, -0.00069f, -0.000208f, 0.000362f, 0.000083f, -0.000695f, -0.000815f, -0.000248f, -0.000029f,
-0.000418f, -0.000593f, -0.000209f, 0.000036f, -0.000315f, -0.000742f, -0.000714f, -0.000476f, -0.000437f, -0.000516f,
-0.000476f, -0.0004f, -0.000515f, -0.000689f, -0.000524f, -0.000065f, 0.000144f, -0.000074f, -0.000336f, -0.000481f,
-0.000671f, -0.000737f, -0.000391f, 0.000073f, 0.00012f, -0.000226f, -0.000517f, -0.000516f, -0.000366f, -0.000291f,
-0.000255f, -0.000092f, 0.000017f, -0.000262f, -0.000662f, -0.000626f, -0.000326f, -0.000338f, -0.000551f, -0.000458f,
-0.000131f, -0.000022f, -0.000189f, -0.000337f, -0.000369f, -0.000472f, -0.000686f, -0.000729f, -0.000414f, -0.000019f,
0.000028f, -0.00028f, -0.000498f, -0.000366f,
    };

    const float InputEQ_Orangutan[1024] = {
        -0.01516f, -0.037462f, -0.053147f, -0.046768f, -0.020266f, 0.023588f, 0.111411f, 0.29654f, 0.58864f, 0.881062f,
1.0f, 0.854325f, 0.518589f, 0.165304f, -0.070481f, -0.165849f, -0.177236f, -0.162686f, -0.144837f, -0.126748f,
-0.113251f, -0.110055f, -0.115298f, -0.12136f, -0.122689f, -0.11901f, -0.113094f, -0.107434f, -0.102134f, -0.094867f,
-0.083391f, -0.069132f, -0.057265f, -0.051081f, -0.04721f, -0.039653f, -0.028136f, -0.018722f, -0.015758f, -0.016648f,
-0.015745f, -0.011069f, -0.005706f, -0.003755f, -0.006252f, -0.010709f, -0.013695f, -0.013603f, -0.011559f, -0.010194f,
-0.011226f, -0.013875f, -0.015765f, -0.015281f, -0.012975f, -0.01078f, -0.009912f, -0.009743f, -0.00885f, -0.006573f,
-0.003162f, 0.0009f, 0.004971f, 0.008133f, 0.009896f, 0.010874f, 0.011989f, 0.013299f, 0.014406f, 0.015414f,
0.016509f, 0.017259f, 0.017178f, 0.016485f, 0.015827f, 0.015543f, 0.015352f, 0.014615f, 0.012897f, 0.010401f,
0.007814f, 0.005811f, 0.004604f, 0.00381f, 0.002905f, 0.001777f, 0.000662f, -0.000252f, -0.001021f, -0.001819f,
-0.002731f, -0.003618f, -0.004165f, -0.004298f, -0.004376f, -0.004602f, -0.004623f, -0.004113f, -0.00332f, -0.002795f,
-0.002769f, -0.003026f, -0.003316f, -0.003556f, -0.003679f, -0.003679f, -0.003755f, -0.004055f, -0.004341f, -0.004261f,
-0.003847f, -0.003436f, -0.003208f, -0.003095f, -0.003017f, -0.003067f, -0.003495f, -0.004341f, -0.005138f, -0.005287f,
-0.004631f, -0.003594f, -0.002827f, -0.00262f, -0.002704f, -0.002654f, -0.002336f, -0.001954f, -0.00174f, -0.001675f,
-0.001502f, -0.000973f, -0.000252f, 0.000054f, -0.000405f, -0.001133f, -0.001329f, -0.000801f, -0.000054f, 0.000412f,
0.000581f, 0.000657f, 0.000667f, 0.000484f, 0.000054f, -0.000496f, -0.000887f, -0.000872f, -0.000515f, -0.000259f,
-0.000379f, -0.000611f, -0.000615f, -0.000417f, -0.000364f, -0.000703f, -0.001149f, -0.001209f, -0.000839f, -0.000492f,
-0.000694f, -0.00148f, -0.002216f, -0.002198f, -0.00143f, -0.000569f, -0.000161f, -0.000284f, -0.000711f, -0.001113f,
-0.001324f, -0.00142f, -0.001495f, -0.0015f, -0.001294f, -0.000935f, -0.000822f, -0.001211f, -0.001694f, -0.001643f,
-0.00101f, -0.00033f, -0.000151f, -0.000589f, -0.001265f, -0.001658f, -0.00158f, -0.001305f, -0.001168f, -0.001147f,
-0.001005f, -0.00072f, -0.000506f, -0.000502f, -0.000668f, -0.000835f, -0.000771f, -0.000455f, -0.000252f, -0.000515f,
-0.001061f, -0.001295f, -0.000881f, -0.000176f, 0.000183f, 0.000024f, -0.000345f, -0.000651f, -0.000739f, -0.000537f,
-0.000238f, -0.000116f, -0.000164f, -0.000259f, -0.000466f, -0.000853f, -0.001133f, -0.000914f, -0.00025f, 0.000415f,
0.000669f, 0.000294f, -0.000579f, -0.001338f, -0.001381f, -0.000829f, -0.000313f, -0.00016f, -0.000197f, -0.000273f,
-0.000475f, -0.000761f, -0.000857f, -0.000672f, -0.000416f, -0.000201f, -0.000027f, -0.000131f, -0.000717f, -0.00143f,
-0.001686f, -0.001371f, -0.000784f, -0.000226f, 0.000076f, 0.000005f, -0.000311f, -0.000623f, -0.000805f, -0.000895f,
-0.000883f, -0.000711f, -0.000589f, -0.000814f, -0.00117f, -0.001149f, -0.000746f, -0.000362f, -0.000166f, -0.000165f,
-0.000431f, -0.000808f, -0.000915f, -0.00064f, -0.000337f, -0.000388f, -0.000685f, -0.000859f, -0.000868f, -0.000837f,
-0.000664f, -0.000343f, -0.000114f, -0.000096f, -0.000244f, -0.000554f, -0.001009f, -0.001437f, -0.001512f, -0.001087f,
-0.000438f, 0.000038f, 0.00012f, -0.000217f, -0.000729f, -0.000964f, -0.000738f, -0.000356f, -0.000142f, -0.000078f,
-0.000135f, -0.000502f, -0.001152f, -0.001634f, -0.001612f, -0.001163f, -0.000477f, 0.000215f, 0.000529f, 0.000231f,
-0.000463f, -0.001117f, -0.001415f, -0.001293f, -0.000941f, -0.000628f, -0.000532f, -0.000652f, -0.000792f, -0.000763f,
-0.000588f, -0.000392f, -0.00027f, -0.000267f, -0.000331f, -0.000375f, -0.000385f, -0.000427f, -0.000585f, -0.000837f,
-0.000996f, -0.000942f, -0.000791f, -0.000644f, -0.000466f, -0.000293f, -0.000265f, -0.000463f, -0.000775f, -0.000972f,
-0.000964f, -0.000839f, -0.000649f, -0.000367f, -0.000086f, -0.000031f, -0.00026f, -0.000605f, -0.00089f, -0.001008f,
-0.000854f, -0.000467f, -0.000093f, 0.00001f, -0.000256f, -0.000786f, -0.001292f, -0.001449f, -0.001138f, -0.000569f,
-0.000048f, 0.000287f, 0.000345f, -0.000021f, -0.000735f, -0.001355f, -0.001459f, -0.001071f, -0.000556f, -0.00022f,
-0.000151f, -0.000312f, -0.00059f, -0.000774f, -0.000727f, -0.000542f, -0.000363f, -0.000202f, -0.000049f, -0.000025f,
-0.000262f, -0.000676f, -0.001069f, -0.001271f, -0.00111f, -0.000635f, -0.000192f, -0.000001f, 0.0f, -0.000157f,
-0.00052f, -0.00098f, -0.00126f, -0.001187f, -0.000835f, -0.000359f, 0.000084f, 0.000276f, 0.000113f, -0.000244f,
-0.000524f, -0.000609f, -0.000597f, -0.00058f, -0.000484f, -0.000313f, -0.000269f, -0.000479f, -0.000898f, -0.001346f,
-0.001508f, -0.00119f, -0.000532f, 0.000157f, 0.000611f, 0.000649f, 0.000187f, -0.000607f, -0.001256f, -0.001366f,
-0.001047f, -0.000681f, -0.000415f, -0.000233f, -0.000223f, -0.00043f, -0.00066f, -0.000703f, -0.00059f, -0.000436f,
-0.000194f, 0.000172f, 0.000398f, 0.000165f, -0.000448f, -0.001043f, -0.001327f, -0.001237f, -0.000819f, -0.000255f,
0.000147f, 0.000197f, -0.000065f, -0.000486f, -0.000879f, -0.00105f, -0.000922f, -0.000604f, -0.000302f, -0.000132f,
-0.000086f, -0.00017f, -0.000366f, -0.000563f, -0.000684f, -0.000694f, -0.000563f, -0.000298f, 0.000012f, 0.000132f,
-0.000135f, -0.000684f, -0.001199f, -0.001385f, -0.001089f, -0.000412f, 0.00033f, 0.000748f, 0.000595f, -0.00002f,
-0.000721f, -0.001165f, -0.001186f, -0.000894f, -0.000573f, -0.000364f, -0.000234f, -0.000166f, -0.000185f, -0.000324f,
-0.000569f, -0.000739f, -0.000668f, -0.000417f, -0.000102f, 0.000208f, 0.000339f, 0.000082f, -0.000525f, -0.001145f,
-0.0014f, -0.001129f, -0.000449f, 0.000292f, 0.000585f, 0.000141f, -0.000681f, -0.001215f, -0.001223f, -0.000944f,
-0.000598f, -0.000223f, 0.00013f, 0.000315f, 0.000273f, 0.00006f, -0.000296f, -0.000693f, -0.00087f, -0.000725f,
-0.000445f, -0.000241f, -0.000209f, -0.000413f, -0.000825f, -0.001166f, -0.001157f, -0.000848f, -0.000395f, 0.000189f,
0.000726f, 0.000808f, 0.000304f, -0.00046f, -0.001036f, -0.00117f, -0.000962f, -0.000688f, -0.000469f, -0.000322f,
-0.000274f, -0.000271f, -0.000262f, -0.000332f, -0.000501f, -0.000581f, -0.000385f, 0.00001f, 0.000355f, 0.000456f,
0.000167f, -0.000497f, -0.001137f, -0.001342f, -0.001078f, -0.000532f, 0.000046f, 0.000362f, 0.000207f, -0.000333f,
-0.000862f, -0.00104f, -0.000872f, -0.000522f, -0.000143f, 0.000108f, 0.000144f, 0.000006f, -0.000152f, -0.000226f,
-0.000284f, -0.000408f, -0.000511f, -0.000461f, -0.000289f, -0.000157f, -0.00017f, -0.000385f, -0.000818f, -0.001236f,
-0.001281f, -0.000878f, -0.000225f, 0.000375f, 0.000609f, 0.000376f, -0.000133f, -0.000616f, -0.00088f, -0.000922f,
-0.000802f, -0.000577f, -0.000357f, -0.000252f, -0.00027f, -0.000333f, -0.000346f, -0.000294f, -0.000266f, -0.000248f,
-0.000079f, 0.000205f, 0.000313f, 0.000112f, -0.000258f, -0.000681f, -0.001069f, -0.001153f, -0.000764f, -0.00016f,
0.000249f, 0.000233f, -0.00019f, -0.000698f, -0.00092f, -0.00082f, -0.000557f, -0.000249f, -0.000008f, 0.000116f,
0.000125f, 0.000002f, -0.000153f, -0.000225f, -0.000295f, -0.000414f, -0.00047f, -0.000432f, -0.000385f, -0.000363f,
-0.000379f, -0.000514f, -0.000786f, -0.000993f, -0.000846f, -0.000289f, 0.000366f, 0.000647f, 0.000365f, -0.000184f,
-0.000569f, -0.000646f, -0.000538f, -0.000432f, -0.000413f, -0.000456f, -0.000532f, -0.000602f, -0.000536f, -0.000251f,
0.00005f, 0.000042f, -0.000233f, -0.000414f, -0.000311f, -0.000028f, 0.00017f, 0.000072f, -0.000253f, -0.000623f,
-0.000893f, -0.000877f, -0.000516f, -0.000081f, 0.000054f, -0.000214f, -0.000633f, -0.000874f, -0.000795f, -0.000482f,
-0.000197f, -0.000124f, -0.000169f, -0.00017f, -0.000109f, -0.000014f, 0.000078f, 0.000083f, -0.000069f, -0.000354f,
-0.000587f, -0.000594f, -0.000463f, -0.000379f, -0.000411f, -0.00055f, -0.000698f, -0.000666f, -0.000372f, 0.000083f,
0.000447f, 0.000428f, 0.000037f, -0.000382f, -0.000573f, -0.00051f, -0.000338f, -0.000321f, -0.000556f, -0.000827f,
-0.000894f, -0.00072f, -0.00039f, 0.00001f, 0.000307f, 0.000265f, -0.000054f, -0.000272f, -0.000228f, -0.000131f,
-0.000134f, -0.000214f, -0.000356f, -0.000554f, -0.000676f, -0.000565f, -0.000321f, -0.000206f, -0.000283f, -0.000441f,
-0.000555f, -0.000475f, -0.00019f, 0.000096f, 0.00015f, -0.000099f, -0.000441f, -0.000581f, -0.000448f, -0.000121f,
0.000246f, 0.000347f, 0.000005f, -0.000504f, -0.000762f, -0.000687f, -0.000517f, -0.000448f, -0.000468f, -0.00053f,
-0.000604f, -0.000533f, -0.000207f, 0.000158f, 0.000233f, -0.000024f, -0.00036f, -0.000489f, -0.000345f, -0.00011f,
0.000032f, -0.000004f, -0.000271f, -0.000676f, -0.000929f, -0.000816f, -0.000369f, 0.000169f, 0.000471f, 0.000334f,
-0.000122f, -0.000493f, -0.00049f, -0.000249f, -0.000066f, -0.00001f, -0.000049f, -0.000195f, -0.000381f, -0.00049f,
-0.000501f, -0.000512f, -0.000639f, -0.00079f, -0.000737f, -0.000475f, -0.000154f, 0.000148f, 0.000266f, 0.000036f,
-0.000391f, -0.000625f, -0.00044f, -0.000006f, 0.000348f, 0.000415f, 0.000128f, -0.000396f, -0.0008f, -0.000795f,
-0.000527f, -0.000363f, -0.000387f, -0.000379f, -0.000228f, -0.000064f, 0.00002f, 0.000068f, 0.000037f, -0.000169f,
-0.000417f, -0.00046f, -0.000296f, -0.000098f, 0.000004f, -0.00014f, -0.000602f, -0.001086f, -0.001142f, -0.000664f,
0.000045f, 0.00054f, 0.000559f, 0.00019f, -0.000238f, -0.000447f, -0.000429f, -0.00033f, -0.000215f, -0.00012f,
-0.000119f, -0.000203f, -0.000306f, -0.000386f, -0.000435f, -0.000475f, -0.000516f, -0.000553f, -0.000542f, -0.000356f,
0.000032f, 0.000401f, 0.000425f, -0.000065f, -0.000783f, -0.001117f, -0.00076f, 0.000002f, 0.00062f, 0.000704f,
0.000254f, -0.000363f, -0.000763f, -0.000825f, -0.000666f, -0.000494f, -0.000404f, -0.000353f, -0.000295f, -0.000175f,
0.000007f, 0.000088f, -0.000028f, -0.000189f, -0.000288f, -0.00034f, -0.000271f, -0.000042f, 0.00017f, 0.0001f,
-0.000341f, -0.000853f, -0.000976f, -0.000638f, -0.000151f, 0.000207f, 0.000329f, 0.000218f, -0.000046f, -0.000313f,
-0.000394f, -0.000223f, 0.000042f, 0.000106f, -0.000192f, -0.000572f, -0.00058f, -0.000284f, -0.000159f, -0.000351f,
-0.00059f, -0.000654f, -0.000554f, -0.000375f, -0.000169f, 0.000021f, 0.000112f, 0.000013f, -0.000236f, -0.000444f,
-0.000415f, -0.000108f, 0.000266f, 0.000361f, 0.00004f, -0.000467f, -0.000795f, -0.000764f, -0.000467f, -0.000161f,
-0.000054f, -0.000165f, -0.00033f, -0.000324f, -0.000105f, 0.00012f, 0.000146f, -0.000035f, -0.000282f, -0.000451f,
-0.000445f, -0.000238f, 0.000013f, 0.000053f, -0.000196f, -0.000587f, -0.000846f, -0.000745f, -0.000377f, -0.000068f,
0.000017f, -0.000039f, -0.00012f, -0.000144f, -0.000099f, -0.000052f, -0.000044f, -0.000094f, -0.000204f, -0.000293f,
-0.000276f, -0.000156f, -0.000035f, -0.000066f, -0.000234f, -0.000402f, -0.000522f, -0.00057f, -0.000488f, -0.000269f,
-0.000031f, 0.00006f, 0.000007f, -0.000044f, -0.000067f, -0.000117f, -0.000132f, -0.000095f, -0.000158f, -0.000355f,
-0.000469f, -0.00035f, -0.000151f, -0.000139f, -0.000325f, -0.000525f, -0.000624f, -0.000532f, -0.00021f, 0.000129f,
0.000217f, 0.000079f, -0.000129f, -0.000362f, -0.000551f, -0.000561f, -0.000401f, -0.000215f, -0.000111f, -0.000107f,
-0.000147f, -0.000136f, -0.000097f, -0.000138f, -0.000223f, -0.00022f, -0.000088f, 0.000093f, 0.000199f, 0.00015f,
-0.000036f, -0.000253f, -0.000424f, -0.000581f, -0.000729f, -0.000743f, -0.000528f, -0.000165f, 0.000135f, 0.000158f,
-0.000153f, -0.000575f, -0.000711f, -0.000382f, 0.000121f, 0.00036f, 0.000232f, 0.0f, -0.000084f, -0.00006f,
-0.000134f, -0.000329f, -0.000473f, -0.000471f, -0.000326f, -0.000035f, 0.000239f, 0.000234f, -0.000072f, -0.000497f,
-0.000831f, -0.000842f, -0.000469f, 0.000017f, 0.000288f, 0.000263f, 0.000069f, -0.000168f, -0.000406f, -0.000584f,
-0.000587f, -0.000376f, -0.00008f, 0.000116f, 0.000157f, 0.00004f, -0.000272f, -0.000617f, -0.000724f, -0.000582f,
-0.000354f, -0.000123f, 0.000102f, 0.000322f, 0.000424f, 0.000251f, -0.000158f, -0.000561f, -0.000687f, -0.000465f,
-0.000117f, 0.000148f, 0.000271f, 0.000178f,
    };

    //R5.00 SupaLead
    const float InputEQ_SupaLead[1024] = {
0.0f, 0.0f, 0.042778f, 0.289876f, 0.782779f, 1.0f, 0.440014f, -0.325395f, -0.507862f, -0.3383f,
-0.202413f, -0.083216f, -0.080287f, -0.149268f, -0.154261f, -0.166921f, -0.146081f, -0.095822f, -0.092216f, -0.076277f,
-0.077124f, -0.088836f, -0.068954f, -0.06549f, -0.049905f, -0.035838f, -0.03967f, -0.027043f, -0.029074f, -0.02448f,
-0.015725f, -0.023518f, -0.020667f, -0.027792f, -0.027121f, -0.016137f, -0.013999f, -0.002168f, -0.002588f, -0.0042f,
-0.001735f, -0.004731f, 0.005962f, 0.008894f, 0.009694f, 0.011006f, 0.005746f, 0.010807f, 0.010523f, 0.013705f,
0.017929f, 0.012776f, 0.012739f, 0.008499f, 0.011526f, 0.016459f, 0.014099f, 0.014563f, 0.007945f, 0.007482f,
0.009503f, 0.009492f, 0.013622f, 0.008484f, 0.005402f, 0.002866f, 0.002681f, 0.008664f, 0.00729f, 0.007505f,
0.004156f, 0.001254f, 0.003593f, 0.003167f, 0.007361f, 0.005729f, 0.002689f, 0.002593f, 0.001194f, 0.005685f,
0.005406f, 0.004738f, 0.004184f, 0.001611f, 0.003772f, 0.002858f, 0.004741f, 0.004283f, 0.000555f, 0.00139f,
0.000921f, 0.004086f, 0.003611f, 0.001168f, 0.00153f, -0.000701f, 0.001321f, 0.001597f, 0.002507f, 0.003551f,
0.00045f, 0.001497f, 0.001457f, 0.003052f, 0.003523f, 0.001546f, 0.002852f, 0.001367f, 0.002901f, 0.003961f,
0.003492f, 0.004508f, 0.002061f, 0.00304f, 0.003476f, 0.003566f, 0.004013f, 0.002117f, 0.003389f, 0.002164f,
0.002372f, 0.004049f, 0.004165f, 0.005251f, 0.002267f, 0.001944f, 0.002526f, 0.002506f, 0.004006f, 0.002627f,
0.00371f, 0.002946f, 0.002175f, 0.003565f, 0.002516f, 0.00319f, 0.00175f, 0.001629f, 0.002717f, 0.00236f,
0.004024f, 0.003057f, 0.003191f, 0.002818f, 0.001588f, 0.002691f, 0.002729f, 0.004269f, 0.00312f, 0.002174f,
0.003263f, 0.002426f, 0.003328f, 0.002693f, 0.003198f, 0.003744f, 0.002505f, 0.003127f, 0.002158f, 0.00295f,
0.003038f, 0.002321f, 0.003453f, 0.00291f, 0.003595f, 0.003089f, 0.003209f, 0.003567f, 0.002099f, 0.003023f,
0.002669f, 0.00343f, 0.003799f, 0.002687f, 0.003459f, 0.002298f, 0.002371f, 0.002235f, 0.001968f, 0.002749f,
0.001963f, 0.003101f, 0.003309f, 0.003293f, 0.002749f, 0.001546f, 0.003055f, 0.002643f, 0.002439f, 0.001941f,
0.001405f, 0.002802f, 0.002342f, 0.002688f, 0.002006f, 0.001367f, 0.001615f, 0.001012f, 0.002536f, 0.002193f,
0.001726f, 0.001941f, 0.001586f, 0.001938f, 0.00049f, 0.000694f, 0.001036f, 0.001289f, 0.002112f, 0.001079f,
0.001649f, 0.001451f, 0.001555f, 0.001628f, 0.000226f, 0.00088f, 0.000647f, 0.00119f, 0.001507f, 0.000928f,
0.00146f, 0.000543f, 0.000855f, 0.00092f, 0.000915f, 0.001203f, 0.000415f, 0.001074f, 0.000353f, 0.000183f,
0.000226f, -0.000431f, 0.00039f, -0.000199f, 0.00025f, 0.000469f, 0.000216f, 0.000605f, -0.000457f, -0.000176f,
-0.000329f, 0.000109f, 0.000775f, 0.00006f, 0.000472f, -0.000283f, -0.000124f, 0.00009f, -0.000379f, 0.000064f,
-0.000503f, 0.000287f, 0.000247f, -0.000466f, -0.000666f, -0.000927f, 0.000539f, 0.000182f, -0.000268f, -0.00048f,
-0.001115f, -0.000357f, -0.000701f, -0.000346f, -0.000799f, -0.001532f, -0.000911f, -0.000895f, 0.000263f, -0.000058f,
-0.000751f, -0.000635f, -0.000659f, 0.000192f, -0.000566f, -0.000682f, -0.000646f, -0.000979f, -0.000777f, -0.001628f,
-0.000912f, -0.000375f, 0.000043f, 0.000201f, -0.001119f, -0.001237f, -0.00183f, -0.001656f, -0.001334f, -0.001445f,
-0.000614f, -0.000608f, 0.00001f, -0.000987f, -0.002217f, -0.001489f, -0.001019f, -0.000196f, -0.001042f, -0.001481f,
-0.001078f, -0.001489f, -0.001473f, -0.001845f, -0.000827f, -0.000535f, -0.000965f, -0.000689f, -0.001429f, -0.001254f,
-0.001379f, -0.001069f, -0.000945f, -0.002f, -0.001787f, -0.001901f, -0.001391f, -0.001595f, -0.002218f, -0.001509f,
-0.00147f, -0.000706f, -0.001135f, -0.001689f, -0.001088f, -0.001277f, -0.000979f, -0.001388f, -0.001348f, -0.001477f,
-0.001773f, -0.000754f, -0.000817f, -0.000875f, -0.001746f, -0.002133f, -0.001238f, -0.001417f, -0.001247f, -0.001792f,
-0.001777f, -0.001449f, -0.001744f, -0.001103f, -0.001204f, -0.000914f, -0.000891f, -0.000863f, -0.000412f, -0.00116f,
-0.001292f, -0.001743f, -0.001443f, -0.000945f, -0.001321f, -0.000738f, -0.001262f, -0.00135f, -0.000829f, -0.000645f,
-0.000545f, -0.001212f, -0.000712f, -0.000768f, -0.001241f, -0.001458f, -0.001561f, -0.000478f, -0.000535f, -0.000518f,
-0.00098f, -0.001966f, -0.001469f, -0.001208f, -0.000802f, -0.001026f, -0.000836f, -0.000653f, -0.001569f, -0.001125f,
-0.001112f, -0.000797f, -0.000277f, -0.000407f, -0.000235f, -0.000763f, -0.000332f, -0.000463f, -0.001016f, -0.001039f,
-0.001441f, -0.000567f, -0.000609f, -0.000893f, -0.00092f, -0.00133f, -0.000723f, -0.000727f, -0.000284f, -0.000408f,
-0.001128f, -0.000887f, -0.001024f, -0.000578f, -0.000612f, -0.000692f, -0.001096f, -0.001932f, -0.000885f, -0.000179f,
0.000236f, -0.000064f, -0.001081f, -0.001272f, -0.001265f, -0.000274f, -0.000224f, -0.000532f, -0.00045f, -0.001031f,
-0.000963f, -0.000972f, -0.000093f, 0.000423f, 0.000014f, -0.00019f, -0.001471f, -0.00168f, -0.001176f, -0.000163f,
0.000732f, -0.000192f, -0.000623f, -0.001053f, -0.001076f, -0.000859f, -0.000884f, -0.000341f, -0.000504f, -0.000224f,
-0.000346f, -0.000603f, -0.000356f, -0.000754f, -0.000337f, -0.000269f, -0.000152f, -0.000002f, -0.000718f, -0.001324f,
-0.001897f, -0.000805f, 0.000158f, 0.000241f, 0.000251f, -0.000663f, -0.000791f, -0.001055f, -0.000962f, -0.000391f,
-0.000411f, -0.000008f, -0.000206f, -0.00028f, -0.000698f, -0.000983f, -0.000306f, -0.000218f, 0.000292f, 0.000087f,
-0.000444f, -0.000606f, -0.000915f, -0.000431f, -0.000446f, -0.000201f, -0.000137f, -0.000501f, -0.000488f, -0.000796f,
-0.000063f, 0.000174f, -0.000201f, -0.000355f, -0.000438f, 0.000181f, -0.000599f, -0.001214f, -0.000835f, -0.000277f,
0.000556f, 0.000202f, -0.00005f, -0.000551f, -0.000946f, -0.000593f, -0.000445f, 0.000044f, -0.000415f, -0.000586f,
-0.000298f, -0.000216f, 0.000515f, 0.000317f, -0.000157f, -0.000728f, -0.000611f, 0.000181f, -0.000069f, -0.000005f,
0.000061f, 0.000219f, -0.000094f, -0.000816f, -0.000583f, -0.000598f, -0.000153f, -0.000029f, -0.000239f, -0.000199f,
-0.000424f, 0.000314f, 0.000104f, -0.000557f, -0.000543f, -0.000506f, -0.000052f, -0.000275f, -0.000226f, -0.000365f,
-0.000647f, -0.000342f, -0.000226f, 0.000687f, 0.000631f, -0.00012f, -0.00042f, -0.000551f, 0.000109f, 0.000087f,
0.000266f, 0.000419f, 0.000009f, -0.000175f, -0.000518f, 0.000122f, 0.000279f, -0.000028f, 0.000045f, -0.000275f,
-0.000339f, -0.000428f, 0.000363f, 0.000627f, -0.000199f, -0.000465f, -0.000527f, 0.000268f, 0.000256f, -0.000333f,
-0.000348f, -0.00038f, 0.000242f, 0.000183f, 0.000187f, 0.000328f, 0.00001f, 0.000005f, -0.000206f, 0.000343f,
0.000336f, -0.000214f, -0.000271f, -0.000385f, 0.000265f, 0.000502f, 0.000662f, 0.000446f, -0.000279f, -0.000218f,
-0.000375f, 0.000234f, 0.000619f, 0.000249f, 0.000156f, -0.000072f, 0.000257f, 0.000022f, 0.000004f, 0.000341f,
0.000248f, 0.000651f, 0.00034f, 0.00009f, 0.000107f, 0.000393f, 0.000712f, -0.000217f, -0.000483f, -0.000151f,
0.000509f, 0.000978f, 0.000665f, 0.000703f, 0.000249f, 0.000064f, 0.000126f, 0.000119f, 0.000159f, -0.000096f,
0.000672f, 0.000944f, 0.000694f, 0.000512f, 0.000132f, 0.000563f, 0.000502f, 0.000408f, 0.000191f, -0.000036f,
0.000475f, 0.000319f, 0.000462f, 0.000644f, 0.000614f, 0.000488f, 0.000167f, 0.000508f, 0.000161f, 0.000031f,
0.000451f, 0.000824f, 0.001187f, 0.000512f, 0.00037f, 0.000617f, 0.000631f, 0.000448f, 0.000077f, 0.000508f,
0.000503f, 0.000593f, 0.000944f, 0.001055f, 0.001065f, 0.000302f, 0.000231f, 0.000416f, 0.000606f, 0.000722f,
0.00031f, 0.00061f, 0.000381f, 0.000248f, 0.000534f, 0.000668f, 0.001186f, 0.000966f, 0.000912f, 0.000669f,
0.000159f, 0.000218f, 0.000271f, 0.000882f, 0.000997f, 0.000933f, 0.000964f, 0.000886f, 0.001275f, 0.000859f,
0.000459f, 0.000205f, 0.000203f, 0.000662f, 0.000553f, 0.000778f, 0.000829f, 0.001012f, 0.001186f, 0.000891f,
0.001007f, 0.000615f, 0.000601f, 0.000664f, 0.000399f, 0.000568f, 0.000714f, 0.001342f, 0.001172f, 0.000608f,
0.000453f, 0.000175f, 0.000499f, 0.000645f, 0.000882f, 0.000971f, 0.000867f, 0.00107f, 0.000907f, 0.001073f,
0.000905f, 0.000753f, 0.000755f, 0.00043f, 0.000627f, 0.000402f, 0.000425f, 0.000659f, 0.00082f, 0.001282f,
0.001047f, 0.001005f, 0.000853f, 0.000671f, 0.000605f, 0.000338f, 0.000786f, 0.000735f, 0.000522f, 0.00052f,
0.000677f, 0.001388f, 0.001558f, 0.001453f, 0.000789f, 0.000294f, 0.000257f, 0.00013f, 0.00075f, 0.001072f,
0.001253f, 0.001059f, 0.000625f, 0.000852f, 0.000677f, 0.000727f, 0.000639f, 0.000727f, 0.001088f, 0.00064f,
0.000615f, 0.000564f, 0.000619f, 0.000699f, 0.000579f, 0.000963f, 0.000825f, 0.000865f, 0.001009f, 0.000985f,
0.000773f, 0.000072f, 0.00008f, -0.000048f, -0.000087f, 0.000288f, 0.00078f, 0.001454f, 0.001194f, 0.00109f,
0.000907f, 0.000411f, 0.000296f, 0.000237f, 0.000883f, 0.001079f, 0.000873f, 0.000599f, 0.000256f, 0.000597f,
0.000634f, 0.000994f, 0.001133f, 0.000744f, 0.000644f, 0.00024f, 0.000318f, 0.000315f, 0.000299f, 0.000551f,
0.000541f, 0.000613f, 0.000262f, 0.000396f, 0.000636f, 0.000536f, 0.000473f, 0.0f, 0.00034f, 0.000839f,
0.000898f, 0.000483f, -0.000238f, -0.000089f, 0.000036f, 0.00034f, 0.000591f, 0.000503f, 0.000491f, 0.000028f,
-0.000044f, -0.000034f, 0.00028f, 0.00063f, 0.000228f, 0.000129f, -0.000028f, 0.000067f, 0.000107f, 0.00026f,
0.000998f, 0.000874f, 0.000585f, 0.000219f, 0.000046f, 0.000256f, 0.000109f, 0.000196f, -0.000046f, -0.000135f,
-0.000063f, -0.000073f, 0.000234f, 0.000121f, 0.000192f, 0.000142f, 0.000264f, 0.000597f, 0.00029f, 0.000311f,
0.000347f, 0.000304f, -0.000204f, -0.000609f, -0.000022f, 0.00005f, 0.00012f, 0.00029f, 0.000349f, 0.000197f,
-0.000325f, -0.000021f, 0.000285f, 0.000318f, -0.00007f, -0.00053f, -0.000318f, -0.000503f, -0.000425f, -0.000283f,
-0.000028f, 0.000444f, 0.000225f, 0.000242f, 0.000152f, 0.000249f, 0.000247f, -0.000358f, -0.000507f, -0.000772f,
-0.000602f, -0.000232f, -0.000186f, -0.000127f, -0.000345f, -0.000178f, -0.000039f, 0.000178f, 0.000187f, -0.000336f,
-0.000533f, -0.000593f, -0.000133f, -0.000242f, -0.000862f, -0.000793f, -0.000535f, 0.000021f, -0.000108f, -0.000361f,
-0.000096f, -0.000058f, -0.000122f, -0.000547f, -0.000413f, -0.000256f, -0.000475f, -0.000289f, -0.000172f, -0.000073f,
-0.000538f, -0.000723f, -0.000511f, -0.000744f, -0.000625f, -0.000436f, -0.000017f, -0.000028f, -0.000531f, -0.0007f,
-0.00083f, -0.000468f, -0.000347f, -0.000104f, 0.000208f, -0.000303f, -0.000645f, -0.000864f, -0.000606f, -0.000488f,
-0.000744f, -0.000593f, -0.000595f, -0.000321f, -0.000306f, -0.000447f, -0.000456f, -0.000615f, -0.000347f, -0.000427f,
-0.000429f, -0.000432f, -0.00065f, -0.00061f, -0.000895f, -0.000673f, -0.000314f, -0.000223f, -0.000356f, -0.000652f,
-0.000294f, -0.000403f, -0.000737f, -0.00083f, -0.000792f, -0.000507f, -0.000703f, -0.000722f, -0.000691f, -0.000549f,
-0.00049f, -0.0008f, -0.000421f, -0.000259f, -0.000371f, -0.000602f, -0.000781f, -0.000566f, -0.000762f, -0.000594f,
-0.000612f, -0.000861f, -0.000758f, -0.000762f, -0.000395f, -0.000504f, -0.000716f, -0.000684f, -0.000623f, -0.000249f,
-0.000498f, -0.000583f, -0.000511f, -0.000594f, -0.000559f, -0.00068f, -0.000325f, -0.000353f, -0.000704f, -0.000808f,
-0.00078f, -0.00064f, -0.000974f, -0.000839f, -0.000559f, -0.000465f, -0.000282f, -0.000531f, -0.000586f, -0.000758f,
-0.000724f, -0.000438f, -0.000355f, -0.000234f, -0.000596f, -0.00065f, -0.000634f, -0.000836f, -0.00078f, -0.00068f,
-0.000331f, -0.000563f, -0.000758f, -0.000587f, -0.000587f, -0.000486f, -0.000829f, -0.000762f, -0.000482f, -0.000466f,
-0.000357f, -0.000404f, -0.000247f, -0.000576f, -0.000756f, -0.000555f, -0.000798f, -0.000852f, -0.000789f, -0.000385f,
-0.000359f, -0.000538f, -0.000242f, -0.000378f, -0.000386f, -0.000419f, -0.000415f, -0.000461f, -0.000858f, -0.000727f,
-0.000625f, -0.000504f, -0.000539f, -0.000613f,
};

    const float InputEQ_AC30c[1024] = {
        0.000761f, 0.007915f, 0.012733f, 0.015492f, 0.019184f, 0.022319f, 0.019355f, 0.008882f, -0.005047f, -0.020828f,
-0.041036f, -0.064367f, -0.084877f, -0.102365f, -0.123176f, -0.146714f, -0.163046f, -0.163481f, -0.12582f, 0.017918f,
0.338338f, 0.76199f, 1.0f, 0.754968f, 0.075637f, -0.571797f, -0.707773f, -0.322545f, 0.124931f, 0.208112f,
-0.044775f, -0.267417f, -0.21102f, 0.017202f, 0.151065f, 0.088279f, -0.041917f, -0.07645f, -0.000165f, 0.077752f,
0.071826f, 0.004137f, -0.045191f, -0.034601f, 0.005998f, 0.024096f, 0.005534f, -0.019424f, -0.01988f, 0.000563f,
0.015311f, 0.010327f, -0.002723f, -0.006316f, 0.001246f, 0.008423f, 0.007577f, 0.002219f, -0.000881f, -0.000329f,
0.000602f, -0.000544f, -0.003029f, -0.004502f, -0.003375f, -0.00044f, 0.001142f, -0.001442f, -0.007119f, -0.011261f,
-0.010594f, -0.006808f, -0.004084f, -0.003988f, -0.004554f, -0.003941f, -0.002755f, -0.00223f, -0.00206f, -0.001326f,
-0.000371f, -0.000211f, -0.000607f, -0.000242f, 0.001064f, 0.00168f, 0.000241f, -0.002598f, -0.004999f, -0.005692f,
-0.004439f, -0.001864f, 0.000388f, 0.00031f, -0.002408f, -0.005338f, -0.005525f, -0.002771f, 0.000249f, 0.001174f,
0.000206f, -0.001075f, -0.0019f, -0.00244f, -0.002711f, -0.00257f, -0.00244f, -0.002896f, -0.00352f, -0.003196f,
-0.001796f, -0.000713f, -0.001217f, -0.002875f, -0.004146f, -0.004039f, -0.002596f, -0.000381f, 0.00156f, 0.001688f,
-0.000761f, -0.004281f, -0.006003f, -0.004681f, -0.002075f, -0.000818f, -0.001527f, -0.002705f, -0.002922f, -0.002091f,
-0.000839f, 0.000243f, 0.000554f, -0.000212f, -0.001249f, -0.001064f, 0.000627f, 0.002137f, 0.001648f, -0.000631f,
-0.002864f, -0.003716f, -0.003244f, -0.002004f, -0.000464f, 0.00053f, -0.000077f, -0.002131f, -0.003751f, -0.003207f,
-0.001014f, 0.000727f, 0.000879f, 0.000215f, -0.000121f, 0.000027f, 0.000272f, 0.000466f, 0.000455f, -0.000164f,
-0.001243f, -0.001592f, -0.000247f, 0.001932f, 0.00282f, 0.001434f, -0.000862f, -0.001898f, -0.000939f, 0.00105f,
0.002774f, 0.003431f, 0.002635f, 0.000674f, -0.001095f, -0.001188f, 0.000267f, 0.001504f, 0.001223f, 0.000036f,
-0.000583f, -0.000109f, 0.000815f, 0.001439f, 0.001441f, 0.000706f, -0.000542f, -0.001366f, -0.000744f, 0.001065f,
0.002421f, 0.001994f, 0.00014f, -0.001682f, -0.002382f, -0.001768f, -0.000188f, 0.001568f, 0.002271f, 0.001189f,
-0.000769f, -0.001684f, -0.000798f, 0.000601f, 0.000851f, -0.000109f, -0.00097f, -0.00078f, 0.000216f, 0.001188f,
0.001423f, 0.000512f, -0.001296f, -0.002718f, -0.002214f, 0.000253f, 0.002677f, 0.002885f, 0.000794f, -0.001686f,
-0.002714f, -0.001907f, -0.000009f, 0.001839f, 0.002463f, 0.001305f, -0.000776f, -0.001939f, -0.001208f, 0.000358f,
0.000882f, -0.000079f, -0.001127f, -0.00093f, 0.00023f, 0.001168f, 0.001323f, 0.000895f, 0.000026f, -0.001183f,
-0.001972f, -0.001303f, 0.000686f, 0.002348f, 0.002146f, 0.000267f, -0.001709f, -0.002392f, -0.001528f, 0.000179f,
0.001623f, 0.001874f, 0.00087f, -0.000393f, -0.000806f, -0.000371f, -0.000063f, -0.000417f, -0.000827f, -0.000477f,
0.000538f, 0.001416f, 0.001615f, 0.001121f, 0.000011f, -0.001524f, -0.002614f, -0.002024f, 0.000369f, 0.002839f,
0.003276f, 0.001298f, -0.001457f, -0.002965f, -0.002372f, -0.000269f, 0.001896f, 0.002644f, 0.001483f, -0.000474f,
-0.001373f, -0.000585f, 0.000517f, 0.000252f, -0.001158f, -0.001795f, -0.00049f, 0.00168f, 0.002685f, 0.001739f,
-0.00023f, -0.001814f, -0.002191f, -0.001274f, 0.000439f, 0.001969f, 0.002346f, 0.001352f, -0.000316f, -0.001704f,
-0.002219f, -0.001639f, -0.000083f, 0.001678f, 0.002361f, 0.001364f, -0.000319f, -0.001016f, -0.000359f, 0.000294f,
-0.000291f, -0.0015f, -0.001601f, 0.000047f, 0.002176f, 0.003001f, 0.00185f, -0.000583f, -0.002874f, -0.003532f,
-0.001821f, 0.001349f, 0.003672f, 0.003316f, 0.000696f, -0.001982f, -0.002891f, -0.001949f, -0.000226f, 0.001239f,
0.001861f, 0.001461f, 0.000432f, -0.000371f, -0.000465f, -0.000348f, -0.000752f, -0.00142f, -0.001252f, 0.000216f,
0.001989f, 0.002591f, 0.001565f, -0.000292f, -0.00186f, -0.002423f, -0.001705f, 0.000068f, 0.00193f, 0.002611f,
0.001661f, -0.000095f, -0.00147f, -0.001966f, -0.001686f, -0.000691f, 0.000863f, 0.002135f, 0.002067f, 0.000719f,
-0.000573f, -0.00082f, -0.000567f, -0.000872f, -0.00155f, -0.001261f, 0.000558f, 0.002627f, 0.00313f, 0.001622f,
-0.000812f, -0.002754f, -0.00323f, -0.001848f, 0.000845f, 0.003194f, 0.003455f, 0.001402f, -0.001373f, -0.002932f,
-0.002545f, -0.000837f, 0.001061f, 0.002181f, 0.002021f, 0.000867f, -0.000257f, -0.000554f, -0.000414f, -0.000809f,
-0.001677f, -0.001657f, 0.000109f, 0.002482f, 0.003323f, 0.001817f, -0.00076f, -0.002535f, -0.002696f, -0.001564f,
0.000205f, 0.001905f, 0.002691f, 0.002012f, 0.000247f, -0.001491f, -0.002289f, -0.001952f, -0.000731f, 0.000932f,
0.00227f, 0.002374f, 0.001079f, -0.000567f, -0.001301f, -0.00107f, -0.000844f, -0.001031f, -0.00083f, 0.000481f,
0.002235f, 0.002925f, 0.001796f, -0.000537f, -0.002759f, -0.003621f, -0.00237f, 0.000664f, 0.003681f, 0.004368f,
0.001975f, -0.001658f, -0.003687f, -0.00294f, -0.000667f, 0.001222f, 0.001974f, 0.0019f, 0.001351f, 0.000459f,
-0.0005f, -0.0012f, -0.001632f, -0.00183f, -0.001356f, 0.000257f, 0.002407f, 0.003457f, 0.002343f, -0.000199f,
-0.002372f, -0.002986f, -0.002071f, -0.000263f, 0.001692f, 0.002887f, 0.002531f, 0.000714f, -0.001413f, -0.002564f,
-0.002286f, -0.000968f, 0.000706f, 0.002049f, 0.002425f, 0.001582f, 0.000028f, -0.001249f, -0.001657f, -0.001428f,
-0.001003f, -0.000324f, 0.00085f, 0.002104f, 0.002445f, 0.001372f, -0.000519f, -0.00213f, -0.00269f, -0.001899f,
0.000134f, 0.002542f, 0.003701f, 0.002447f, -0.000484f, -0.00283f, -0.002964f, -0.001339f, 0.000415f, 0.001344f,
0.001611f, 0.001529f, 0.001023f, 0.0001f, -0.000866f, -0.001543f, -0.001848f, -0.001529f, -0.00015f, 0.002018f,
0.003498f, 0.002795f, 0.00014f, -0.002489f, -0.003288f, -0.002163f, -0.000238f, 0.001517f, 0.002627f, 0.002631f,
0.001218f, -0.001008f, -0.002603f, -0.002539f, -0.001102f, 0.000643f, 0.001891f, 0.00233f, 0.001815f, 0.000439f,
-0.001132f, -0.001961f, -0.001688f, -0.000827f, -0.000026f, 0.000693f, 0.001586f, 0.002275f, 0.001851f, 0.000097f,
-0.001925f, -0.002812f, -0.002029f, -0.000074f, 0.002012f, 0.003037f, 0.002204f, -0.00007f, -0.002107f, -0.002408f,
-0.001148f, 0.000218f, 0.000805f, 0.001083f, 0.001586f, 0.001718f, 0.000646f, -0.001149f, -0.002195f, -0.001805f,
-0.000672f, 0.000357f, 0.001224f, 0.002004f, 0.002113f, 0.000958f, -0.000934f, -0.002192f, -0.002044f, -0.000925f,
0.000378f, 0.001549f, 0.002346f, 0.002063f, 0.000263f, -0.002054f, -0.002959f, -0.001662f, 0.000558f, 0.001906f,
0.001946f, 0.0014f, 0.000711f, -0.000248f, -0.001284f, -0.001737f, -0.001356f, -0.000557f, 0.000356f, 0.00144f,
0.002326f, 0.002016f, 0.00015f, -0.001994f, -0.002591f, -0.001288f, 0.000529f, 0.001514f, 0.00165f, 0.001434f,
0.00072f, -0.000736f, -0.002097f, -0.00201f, -0.000386f, 0.001277f, 0.001668f, 0.00104f, 0.000426f, 0.000121f,
-0.000309f, -0.000904f, -0.001099f, -0.000645f, 0.00005f, 0.000689f, 0.001379f, 0.001818f, 0.001131f, -0.000724f,
-0.002174f, -0.001726f, -0.000001f, 0.001057f, 0.000794f, 0.00042f, 0.0008f, 0.001022f, -0.000022f, -0.001579f,
-0.001837f, -0.000425f, 0.001147f, 0.001599f, 0.001231f, 0.00081f, 0.000217f, -0.0009f, -0.001865f, -0.001556f,
-0.000108f, 0.001068f, 0.001164f, 0.000866f, 0.000894f, 0.000701f, -0.000447f, -0.00178f, -0.001691f, 0.000006f,
0.001637f, 0.00178f, 0.000813f, -0.000119f, -0.000697f, -0.001137f, -0.001152f, -0.000342f, 0.000745f, 0.001082f,
0.000675f, 0.000501f, 0.000753f, 0.000354f, -0.001108f, -0.002102f, -0.001041f, 0.00124f, 0.002294f, 0.001194f,
-0.000468f, -0.000924f, -0.000359f, -0.000015f, -0.000175f, -0.00012f, 0.000376f, 0.000678f, 0.000443f, 0.000108f,
-0.00002f, -0.000268f, -0.000703f, -0.000628f, 0.000304f, 0.001164f, 0.000882f, -0.000098f, -0.000359f, 0.00037f,
0.000721f, -0.000244f, -0.001463f, -0.001244f, 0.000361f, 0.001623f, 0.001404f, 0.000318f, -0.000508f, -0.000802f,
-0.000799f, -0.000387f, 0.000539f, 0.001328f, 0.001113f, 0.00008f, -0.000646f, -0.000526f, -0.00024f, -0.000406f,
-0.000496f, 0.00021f, 0.001204f, 0.001299f, 0.000362f, -0.000533f, -0.000692f, -0.000574f, -0.000681f, -0.000564f,
0.00037f, 0.001595f, 0.001879f, 0.000834f, -0.000669f, -0.001596f, -0.001589f, -0.000697f, 0.000815f, 0.002105f,
0.002014f, 0.000344f, -0.001523f, -0.001935f, -0.000797f, 0.000453f, 0.00072f, 0.000423f, 0.000488f, 0.000898f,
0.0009f, 0.000238f, -0.000575f, -0.001031f, -0.001024f, -0.000551f, 0.000339f, 0.0012f, 0.001344f, 0.000624f,
-0.000301f, -0.000754f, -0.000764f, -0.000687f, -0.000404f, 0.000524f, 0.001832f, 0.00229f, 0.000992f, -0.001288f,
-0.002623f, -0.001916f, 0.000039f, 0.001556f, 0.001693f, 0.000807f, -0.000111f, -0.000355f, -0.000025f, 0.000148f,
-0.000374f, -0.001179f, -0.001159f, 0.000213f, 0.002003f, 0.002569f, 0.001265f, -0.000878f, -0.002221f, -0.002008f,
-0.000723f, 0.000683f, 0.00161f, 0.001908f, 0.001539f, 0.000468f, -0.001057f, -0.00232f, -0.002462f, -0.001134f,
0.001068f, 0.002806f, 0.002871f, 0.001214f, -0.000869f, -0.00184f, -0.00132f, -0.000276f, 0.000193f, 0.000038f,
0.000084f, 0.000834f, 0.0017f, 0.001538f, -0.000054f, -0.002056f, -0.002791f, -0.001485f, 0.000976f, 0.002873f,
0.003106f, 0.001764f, -0.000361f, -0.002317f, -0.003157f, -0.002241f, 0.000095f, 0.002368f, 0.002993f, 0.001723f,
-0.000173f, -0.001268f, -0.001243f, -0.00074f, -0.000382f, -0.000231f, -0.000001f, 0.000544f, 0.001343f, 0.001907f,
0.001506f, -0.000152f, -0.002236f, -0.0031f, -0.001743f, 0.001015f, 0.003129f, 0.003175f, 0.001412f, -0.000843f,
-0.002441f, -0.00285f, -0.001928f, 0.000053f, 0.002155f, 0.003121f, 0.002374f, 0.000567f, -0.001052f, -0.001748f,
-0.001593f, -0.000908f, 0.000053f, 0.000878f, 0.001134f, 0.000955f, 0.00091f, 0.000938f, 0.000121f, -0.001839f,
-0.003408f, -0.002489f, 0.000968f, 0.004377f, 0.004917f, 0.002187f, -0.001703f, -0.004167f, -0.003941f, -0.00145f,
0.001692f, 0.003529f, 0.002954f, 0.000641f, -0.001419f, -0.001741f, -0.000711f, 0.000093f, -0.000153f, -0.000676f,
-0.000287f, 0.001048f, 0.002172f, 0.002025f, 0.000618f, -0.00117f, -0.002321f, -0.002219f, -0.000927f, 0.000859f,
0.00226f, 0.002693f, 0.001952f, 0.00011f, -0.002256f, -0.003776f, -0.002944f, 0.00027f, 0.003642f, 0.004378f,
0.001951f, -0.001261f, -0.002508f, -0.001434f, 0.000076f, 0.000395f, -0.000241f, -0.000556f, 0.000077f, 0.001166f,
0.00182f, 0.001447f, 0.000003f, -0.001861f, -0.002881f, -0.001995f, 0.000539f, 0.003055f, 0.003822f, 0.002399f,
-0.000305f, -0.002826f, -0.003776f, -0.002411f, 0.000614f, 0.003229f, 0.00345f, 0.001229f, -0.001398f, -0.002271f,
-0.001166f, 0.00031f, 0.000699f, 0.000092f, -0.000399f, 0.000022f, 0.001162f, 0.002021f, 0.001562f, -0.000312f,
-0.00233f, -0.002779f, -0.001134f, 0.001346f, 0.002803f, 0.002418f, 0.00081f, -0.000905f, -0.002033f, -0.002292f,
-0.001464f, 0.000351f, 0.002227f, 0.002827f, 0.001646f, -0.000385f, -0.001746f, -0.001628f, -0.00037f, 0.000972f,
0.001326f, 0.000346f, -0.00106f, -0.001282f, 0.000275f, 0.002125f, 0.002052f, -0.000318f, -0.002809f, -0.002908f,
-0.000378f, 0.002614f, 0.00369f, 0.002244f, -0.000473f, -0.002597f, -0.002857f, -0.0012f, 0.001149f, 0.002439f,
0.0018f, 0.000063f, -0.001116f, -0.000994f, -0.000267f, 0.000132f, 0.000151f, 0.000236f, 0.000402f, 0.000306f,
0.000043f, 0.000184f, 0.000846f, 0.001208f, 0.000401f, -0.001206f, -0.00212f, -0.001261f, 0.000835f, 0.002466f,
0.002277f, 0.000364f, -0.001846f, -0.002692f, -0.001514f, 0.000826f, 0.002526f, 0.002287f, 0.000469f, -0.001254f,
-0.001517f, -0.00045f, 0.000792f, 0.001296f, 0.00091f, -0.000063f, -0.001095f, -0.001465f, -0.000699f, 0.000781f,
0.001761f, 0.001315f, -0.000184f, -0.001335f, -0.001113f, 0.000175f, 0.001379f, 0.001618f, 0.000785f, -0.000606f,
-0.001659f, -0.001473f, 0.000061f, 0.001781f,
    };

    const float InputEQ_DlxCl[1024] = {
-0.001488f, -0.010014f, -0.003803f, 0.003807f, -0.01624f, -0.029934f, -0.003432f, -0.009157f, -0.056791f, -0.051139f,
-0.022721f, -0.031451f, -0.051241f, -0.068136f, -0.134383f, -0.115752f, 0.442903f, 1.0f, 0.441785f, -0.328145f,
-0.188728f, -0.020289f, -0.179847f, -0.08557f, 0.048253f, -0.010947f, -0.037447f, -0.006722f, 0.000839f, -0.011229f,
-0.0155f, -0.000868f, 0.007998f, -0.000944f, -0.003848f, 0.007873f, 0.001169f, -0.008674f, 0.006454f, 0.010767f,
-0.001937f, -0.003495f, 0.007207f, 0.006149f, -0.005931f, -0.001659f, 0.000807f, -0.003003f, 0.007493f, 0.006363f,
-0.006133f, -0.002262f, 0.005047f, -0.000475f, 0.000136f, 0.007682f, -0.000689f, -0.004487f, 0.002325f, 0.002869f,
0.004729f, 0.001543f, -0.00274f, 0.000809f, 0.001524f, 0.000641f, 0.000584f, 0.000424f, 0.002703f, 0.002494f,
-0.001495f, -0.001603f, 0.000541f, -0.000623f, 0.001526f, 0.003709f, -0.000522f, -0.001102f, -0.000614f, -0.001002f,
0.001132f, 0.001639f, 0.001379f, -0.002153f, -0.003492f, 0.000651f, 0.000284f, 0.000397f, 0.002435f, -0.001641f,
-0.000913f, 0.002734f, -0.000863f, -0.003694f, -0.000903f, 0.005369f, 0.002288f, -0.003483f, 0.000245f, 0.000189f,
-0.001687f, -0.000517f, -0.000364f, 0.000909f, 0.000882f, -0.002053f, -0.001205f, 0.002818f, 0.002005f, -0.003416f,
-0.002505f, 0.003125f, -0.000772f, -0.001371f, 0.002891f, -0.001154f, -0.001621f, -0.000481f, -0.000476f, -0.000995f,
-0.002612f, 0.001909f, -0.000567f, -0.002275f, 0.003235f, -0.000926f, -0.00242f, 0.000594f, 0.001116f, 0.000774f,
-0.001387f, -0.001664f, -0.003251f, 0.000574f, 0.003864f, -0.000901f, -0.001017f, -0.002125f, -0.00184f, 0.000791f,
0.000293f, 0.002544f, -0.003407f, -0.00498f, 0.004667f, 0.003442f, 0.00373f, -0.001008f, -0.013877f, -0.00403f,
0.008372f, 0.000854f, -0.00385f, -0.000478f, -0.000732f, 0.000148f, 0.000451f, -0.000867f, -0.000576f, -0.001544f,
0.001362f, 0.00102f, -0.002502f, -0.000447f, -0.00046f, -0.000882f, 0.00066f, -0.000094f, -0.000976f, -0.001475f,
0.000596f, -0.000506f, -0.00254f, 0.002342f, -0.000604f, -0.003239f, 0.001056f, 0.000251f, -0.000989f, -0.0005f,
-0.000561f, -0.002175f, 0.000703f, 0.002509f, -0.002776f, -0.002575f, 0.000968f, 0.000417f, -0.001294f, -0.001157f,
0.000673f, 0.000021f, -0.002984f, -0.0005f, 0.00215f, -0.001692f, -0.001903f, -0.00002f, -0.001243f, -0.000287f,
0.001541f, -0.001157f, -0.00273f, -0.000036f, -0.000239f, 0.000507f, -0.000507f, -0.003833f, 0.000686f, 0.00192f,
-0.002793f, -0.001957f, 0.001747f, 0.001476f, -0.004543f, -0.002545f, 0.0043f, -0.001917f, -0.004013f, 0.001685f,
0.000663f, -0.001428f, -0.001012f, -0.001259f, -0.002057f, 0.000311f, 0.000437f, -0.00181f, -0.00083f, -0.000397f,
-0.001276f, -0.000507f, 0.000631f, -0.000921f, -0.002222f, -0.001269f, 0.00187f, -0.001457f, -0.003991f, 0.003613f,
-0.001f, -0.005641f, 0.002317f, 0.001113f, -0.002938f, -0.001033f, -0.001492f, -0.000983f, 0.002343f, -0.000722f,
-0.003772f, 0.000216f, 0.001311f, -0.002633f, -0.003119f, 0.001672f, 0.001144f, -0.004743f, -0.000907f, 0.002986f,
-0.001692f, -0.002022f, -0.002012f, -0.000664f, 0.000562f, -0.001479f, 0.000136f, -0.000242f, -0.001762f, -0.001554f,
-0.000156f, -0.000421f, -0.001034f, -0.001845f, -0.001174f, 0.002802f, -0.003434f, -0.004305f, 0.003755f, -0.001339f,
-0.003398f, 0.001205f, -0.000608f, -0.001383f, -0.001183f, -0.000526f, -0.000288f, -0.001057f, -0.000494f, -0.002158f,
-0.000456f, 0.001027f, -0.001929f, -0.002052f, -0.000229f, -0.000362f, -0.001948f, -0.000327f, 0.001247f, -0.001463f,
-0.002267f, -0.001397f, -0.000157f, 0.000295f, -0.002036f, -0.000101f, -0.0007f, -0.002097f, 0.000687f, -0.002551f,
-0.001114f, 0.001764f, -0.003142f, -0.001964f, 0.002734f, 0.000123f, -0.00436f, -0.001509f, 0.001115f, -0.000246f,
-0.000732f, -0.002369f, 0.00031f, -0.000628f, -0.002633f, 0.001113f, -0.002225f, -0.000692f, 0.00142f, -0.002936f,
-0.001216f, -0.000345f, 0.000146f, -0.000762f, -0.003132f, 0.000082f, 0.000305f, -0.001306f, -0.000245f, -0.001556f,
-0.001506f, 0.00158f, -0.001704f, -0.003382f, 0.002837f, -0.000262f, -0.002807f, -0.000265f, -0.002122f, 0.000663f,
-0.000316f, -0.002712f, 0.000139f, -0.000544f, -0.000302f, -0.001278f, -0.002456f, 0.001339f, 0.000707f, -0.003014f,
-0.000248f, 0.00056f, -0.003103f, 0.0005f, 0.000064f, -0.002954f, 0.000218f, -0.000252f, 0.000521f, -0.002092f,
-0.003179f, 0.002879f, -0.000828f, -0.003154f, 0.000304f, -0.000331f, 0.001105f, -0.000979f, -0.004625f, 0.000439f,
0.003117f, -0.002679f, -0.003948f, 0.002347f, 0.001726f, -0.003948f, -0.002187f, 0.001598f, 0.000802f, -0.002577f,
-0.001335f, 0.001727f, -0.001197f, -0.001509f, -0.000001f, -0.001138f, -0.000893f, -0.001093f, 0.000437f, 0.000597f,
-0.002167f, -0.001617f, -0.000088f, 0.000515f, -0.000995f, -0.001672f, 0.000335f, 0.000992f, -0.001788f, -0.0028f,
0.002053f, 0.001191f, -0.003103f, -0.001594f, 0.000466f, 0.000361f, -0.000401f, -0.002586f, -0.001045f, 0.002694f,
-0.001693f, -0.002592f, 0.000957f, -0.000064f, 0.000048f, -0.002124f, -0.000805f, 0.002414f, -0.002748f, -0.001036f,
0.001696f, -0.001686f, -0.001165f, -0.000835f, 0.000605f, -0.000978f, -0.001618f, 0.002138f, -0.000656f, -0.002704f,
0.000395f, 0.000652f, -0.000839f, -0.000315f, -0.000373f, -0.000997f, 0.000216f, -0.000743f, -0.000804f, 0.001302f,
-0.001736f, -0.001579f, 0.001005f, -0.000135f, -0.000487f, -0.001557f, -0.000214f, 0.000605f, -0.001525f, 0.001441f,
0.000737f, -0.003724f, 0.000163f, 0.001125f, -0.001095f, 0.00021f, -0.000265f, 0.000031f, -0.001202f, -0.001485f,
0.002293f, -0.00073f, -0.00321f, 0.001169f, 0.000541f, -0.000776f, 0.000481f, -0.000326f, -0.001651f, 0.000332f,
0.000263f, -0.002522f, 0.002234f, 0.000292f, -0.003017f, 0.001254f, -0.000713f, 0.000656f, -0.000553f, -0.001694f,
0.002363f, -0.001558f, 0.000455f, 0.000298f, -0.003534f, 0.001587f, 0.000995f, -0.000531f, -0.000903f, -0.001098f,
0.002265f, -0.000709f, -0.002379f, 0.001995f, -0.000275f, -0.002227f, 0.001843f, -0.00052f, -0.00068f, 0.001543f,
-0.002152f, -0.00121f, 0.001076f, 0.001338f, 0.000681f, -0.002193f, -0.001297f, 0.001883f, -0.00037f, -0.001282f,
0.001491f, -0.000674f, -0.000612f, 0.000687f, -0.000486f, 0.000608f, -0.000887f, -0.001256f, 0.001013f, 0.000287f,
0.000225f, -0.000029f, -0.000918f, -0.000788f, -0.000867f, 0.001592f, 0.002047f, -0.002269f, -0.001821f, 0.003289f,
0.00097f, -0.00333f, -0.000556f, 0.002445f, 0.000711f, -0.002355f, 0.000355f, 0.001871f, -0.000779f, -0.000877f,
-0.000068f, 0.000157f, 0.000609f, 0.000082f, -0.002146f, 0.001681f, 0.001842f, -0.002889f, 0.001359f, 0.000724f,
-0.001476f, 0.001213f, 0.000577f, 0.000565f, -0.002108f, -0.001788f, 0.003061f, 0.000872f, -0.001539f, 0.000894f,
0.000142f, -0.001948f, 0.000967f, 0.000612f, -0.000128f, 0.001241f, -0.002009f, 0.00067f, 0.002225f, -0.000736f,
-0.000279f, -0.001402f, 0.001175f, 0.001112f, -0.001468f, 0.001696f, 0.000235f, -0.001886f, 0.00087f, 0.001234f,
-0.000394f, -0.00043f, 0.000717f, 0.000772f, -0.000895f, -0.000042f, 0.002066f, -0.001218f, -0.002019f, 0.002898f,
0.000358f, -0.0016f, 0.001707f, -0.000736f, -0.0003f, 0.000914f, -0.000521f, 0.000692f, 0.000389f, 0.00151f,
-0.000718f, -0.001549f, 0.002932f, -0.000762f, -0.001704f, 0.001903f, 0.00132f, -0.000207f, -0.002092f, 0.00119f,
0.000718f, -0.000465f, 0.001833f, -0.001289f, 0.000974f, -0.000392f, -0.000801f, 0.002867f, -0.001727f, 0.001164f,
0.000357f, -0.001111f, 0.002688f, -0.001941f, 0.000889f, 0.001944f, -0.00204f, 0.000247f, 0.00133f, 0.001628f,
-0.001667f, -0.000875f, 0.00251f, -0.000216f, -0.000851f, 0.000218f, 0.002259f, -0.001269f, -0.001468f, 0.004028f,
-0.001792f, 0.000038f, 0.001651f, -0.002864f, 0.002629f, 0.001889f, -0.000652f, -0.000789f, 0.000285f, 0.002269f,
-0.001309f, -0.001042f, 0.002307f, 0.001061f, -0.002308f, 0.001055f, 0.000695f, -0.00194f, 0.003162f, 0.000846f,
-0.00211f, 0.000519f, 0.003203f, -0.001396f, -0.002394f, 0.004207f, -0.000504f, 0.000195f, 0.000358f, -0.001613f,
0.002703f, -0.00108f, 0.001326f, -0.000745f, -0.001385f, 0.004735f, -0.003209f, 0.001459f, 0.001193f, -0.000717f,
0.002454f, -0.003618f, 0.004115f, -0.000857f, -0.001468f, 0.002543f, -0.00168f, 0.001643f, -0.000876f, 0.003211f,
-0.001827f, -0.002201f, 0.005641f, -0.002505f, 0.000484f, 0.000048f, -0.001311f, 0.005054f, -0.002248f, -0.000477f,
0.001761f, -0.001282f, 0.002431f, -0.001116f, -0.001404f, 0.002453f, 0.001309f, -0.001099f, -0.000071f, 0.001787f,
-0.000619f, -0.000524f, 0.001405f, 0.000156f, 0.000492f, 0.001341f, -0.001231f, -0.000465f, 0.00157f, 0.002055f,
0.000354f, -0.00265f, 0.001791f, 0.001355f, -0.001788f, 0.002573f, -0.000093f, -0.00194f, 0.00178f, 0.000063f,
0.000115f, 0.001591f, -0.000586f, -0.00012f, 0.000728f, 0.000181f, 0.000924f, 0.000635f, 0.000768f, 0.000115f,
-0.00098f, 0.000579f, 0.002048f, -0.000591f, -0.001778f, 0.002154f, 0.001085f, -0.000578f, 0.00088f, -0.000306f,
0.00018f, 0.000307f, 0.000597f, 0.001317f, -0.000325f, 0.000238f, -0.000283f, 0.00033f, 0.001564f, -0.001197f,
0.001009f, 0.002162f, -0.002033f, -0.000005f, 0.001385f, 0.000482f, 0.000468f, -0.001832f, 0.001588f, 0.00239f,
-0.000546f, -0.000724f, -0.000452f, 0.002127f, 0.000409f, 0.000166f, 0.000301f, -0.001876f, 0.002719f, 0.001213f,
-0.002135f, 0.001634f, -0.000019f, -0.001158f, 0.000816f, 0.000744f, 0.001036f, 0.000756f, -0.000958f, -0.000262f,
0.001062f, 0.000816f, 0.002086f, -0.001447f, -0.001515f, 0.002455f, 0.000093f, -0.000535f, 0.000246f, 0.001212f,
-0.000074f, -0.001196f, 0.002908f, -0.000394f, -0.002615f, 0.003393f, 0.000196f, -0.00222f, 0.002925f, 0.001236f,
-0.001821f, 0.000178f, 0.000334f, -0.000124f, 0.002125f, 0.000539f, -0.001667f, 0.000146f, 0.001426f, 0.001282f,
-0.001617f, -0.000583f, 0.003573f, -0.001082f, -0.002373f, 0.003304f, 0.00092f, -0.001415f, 0.000415f, -0.000397f,
0.000561f, 0.00085f, 0.000339f, 0.001012f, -0.000448f, -0.000289f, -0.0001f, 0.000418f, 0.001419f, -0.000089f,
-0.000304f, 0.000603f, 0.001399f, -0.001115f, -0.001403f, 0.002833f, -0.000184f, -0.001539f, 0.001548f, 0.000975f,
0.0005f, -0.001506f, 0.000455f, 0.001872f, -0.00176f, 0.000653f, 0.002051f, -0.001298f, -0.001153f, 0.00186f,
0.001671f, -0.001716f, -0.000262f, 0.001909f, -0.001125f, 0.000547f, 0.001496f, -0.001618f, 0.001077f, 0.001383f,
-0.001261f, 0.000184f, 0.001424f, 0.000011f, -0.001292f, 0.000979f, 0.00124f, -0.001744f, 0.000217f, 0.00104f,
0.000477f, 0.001237f, -0.000443f, -0.000075f, -0.0008f, 0.000379f, 0.002455f, -0.001274f, -0.000505f, 0.002676f,
-0.001123f, -0.002656f, 0.002274f, 0.001097f, -0.000883f, 0.001254f, -0.00149f, -0.000183f, 0.002268f, 0.000116f,
-0.000861f, -0.000588f, 0.001966f, -0.000378f, -0.001555f, 0.001618f, 0.000436f, -0.000637f, -0.000345f, 0.001061f,
0.001413f, -0.000015f, -0.000986f, -0.000131f, 0.001533f, -0.000273f, -0.000152f, 0.000738f, -0.00066f, 0.000486f,
-0.00027f, -0.000037f, 0.002116f, -0.001284f, -0.001213f, 0.001783f, -0.000349f, -0.000283f, 0.000917f, 0.000925f,
-0.000504f, -0.001565f, 0.002175f, 0.000366f, -0.001292f, 0.001091f, -0.000173f, 0.000329f, -0.001008f, 0.000223f,
0.001941f, -0.001619f, 0.0011f, 0.00174f, -0.002686f, -0.000653f, 0.002336f, -0.000286f, -0.00097f, 0.001542f,
0.000174f, -0.001456f, 0.000763f, 0.00137f, -0.00206f, 0.000392f, 0.002274f, -0.002416f, 0.000319f, 0.002491f,
-0.001148f, -0.000712f, 0.001121f, 0.000426f, -0.001302f, 0.000426f, 0.001767f, -0.000963f, -0.001403f, 0.001719f,
0.00086f, -0.001764f, 0.00101f, 0.000017f, -0.000664f, 0.000856f, 0.000211f, 0.000333f, -0.002328f, 0.001395f,
0.002068f, -0.003012f, 0.00173f, 0.002187f, -0.00228f, 0.000154f, 0.000865f, -0.001028f, 0.000503f, 0.000771f,
0.000508f, -0.000848f, -0.001928f, 0.001917f, 0.000597f, -0.001552f, 0.000791f, 0.000523f, -0.000065f, -0.0014f,
0.000458f, 0.001459f, -0.00035f, 0.000573f, -0.001438f, 0.000843f, 0.001474f, -0.001251f, -0.000324f, -0.000786f,
0.003091f, -0.001138f, -0.002766f, 0.004125f,
    };


    //R4.00 Amp 13
    const float InputEQ_BogoSheba[1024] = {
        0.020193f, 0.158037f, 0.519843f, 0.929142f, 1.0f, 0.747663f, 0.505011f, 0.274972f, 0.015129f, -0.113763f,
-0.200542f, -0.294492f, -0.262579f, -0.247919f, -0.291656f, -0.266465f, -0.267862f, -0.278996f, -0.243901f, -0.239451f,
-0.221243f, -0.197378f, -0.199711f, -0.189642f, -0.196256f, -0.190048f, -0.1601f, -0.137619f, -0.107259f, -0.100833f,
-0.097361f, -0.077575f, -0.069103f, -0.050745f, -0.041167f, -0.032324f, -0.012896f, -0.011971f, -0.004606f, -0.001124f,
-0.000979f, 0.014627f, 0.018488f, 0.023453f, 0.029396f, 0.028246f, 0.030524f, 0.025038f, 0.017278f, 0.012986f,
0.012879f, 0.009703f, 0.005091f, 0.005986f, -0.002958f, -0.006712f, -0.009705f, -0.016983f, -0.011895f, -0.014169f,
-0.006962f, 0.004702f, 0.001249f, 0.007363f, 0.004972f, -0.0021f, -0.005425f, -0.015639f, -0.017011f, -0.021996f,
-0.023832f, -0.023156f, -0.030747f, -0.024373f, -0.024457f, -0.029605f, -0.020648f, -0.01737f, -0.013602f, -0.005249f,
-0.000969f, 0.004122f, 0.011195f, 0.015289f, 0.013949f, 0.013285f, 0.016468f, 0.01986f, 0.019084f, 0.021195f,
0.027579f, 0.02963f, 0.029239f, 0.020776f, 0.014376f, 0.014574f, 0.004875f, -0.001222f, -0.005548f, -0.014196f,
-0.016329f, -0.020855f, -0.023339f, -0.020772f, -0.018474f, -0.010955f, -0.001904f, 0.003363f, 0.006474f, 0.010999f,
0.011709f, 0.007879f, 0.005527f, 0.003344f, 0.001877f, 0.000012f, 0.001135f, 0.001222f, -0.001813f, 0.001211f,
0.00259f, 0.003697f, 0.003445f, 0.000814f, 0.004743f, 0.002811f, 0.001601f, 0.003379f, -0.00023f, 0.002151f,
0.003354f, 0.005358f, 0.009101f, 0.006085f, 0.00655f, 0.007011f, 0.005871f, 0.006237f, 0.003896f, 0.002615f,
0.00503f, 0.005472f, 0.001105f, 0.003205f, 0.005572f, 0.001654f, 0.002793f, 0.001397f, 0.000973f, 0.00575f,
0.00522f, 0.004003f, 0.002266f, 0.001582f, 0.004492f, 0.003717f, 0.000218f, 0.001197f, 0.004663f, 0.003045f,
0.002415f, 0.00439f, 0.002908f, 0.00088f, 0.000952f, 0.003412f, 0.003571f, 0.004009f, 0.004908f, 0.00283f,
0.004615f, 0.004179f, 0.003171f, 0.004212f, 0.001741f, 0.003805f, 0.004087f, 0.00245f, 0.004768f, 0.004196f,
0.002853f, 0.0011f, 0.004199f, 0.007527f, 0.003463f, 0.004617f, 0.006084f, 0.003942f, 0.004678f, 0.002978f,
0.001524f, 0.003985f, 0.004196f, 0.002331f, 0.004735f, 0.005874f, 0.003116f, 0.004192f, 0.003534f, 0.001387f,
0.005196f, 0.006359f, 0.00274f, 0.004039f, 0.006533f, 0.003922f, 0.003079f, 0.00415f, 0.003187f, 0.003039f,
0.0039f, 0.004441f, 0.003834f, 0.004361f, 0.005053f, 0.003367f, 0.003122f, 0.004552f, 0.005261f, 0.004429f,
0.005556f, 0.006255f, 0.003138f, 0.004114f, 0.004086f, 0.001351f, 0.004375f, 0.006725f, 0.003868f, 0.002132f,
0.005331f, 0.004389f, 0.002396f, 0.005845f, 0.002925f, 0.002567f, 0.007036f, 0.004818f, 0.00423f, 0.005448f,
0.004511f, 0.001951f, 0.00274f, 0.005691f, 0.002305f, 0.002145f, 0.004271f, 0.003058f, 0.003329f, 0.003477f,
0.004009f, 0.002548f, 0.00341f, 0.006279f, 0.003495f, 0.002917f, 0.003874f, 0.003307f, 0.003762f, 0.003739f,
0.00324f, 0.001694f, 0.003441f, 0.005162f, 0.003199f, 0.004047f, 0.003626f, 0.001315f, 0.003445f, 0.004724f,
0.002428f, 0.003007f, 0.003799f, 0.003038f, 0.004721f, 0.003436f, 0.001901f, 0.003201f, 0.00216f, 0.002847f,
0.003921f, 0.002675f, 0.002781f, 0.003048f, 0.002115f, 0.002947f, 0.005162f, 0.003498f, 0.002098f, 0.003072f,
0.002819f, 0.003292f, 0.003195f, 0.002201f, 0.000295f, 0.001934f, 0.004803f, 0.000519f, 0.000982f, 0.003642f,
0.001601f, 0.002596f, 0.002156f, 0.002724f, 0.002448f, 0.000516f, 0.003924f, 0.002563f, 0.000785f, 0.003706f,
0.002259f, 0.00135f, 0.002269f, 0.001656f, 0.002077f, 0.002782f, 0.001815f, 0.000424f, 0.001177f, 0.003539f,
0.002943f, 0.000385f, 0.00152f, 0.002063f, 0.001529f, 0.002972f, 0.00129f, 0.000389f, 0.001871f, 0.001784f,
0.001542f, 0.001263f, 0.001958f, 0.001104f, 0.000271f, 0.002145f, 0.002261f, 0.001723f, 0.000796f, 0.000224f,
0.001543f, 0.002047f, 0.001716f, 0.000979f, 0.000615f, 0.000843f, 0.001559f, 0.000615f, -0.000474f, 0.001065f,
-0.000168f, 0.000906f, 0.002697f, -0.001028f, 0.000715f, 0.001871f, -0.000436f, 0.002134f, 0.001182f, -0.00076f,
0.000567f, 0.001004f, 0.001619f, 0.000143f, -0.000207f, 0.001719f, 0.000513f, -0.000297f, 0.000705f, 0.001011f,
0.000933f, 0.000286f, -0.000257f, -0.000202f, 0.001484f, 0.001352f, -0.001429f, 0.000567f, 0.001145f, -0.001347f,
0.001239f, 0.000834f, -0.001374f, 0.000453f, 0.000452f, -0.000661f, -0.000652f, 0.000392f, 0.0002f, 0.00051f,
0.000708f, -0.002659f, -0.000146f, 0.002473f, -0.000809f, -0.000651f, -0.001042f, -0.000474f, 0.000563f, -0.001515f,
0.000088f, 0.000275f, -0.001364f, -0.000579f, -0.00064f, 0.000189f, 0.000276f, -0.001395f, -0.000801f, 0.000594f,
-0.00012f, -0.000299f, -0.000018f, -0.001588f, -0.000835f, 0.000569f, -0.000488f, -0.000694f, -0.000758f, -0.000459f,
0.000042f, -0.001024f, -0.001589f, -0.001038f, -0.000451f, -0.000231f, -0.000785f, -0.00178f, -0.00113f, 0.000395f,
-0.000392f, -0.00181f, -0.001367f, -0.000362f, -0.000297f, -0.000692f, -0.001416f, -0.001174f, 0.000309f, -0.000331f,
-0.001614f, -0.001811f, -0.001044f, 0.000098f, -0.000934f, -0.000609f, -0.000425f, -0.001948f, -0.00058f, -0.000817f,
-0.001492f, -0.000711f, -0.002318f, -0.001261f, 0.000591f, -0.00069f, -0.000704f, -0.001489f, -0.003528f, -0.001461f,
0.000623f, -0.001288f, -0.001126f, 0.000061f, -0.001381f, -0.001948f, -0.00121f, -0.000752f, -0.001422f, -0.001449f,
-0.000597f, -0.001177f, -0.000663f, -0.000745f, -0.002299f, -0.00142f, -0.000362f, -0.000246f, -0.000621f, -0.001733f,
-0.001863f, -0.000907f, 0.000124f, -0.00126f, -0.003294f, -0.001679f, -0.000019f, -0.000415f, -0.000587f, -0.001471f,
-0.001703f, -0.000061f, -0.000754f, -0.003411f, -0.002412f, 0.000379f, -0.000432f, -0.00195f, -0.001402f, -0.000954f,
-0.000727f, -0.00142f, -0.002247f, -0.001623f, -0.001138f, -0.000503f, -0.00109f, -0.002448f, -0.001228f, -0.000807f,
-0.001771f, -0.00105f, -0.000655f, -0.000959f, -0.001001f, -0.001528f, -0.000886f, -0.000285f, -0.002248f, -0.002101f,
-0.000342f, -0.001162f, -0.000976f, -0.000565f, -0.0016f, -0.001224f, -0.000653f, -0.001378f, -0.001908f, -0.000734f,
-0.000722f, -0.002145f, -0.000965f, -0.000086f, -0.001338f, -0.001846f, -0.001134f, -0.000997f, -0.00202f, -0.001389f,
-0.000591f, -0.001267f, -0.001009f, -0.001034f, -0.001145f, -0.000669f, -0.001564f, -0.001914f, -0.000569f, -0.000895f,
-0.002104f, -0.001201f, -0.000373f, -0.000725f, -0.001769f, -0.002604f, -0.00049f, 0.001121f, -0.001102f, -0.002669f,
-0.001611f, -0.000706f, -0.000661f, -0.000905f, -0.001571f, -0.00153f, -0.000765f, -0.000174f, -0.000149f, -0.001421f,
-0.001908f, -0.000904f, -0.000691f, -0.001102f, -0.001211f, -0.001243f, -0.001509f, -0.001083f, -0.000089f, -0.000712f,
-0.0017f, -0.000312f, 0.000382f, -0.001574f, -0.001763f, -0.000594f, -0.000795f, -0.001157f, -0.001186f, -0.000818f,
-0.001084f, -0.000708f, -0.000077f, -0.001656f, -0.001893f, -0.000945f, -0.000085f, 0.000105f, -0.001644f, -0.001209f,
-0.000633f, -0.001282f, -0.001011f, -0.001495f, -0.000335f, 0.000474f, -0.000907f, -0.001299f, -0.001774f, -0.001358f,
-0.00023f, -0.001178f, -0.001731f, -0.000015f, 0.000267f, -0.000941f, -0.000637f, -0.00082f, -0.00107f, -0.000398f,
-0.000504f, -0.001067f, -0.00125f, -0.000307f, -0.000601f, -0.001164f, -0.000277f, -0.001145f, -0.001271f, -0.000422f,
-0.000775f, 0.000148f, 0.000798f, -0.000882f, -0.002004f, -0.00062f, -0.000002f, -0.000584f, -0.000541f, -0.000975f,
-0.000838f, -0.000736f, -0.000764f, -0.000614f, -0.001188f, -0.00065f, -0.000519f, -0.000477f, 0.000339f, -0.000278f,
-0.001215f, -0.001411f, 0.000086f, 0.000746f, -0.00103f, -0.001805f, -0.001201f, 0.00039f, 0.000432f, -0.001227f,
-0.001046f, -0.000566f, -0.000676f, -0.000207f, 0.000134f, -0.000603f, -0.000815f, 0.000002f, -0.000012f, -0.000542f,
-0.001157f, -0.000317f, 0.00002f, -0.001322f, -0.000439f, -0.000401f, -0.000932f, 0.000106f, -0.000661f, -0.001024f,
-0.000139f, 0.000391f, -0.00028f, -0.001162f, 0.000282f, 0.000481f, -0.000362f, 0.000201f, -0.000437f, -0.000939f,
-0.00011f, -0.000075f, -0.000755f, -0.000751f, -0.000289f, -0.000408f, -0.000805f, -0.000638f, -0.000098f, 0.000108f,
-0.000003f, -0.000528f, -0.000197f, 0.000782f, -0.000268f, -0.000747f, 0.000175f, -0.000567f, -0.000671f, 0.000004f,
-0.000737f, -0.000327f, 0.000617f, -0.000328f, -0.000639f, -0.000234f, -0.000209f, 0.000083f, -0.000128f, 0.000186f,
-0.000186f, -0.000965f, 0.000333f, 0.000207f, -0.000635f, -0.000337f, -0.000287f, 0.000132f, -0.000458f, -0.000754f,
-0.000083f, 0.000154f, 0.000375f, -0.000621f, -0.000499f, 0.000802f, 0.000173f, 0.000047f, 0.000853f, 0.000195f,
-0.001156f, -0.001113f, 0.000386f, 0.001306f, -0.000069f, -0.001361f, -0.000264f, 0.000246f, 0.000244f, 0.000132f,
-0.000996f, -0.000186f, 0.000752f, 0.000283f, 0.000084f, -0.000472f, -0.000011f, 0.000664f, -0.000377f, -0.001051f,
0.000276f, 0.001414f, 0.000183f, -0.000692f, -0.000204f, -0.000079f, 0.000277f, 0.000436f, 0.000306f, 0.00066f,
0.000007f, -0.000648f, 0.000934f, 0.000983f, -0.001395f, -0.001438f, 0.000096f, 0.001109f, 0.00105f, -0.000476f,
-0.000654f, 0.000311f, 0.000039f, -0.000166f, 0.000354f, 0.000561f, 0.000293f, -0.000243f, 0.000043f, 0.000893f,
0.000539f, -0.000044f, -0.000873f, -0.000986f, 0.001194f, 0.001471f, 0.000232f, -0.000224f, -0.001098f, -0.000104f,
0.00078f, -0.000693f, -0.000575f, 0.00126f, 0.001555f, 0.000162f, -0.000751f, -0.000283f, 0.000869f, 0.000486f,
-0.000302f, 0.000707f, 0.000063f, -0.000246f, 0.001591f, 0.000686f, -0.000543f, 0.000124f, -0.000089f, -0.000458f,
0.00015f, 0.000586f, 0.0004f, 0.000371f, 0.000023f, -0.000042f, -0.000068f, -0.000801f, 0.000089f, 0.00088f,
0.000418f, 0.000654f, 0.000632f, 0.000571f, -0.000069f, -0.00045f, 0.000724f, 0.000225f, -0.000145f, 0.000792f,
-0.000039f, 0.000091f, 0.000877f, -0.000282f, -0.000318f, 0.000616f, 0.000619f, 0.000448f, 0.000181f, 0.000135f,
0.000642f, 0.000999f, 0.000197f, -0.000494f, -0.000104f, -0.000129f, 0.000449f, 0.001041f, -0.000031f, -0.000637f,
-0.00024f, 0.000367f, 0.000792f, 0.000931f, 0.000689f, -0.000115f, 0.000072f, 0.000849f, 0.001049f, 0.000636f,
-0.00023f, -0.000046f, 0.000199f, -0.000309f, 0.000146f, 0.000466f, -0.000356f, -0.000201f, 0.000661f, 0.000378f,
0.000556f, 0.001038f, 0.000124f, -0.000441f, 0.000262f, 0.00113f, 0.000808f, -0.000158f, -0.000097f, 0.000302f,
0.000146f, -0.000405f, -0.000606f, 0.000214f, 0.001313f, 0.000602f, -0.000606f, 0.000453f, 0.000913f, 0.000432f,
0.000447f, 0.000164f, 0.000827f, 0.000534f, -0.000088f, 0.000797f, 0.000478f, -0.000523f, -0.001055f, -0.000243f,
0.000951f, 0.000887f, 0.000396f, -0.000621f, 0.000546f, 0.001796f, 0.0f, 0.000008f, 0.000853f, 0.000251f,
0.000444f, 0.000926f, 0.000306f, -0.000513f, 0.000186f, 0.000394f, -0.000709f, -0.000419f, 0.00034f, 0.0f,
0.000238f, 0.00094f, 0.000426f, 0.000266f, 0.000546f, 0.000372f, 0.000726f, 0.000411f, 0.000257f, 0.000739f,
-0.000094f, -0.000707f, -0.000038f, 0.000603f, 0.000362f, -0.000358f, -0.000663f, 0.000164f, 0.001339f, 0.001002f,
0.000058f, -0.000222f, 0.00068f, 0.001321f, 0.000176f, -0.000238f, -0.000105f, 0.000059f, 0.000585f, 0.000058f,
-0.000247f, -0.00011f, 0.000073f, 0.000158f, -0.000028f, 0.000319f, 0.000461f, 0.000652f, 0.00036f, 0.000056f,
0.00083f, 0.000539f, 0.000058f, 0.000289f, 0.000272f, 0.000219f, 0.000116f, -0.000027f, -0.000083f, 0.00043f,
0.000153f, -0.000415f, 0.00019f, 0.000387f, 0.000777f, 0.00064f, -0.000317f, 0.000094f, 0.000471f, 0.00011f,
0.000166f, 0.000479f, 0.000064f, -0.000357f, 0.000037f, 0.000111f, 0.000231f, 0.000059f, -0.000495f, 0.000059f,
0.001005f, 0.000733f, -0.000065f, 0.000387f, 0.000368f, -0.000374f, -0.000088f, 0.000488f, 0.00114f, 0.000477f,
-0.000436f, -0.000131f, -0.000313f, 0.000014f, 0.000391f, 0.000385f, 0.000505f, 0.00029f, 0.000508f, 0.000173f,
-0.000165f, -0.000086f, -0.000201f, 0.000307f,
    };

    const float InputEQ_EnglandFire[1024] = {
0.0f, 1.0f, -0.118772f, -0.107265f, -0.096694f, -0.086996f, -0.07811f, -0.06998f, -0.062551f, -0.055772f,
-0.049596f, -0.043976f, -0.038871f, -0.034241f, -0.030049f, -0.026259f, -0.02284f, -0.01976f, -0.016993f, -0.014512f,
-0.012291f, -0.01031f, -0.008546f, -0.006981f, -0.005596f, -0.004375f, -0.003303f, -0.002365f, -0.001549f, -0.000844f,
-0.000237f, 0.000281f, 0.000719f, 0.001085f, 0.001388f, 0.001633f, 0.001829f, 0.001979f, 0.00209f, 0.002166f,
0.002212f, 0.002231f, 0.002228f, 0.002204f, 0.002164f, 0.00211f, 0.002044f, 0.001968f, 0.001884f, 0.001793f,
0.001698f, 0.001599f, 0.001498f, 0.001395f, 0.001292f, 0.001189f, 0.001087f, 0.000987f, 0.000889f, 0.000793f,
0.0007f, 0.00061f, 0.000523f, 0.00044f, 0.00036f, 0.000285f, 0.000213f, 0.000144f, 0.00008f, 0.00002f,
-0.000037f, -0.000089f, -0.000139f, -0.000184f, -0.000226f, -0.000265f, -0.0003f, -0.000332f, -0.000361f, -0.000388f,
-0.000411f, -0.000432f, -0.00045f, -0.000466f, -0.000479f, -0.000491f, -0.0005f, -0.000507f, -0.000513f, -0.000517f,
-0.00052f, -0.000521f, -0.000521f, -0.000519f, -0.000517f, -0.000513f, -0.000509f, -0.000504f, -0.000498f, -0.000491f,
-0.000484f, -0.000476f, -0.000468f, -0.000459f, -0.00045f, -0.000441f, -0.000431f, -0.000421f, -0.000412f, -0.000401f,
-0.000391f, -0.000381f, -0.000371f, -0.000361f, -0.000351f, -0.000342f, -0.000332f, -0.000322f, -0.000312f, -0.000303f,
-0.000294f, -0.000285f, -0.000276f, -0.000267f, -0.000258f, -0.00025f, -0.000242f, -0.000234f, -0.000226f, -0.000218f,
-0.000211f, -0.000204f, -0.000197f, -0.00019f, -0.000183f, -0.000177f, -0.00017f, -0.000164f, -0.000158f, -0.000152f,
-0.000147f, -0.000141f, -0.000136f, -0.000131f, -0.000126f, -0.000121f, -0.000116f, -0.000111f, -0.000107f, -0.000102f,
-0.000098f, -0.000093f, -0.000089f, -0.000085f, -0.000081f, -0.000077f, -0.000074f, -0.00007f, -0.000066f, -0.000063f,
-0.000059f, -0.000056f, -0.000052f, -0.000049f, -0.000046f, -0.000042f, -0.000039f, -0.000036f, -0.000033f, -0.00003f,
-0.000027f, -0.000024f, -0.000021f, -0.000018f, -0.000015f, -0.000013f, -0.00001f, -0.000007f, -0.000004f, -0.000002f,
0.000001f, 0.000004f, 0.000006f, 0.000009f, 0.000011f, 0.000014f, 0.000016f, 0.000019f, 0.000021f, 0.000023f,
0.000026f, 0.000028f, 0.00003f, 0.000032f, 0.000035f, 0.000037f, 0.000039f, 0.000041f, 0.000043f, 0.000045f,
0.000047f, 0.000049f, 0.000051f, 0.000053f, 0.000055f, 0.000056f, 0.000058f, 0.00006f, 0.000062f, 0.000063f,
0.000065f, 0.000067f, 0.000068f, 0.000069f, 0.000071f, 0.000072f, 0.000074f, 0.000075f, 0.000076f, 0.000078f,
0.000079f, 0.00008f, 0.000081f, 0.000082f, 0.000083f, 0.000084f, 0.000085f, 0.000086f, 0.000087f, 0.000088f,
0.000089f, 0.00009f, 0.00009f, 0.000091f, 0.000092f, 0.000092f, 0.000093f, 0.000093f, 0.000094f, 0.000094f,
0.000095f, 0.000095f, 0.000095f, 0.000095f, 0.000096f, 0.000096f, 0.000096f, 0.000096f, 0.000096f, 0.000096f,
0.000096f, 0.000096f, 0.000096f, 0.000096f, 0.000096f, 0.000095f, 0.000095f, 0.000095f, 0.000094f, 0.000094f,
0.000094f, 0.000093f, 0.000093f, 0.000092f, 0.000092f, 0.000091f, 0.00009f, 0.00009f, 0.000089f, 0.000088f,
0.000087f, 0.000087f, 0.000086f, 0.000085f, 0.000084f, 0.000083f, 0.000082f, 0.000081f, 0.00008f, 0.000079f,
0.000078f, 0.000077f, 0.000076f, 0.000075f, 0.000073f, 0.000072f, 0.000071f, 0.00007f, 0.000068f, 0.000067f,
0.000066f, 0.000064f, 0.000063f, 0.000062f, 0.00006f, 0.000059f, 0.000057f, 0.000056f, 0.000054f, 0.000053f,
0.000051f, 0.00005f, 0.000049f, 0.000047f, 0.000045f, 0.000044f, 0.000042f, 0.000041f, 0.000039f, 0.000038f,
0.000036f, 0.000035f, 0.000033f, 0.000031f, 0.00003f, 0.000028f, 0.000027f, 0.000025f, 0.000023f, 0.000022f,
0.00002f, 0.000019f, 0.000017f, 0.000015f, 0.000014f, 0.000012f, 0.000011f, 0.000009f, 0.000008f, 0.000006f,
0.000005f, 0.000003f, 0.000002f, 0.0f, -0.000001f, -0.000003f, -0.000004f, -0.000005f, -0.000007f, -0.000008f,
-0.00001f, -0.000011f, -0.000012f, -0.000014f, -0.000015f, -0.000016f, -0.000018f, -0.000019f, -0.00002f, -0.000021f,
-0.000022f, -0.000023f, -0.000025f, -0.000026f, -0.000027f, -0.000028f, -0.000029f, -0.00003f, -0.000031f, -0.000032f,
-0.000033f, -0.000034f, -0.000035f, -0.000036f, -0.000036f, -0.000037f, -0.000038f, -0.000039f, -0.000039f, -0.00004f,
-0.000041f, -0.000041f, -0.000042f, -0.000043f, -0.000043f, -0.000044f, -0.000044f, -0.000045f, -0.000045f, -0.000045f,
-0.000046f, -0.000046f, -0.000046f, -0.000047f, -0.000047f, -0.000047f, -0.000048f, -0.000048f, -0.000048f, -0.000048f,
-0.000048f, -0.000048f, -0.000048f, -0.000048f, -0.000048f, -0.000048f, -0.000048f, -0.000048f, -0.000048f, -0.000048f,
-0.000048f, -0.000047f, -0.000047f, -0.000047f, -0.000047f, -0.000046f, -0.000046f, -0.000046f, -0.000045f, -0.000045f,
-0.000045f, -0.000044f, -0.000044f, -0.000043f, -0.000043f, -0.000042f, -0.000042f, -0.000041f, -0.000041f, -0.00004f,
-0.00004f, -0.000039f, -0.000038f, -0.000038f, -0.000037f, -0.000036f, -0.000036f, -0.000035f, -0.000034f, -0.000033f,
-0.000033f, -0.000032f, -0.000031f, -0.00003f, -0.000029f, -0.000029f, -0.000028f, -0.000027f, -0.000026f, -0.000025f,
-0.000024f, -0.000024f, -0.000023f, -0.000022f, -0.000021f, -0.00002f, -0.000019f, -0.000018f, -0.000017f, -0.000016f,
-0.000015f, -0.000015f, -0.000014f, -0.000013f, -0.000012f, -0.000011f, -0.00001f, -0.000009f, -0.000008f, -0.000007f,
-0.000006f, -0.000005f, -0.000004f, -0.000003f, -0.000002f, -0.000001f, 0.0f, 0.0f, 0.000001f, 0.000002f,
0.000003f, 0.000004f, 0.000005f, 0.000006f, 0.000007f, 0.000008f, 0.000009f, 0.000009f, 0.00001f, 0.000011f,
0.000012f, 0.000013f, 0.000014f, 0.000015f, 0.000015f, 0.000016f, 0.000017f, 0.000018f, 0.000018f, 0.000019f,
0.00002f, 0.000021f, 0.000021f, 0.000022f, 0.000023f, 0.000024f, 0.000024f, 0.000025f, 0.000026f, 0.000026f,
0.000027f, 0.000028f, 0.000028f, 0.000029f, 0.000029f, 0.00003f, 0.000031f, 0.000031f, 0.000032f, 0.000032f,
0.000033f, 0.000033f, 0.000034f, 0.000034f, 0.000035f, 0.000035f, 0.000035f, 0.000036f, 0.000036f, 0.000037f,
0.000037f, 0.000037f, 0.000038f, 0.000038f, 0.000038f, 0.000039f, 0.000039f, 0.000039f, 0.000039f, 0.00004f,
0.00004f, 0.00004f, 0.00004f, 0.000041f, 0.000041f, 0.000041f, 0.000041f, 0.000041f, 0.000041f, 0.000041f,
0.000041f, 0.000041f, 0.000041f, 0.000041f, 0.000042f, 0.000042f, 0.000042f, 0.000042f, 0.000041f, 0.000041f,
0.000041f, 0.000041f, 0.000041f, 0.000041f, 0.000041f, 0.000041f, 0.000041f, 0.000041f, 0.000041f, 0.00004f,
0.00004f, 0.00004f, 0.00004f, 0.00004f, 0.000039f, 0.000039f, 0.000039f, 0.000039f, 0.000038f, 0.000038f,
0.000038f, 0.000038f, 0.000037f, 0.000037f, 0.000037f, 0.000036f, 0.000036f, 0.000036f, 0.000035f, 0.000035f,
0.000034f, 0.000034f, 0.000034f, 0.000033f, 0.000033f, 0.000032f, 0.000032f, 0.000032f, 0.000031f, 0.000031f,
0.00003f, 0.00003f, 0.000029f, 0.000029f, 0.000028f, 0.000028f, 0.000027f, 0.000027f, 0.000026f, 0.000026f,
0.000025f, 0.000025f, 0.000024f, 0.000024f, 0.000023f, 0.000023f, 0.000022f, 0.000022f, 0.000021f, 0.00002f,
0.00002f, 0.000019f, 0.000019f, 0.000018f, 0.000018f, 0.000017f, 0.000016f, 0.000016f, 0.000015f, 0.000015f,
0.000014f, 0.000013f, 0.000013f, 0.000012f, 0.000012f, 0.000011f, 0.000011f, 0.00001f, 0.000009f, 0.000009f,
0.000008f, 0.000008f, 0.000007f, 0.000006f, 0.000006f, 0.000005f, 0.000005f, 0.000004f, 0.000003f, 0.000003f,
0.000002f, 0.000002f, 0.000001f, 0.0f, 0.0f, -0.000001f, -0.000001f, -0.000002f, -0.000003f, -0.000003f,
-0.000004f, -0.000004f, -0.000005f, -0.000005f, -0.000006f, -0.000006f, -0.000007f, -0.000008f, -0.000008f, -0.000009f,
-0.000009f, -0.00001f, -0.00001f, -0.000011f, -0.000011f, -0.000012f, -0.000012f, -0.000013f, -0.000013f, -0.000014f,
-0.000014f, -0.000015f, -0.000015f, -0.000016f, -0.000016f, -0.000017f, -0.000017f, -0.000018f, -0.000018f, -0.000019f,
-0.000019f, -0.00002f, -0.00002f, -0.000021f, -0.000021f, -0.000021f, -0.000022f, -0.000022f, -0.000023f, -0.000023f,
-0.000024f, -0.000024f, -0.000024f, -0.000025f, -0.000025f, -0.000026f, -0.000026f, -0.000026f, -0.000027f, -0.000027f,
-0.000027f, -0.000028f, -0.000028f, -0.000028f, -0.000029f, -0.000029f, -0.000029f, -0.00003f, -0.00003f, -0.00003f,
-0.000031f, -0.000031f, -0.000031f, -0.000031f, -0.000032f, -0.000032f, -0.000032f, -0.000032f, -0.000033f, -0.000033f,
-0.000033f, -0.000033f, -0.000033f, -0.000034f, -0.000034f, -0.000034f, -0.000034f, -0.000034f, -0.000035f, -0.000035f,
-0.000035f, -0.000035f, -0.000035f, -0.000036f, -0.000036f, -0.000036f, -0.000036f, -0.000036f, -0.000036f, -0.000036f,
-0.000036f, -0.000036f, -0.000036f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f,
-0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f,
-0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f, -0.000037f,
-0.000037f, -0.000037f, -0.000037f, -0.000036f, -0.000036f, -0.000036f, -0.000036f, -0.000036f, -0.000036f, -0.000036f,
-0.000036f, -0.000036f, -0.000036f, -0.000035f, -0.000035f, -0.000035f, -0.000035f, -0.000035f, -0.000035f, -0.000035f,
-0.000034f, -0.000034f, -0.000034f, -0.000034f, -0.000034f, -0.000033f, -0.000033f, -0.000033f, -0.000033f, -0.000033f,
-0.000033f, -0.000032f, -0.000032f, -0.000032f, -0.000032f, -0.000031f, -0.000031f, -0.000031f, -0.000031f, -0.000031f,
-0.00003f, -0.00003f, -0.00003f, -0.00003f, -0.000029f, -0.000029f, -0.000029f, -0.000028f, -0.000028f, -0.000028f,
-0.000028f, -0.000027f, -0.000027f, -0.000027f, -0.000027f, -0.000026f, -0.000026f, -0.000026f, -0.000025f, -0.000025f,
-0.000025f, -0.000025f, -0.000024f, -0.000024f, -0.000024f, -0.000023f, -0.000023f, -0.000023f, -0.000022f, -0.000022f,
-0.000022f, -0.000021f, -0.000021f, -0.000021f, -0.00002f, -0.00002f, -0.00002f, -0.000019f, -0.000019f, -0.000019f,
-0.000018f, -0.000018f, -0.000018f, -0.000017f, -0.000017f, -0.000017f, -0.000016f, -0.000016f, -0.000016f, -0.000015f,
-0.000015f, -0.000015f, -0.000014f, -0.000014f, -0.000014f, -0.000013f, -0.000013f, -0.000013f, -0.000012f, -0.000012f,
-0.000011f, -0.000011f, -0.000011f, -0.00001f, -0.00001f, -0.00001f, -0.000009f, -0.000009f, -0.000009f, -0.000008f,
-0.000008f, -0.000008f, -0.000007f, -0.000007f, -0.000006f, -0.000006f, -0.000006f, -0.000005f, -0.000005f, -0.000005f,
-0.000004f, -0.000004f, -0.000004f, -0.000003f, -0.000003f, -0.000003f, -0.000002f, -0.000002f, -0.000001f, -0.000001f,
-0.000001f, 0.0f, 0.0f, 0.0f, 0.000001f, 0.000001f, 0.000001f, 0.000002f, 0.000002f, 0.000002f,
0.000003f, 0.000003f, 0.000003f, 0.000004f, 0.000004f, 0.000005f, 0.000005f, 0.000005f, 0.000005f, 0.000006f,
0.000006f, 0.000007f, 0.000007f, 0.000007f, 0.000008f, 0.000008f, 0.000008f, 0.000008f, 0.000009f, 0.000009f,
0.00001f, 0.00001f, 0.00001f, 0.00001f, 0.000011f, 0.000011f, 0.000011f, 0.000012f, 0.000012f, 0.000012f,
0.000013f, 0.000013f, 0.000013f, 0.000014f, 0.000014f, 0.000014f, 0.000014f, 0.000015f, 0.000015f, 0.000015f,
0.000016f, 0.000016f, 0.000016f, 0.000017f, 0.000017f, 0.000017f, 0.000017f, 0.000018f, 0.000018f, 0.000018f,
0.000018f, 0.000019f, 0.000019f, 0.000019f, 0.00002f, 0.00002f, 0.00002f, 0.00002f, 0.000021f, 0.000021f,
0.000021f, 0.000021f, 0.000022f, 0.000022f, 0.000022f, 0.000022f, 0.000023f, 0.000023f, 0.000023f, 0.000023f,
0.000024f, 0.000024f, 0.000024f, 0.000024f, 0.000025f, 0.000025f, 0.000025f, 0.000025f, 0.000025f, 0.000026f,
0.000026f, 0.000026f, 0.000026f, 0.000026f, 0.000027f, 0.000027f, 0.000027f, 0.000027f, 0.000027f, 0.000028f,
0.000028f, 0.000028f, 0.000028f, 0.000028f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f, 0.000029f,
0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.00003f, 0.000031f, 0.000031f, 0.000031f, 0.000031f,
0.000031f, 0.000031f, 0.000031f, 0.000032f,
    };
   

    const float InputEQ_Dumbo[1024] = {
0.028111f, 0.213507f, 0.657978f, 1.0f, 0.637795f, -0.176356f, -0.561849f, -0.459486f, -0.311648f,
-0.118189f, 0.031135f, -0.03042f, -0.12044f, -0.133898f, -0.050246f, 0.050707f, -0.033172f, -0.122851f, -0.062503f,
-0.021965f, -0.030482f, -0.06226f, -0.063975f, -0.01404f, -0.0335f, -0.075808f, -0.079843f, -0.069457f, -0.030502f,
-0.017025f, -0.021172f, -0.029999f, -0.057507f, -0.043558f, -0.006435f, 0.022314f, 0.016747f, -0.024818f, -0.030353f,
-0.01984f, -0.009217f, -0.001744f, -0.02018f, -0.019241f, -0.011768f, -0.012172f, -0.010584f, -0.015443f, -0.007099f,
-0.003818f, -0.000884f, 0.005358f, 0.006361f, 0.025932f, 0.029719f, 0.021553f, 0.018405f, 0.004435f, 0.003726f,
0.002164f, -0.003489f, -0.00597f, -0.011978f, -0.006575f, -0.004278f, -0.002378f, -0.00362f, -0.010654f, -0.005742f,
-0.006424f, -0.003624f, 0.001162f, -0.001921f, 0.00036f, 0.000596f, 0.008174f, 0.009249f, 0.001092f, 0.005276f,
0.004485f, 0.001656f, -0.002608f, -0.007466f, -0.003294f, -0.001644f, -0.00071f, -0.002455f, -0.000208f, 0.005453f,
0.001297f, -0.002121f, -0.002214f, 0.00259f, 0.006326f, 0.005162f, 0.001049f, -0.007008f, -0.002411f, -0.002489f,
-0.011604f, -0.009148f, -0.008088f, -0.002841f, 0.00586f, 0.008047f, 0.008253f, 0.006698f, 0.008732f, 0.006481f,
0.002657f, 0.004556f, 0.006079f, 0.005471f, 0.001747f, 0.006931f, 0.010094f, 0.001419f, -0.000252f, 0.000547f,
0.001549f, 0.003375f, 0.001465f, 0.004067f, 0.009234f, 0.00726f, 0.001308f, 0.004419f, 0.008074f, 0.002933f,
0.000215f, 0.002046f, 0.004383f, 0.003369f, 0.00342f, 0.00397f, 0.002124f, 0.004115f, 0.003492f, 0.004125f,
0.006718f, 0.005009f, 0.002368f, -0.000903f, 0.005073f, 0.007172f, 0.000268f, 0.00262f, 0.003892f, 0.003769f,
0.003974f, 0.000995f, 0.000413f, 0.002722f, 0.005987f, 0.001902f, 0.001641f, 0.00186f, -0.002874f, 0.005886f,
0.007585f, 0.000496f, 0.000263f, 0.000959f, 0.005484f, 0.002336f, -0.000541f, 0.005483f, 0.004351f, 0.001451f,
0.000854f, 0.000887f, 0.003682f, 0.005169f, -0.000018f, -0.000217f, 0.007212f, 0.002256f, -0.001798f, 0.002205f,
0.004652f, 0.006072f, -0.0018f, -0.001072f, 0.006552f, 0.002605f, 0.001272f, 0.001819f, 0.003693f, 0.004805f,
0.000104f, -0.000361f, 0.002662f, 0.006234f, 0.003908f, -0.000451f, 0.002265f, 0.002775f, 0.000835f, 0.00186f,
0.004474f, 0.003478f, 0.000213f, 0.000965f, 0.003826f, 0.005081f, 0.000948f, -0.000469f, 0.001932f, 0.001617f,
0.004739f, 0.003339f, -0.000239f, 0.002563f, 0.001881f, 0.001158f, 0.002479f, 0.003181f, 0.002811f, -0.000599f,
0.001752f, 0.00463f, 0.000169f, 0.0017f, 0.005518f, 0.00088f, -0.001398f, 0.001286f, 0.005193f, 0.005333f,
-0.003249f, -0.001251f, 0.007813f, 0.002205f, -0.002937f, 0.001111f, 0.004476f, 0.002654f, -0.001706f, 0.001667f,
0.005941f, 0.000053f, -0.002799f, 0.003162f, 0.003694f, 0.00172f, 0.00174f, -0.000495f, 0.002739f, 0.003089f,
-0.001307f, 0.001221f, 0.002389f, 0.001935f, 0.000753f, -0.000846f, 0.001071f, 0.002245f, 0.003237f, -0.000695f,
-0.002485f, 0.00302f, 0.002013f, 0.000434f, 0.002693f, 0.002126f, -0.000141f, -0.00061f, 0.000973f, 0.00235f,
0.002862f, -0.001307f, -0.001168f, 0.00442f, 0.001358f, -0.001212f, 0.000993f, 0.001518f, 0.000841f, 0.000014f,
0.000846f, 0.000921f, 0.001602f, 0.000056f, -0.001405f, 0.001847f, 0.000634f, -0.000054f, 0.000594f, -0.00052f,
0.002343f, 0.000407f, -0.002671f, 0.001603f, 0.002831f, -0.000126f, -0.000902f, -0.001179f, 0.000775f, 0.003024f,
-0.001096f, -0.001148f, 0.002618f, 0.000146f, -0.001175f, -0.001043f, 0.000256f, 0.002416f, -0.000518f, -0.002326f,
0.001326f, 0.00299f, -0.002144f, -0.002609f, 0.002456f, 0.002313f, 0.000229f, -0.003783f, -0.001917f, 0.00535f,
0.001144f, -0.004956f, -0.001888f, 0.003267f, 0.002606f, -0.002659f, -0.003431f, 0.001306f, 0.002593f, -0.00191f,
-0.001207f, 0.000345f, -0.000294f, 0.001456f, -0.003006f, -0.001238f, 0.00302f, -0.002821f, -0.000898f, 0.001533f,
-0.000485f, -0.001309f, -0.003368f, 0.001618f, 0.003109f, -0.00247f, -0.002605f, -0.000058f, 0.000728f, -0.000716f,
-0.000164f, 0.000365f, -0.002278f, -0.001557f, 0.001148f, 0.000127f, -0.002044f, -0.001378f, 0.000054f, 0.000592f,
-0.0012f, -0.002675f, -0.000351f, 0.000457f, 0.000468f, -0.001071f, -0.002543f, -0.000419f, -0.001411f, 0.000135f,
0.000968f, -0.002694f, -0.00011f, -0.000346f, -0.002428f, 0.000101f, -0.000931f, -0.001295f, 0.000038f, -0.000445f,
-0.000404f, -0.001582f, -0.00267f, 0.000727f, 0.002011f, -0.00316f, -0.003977f, -0.000068f, 0.001615f, 0.000171f,
-0.003288f, -0.002059f, -0.000187f, -0.001122f, 0.000375f, -0.000264f, -0.001652f, -0.002299f, -0.002216f, 0.002745f,
0.001234f, -0.004749f, -0.002274f, 0.000359f, 0.000784f, -0.000569f, -0.002805f, 0.000288f, -0.001096f, -0.002355f,
0.000828f, -0.00281f, -0.001572f, 0.001363f, -0.001677f, -0.000143f, -0.001281f, -0.00237f, 0.000253f, -0.00087f,
-0.000921f, -0.001569f, -0.002086f, 0.000159f, 0.000415f, -0.000722f, -0.002479f, -0.001987f, 0.00003f, -0.001214f,
-0.00191f, 0.000254f, 0.000445f, -0.001906f, -0.002777f, -0.000918f, 0.001369f, -0.00071f, -0.003102f, -0.001015f,
-0.000539f, -0.000184f, 0.000547f, -0.001633f, -0.002471f, -0.001592f, -0.000089f, 0.000723f, -0.000813f, -0.002248f,
-0.000757f, 0.000724f, -0.001337f, -0.002012f, -0.001877f, -0.000982f, 0.002165f, 0.000021f, -0.003423f, -0.002692f,
-0.000372f, 0.001989f, 0.000329f, -0.003446f, -0.003037f, 0.000394f, 0.000087f, -0.000674f, 0.000343f, -0.00236f,
-0.002124f, 0.000659f, -0.000199f, -0.001546f, -0.001579f, -0.000274f, -0.001068f, -0.000862f, 0.001122f, -0.000318f,
-0.002813f, -0.003284f, 0.00128f, 0.002144f, -0.001939f, -0.001335f, -0.001777f, -0.000826f, 0.000742f, -0.001369f,
-0.000453f, -0.000226f, -0.001399f, -0.001553f, -0.000488f, 0.001197f, -0.000953f, -0.002777f, -0.000769f, 0.001558f,
-0.000704f, -0.003142f, 0.000597f, 0.001959f, -0.001755f, -0.003296f, -0.000255f, 0.001136f, -0.000859f, -0.000525f,
-0.001111f, -0.000996f, 0.000702f, -0.000807f, -0.001613f, -0.000721f, 0.000776f, -0.000124f, -0.002282f, -0.000688f,
0.000847f, 0.00055f, -0.002225f, -0.003483f, 0.000775f, 0.002935f, -0.000396f, -0.003679f, -0.000935f, 0.00262f,
0.000042f, -0.003087f, -0.001015f, 0.001915f, -0.000932f, -0.00248f, 0.000323f, 0.000863f, -0.000398f, -0.002375f,
-0.000004f, 0.002679f, -0.001064f, -0.002591f, -0.000941f, 0.001226f, 0.000755f, -0.002495f, -0.000096f, 0.001717f,
-0.001518f, -0.001513f, 0.000593f, -0.000049f, -0.000833f, -0.000082f, -0.000782f, -0.001047f, 0.000842f, 0.000756f,
-0.001153f, -0.001001f, -0.000128f, 0.000009f, 0.000932f, -0.000613f, -0.00203f, 0.000183f, 0.000566f, 0.00052f,
-0.000319f, -0.002318f, -0.000011f, 0.001863f, -0.000191f, -0.001842f, -0.000433f, 0.001084f, -0.000316f, -0.000606f,
0.000332f, -0.000031f, -0.000014f, 0.000102f, -0.000417f, -0.000286f, -0.00047f, -0.000795f, 0.001147f, 0.000592f,
-0.00209f, -0.000152f, 0.001335f, -0.000661f, -0.001147f, 0.000944f, 0.001289f, -0.001477f, -0.000759f, 0.001817f,
-0.000083f, -0.001685f, 0.000007f, 0.000399f, 0.000417f, 0.000978f, -0.001404f, -0.00143f, 0.00136f, 0.001037f,
-0.000202f, -0.001519f, -0.000081f, 0.001853f, -0.00043f, -0.000718f, 0.000551f, 0.001129f, 0.000392f, -0.002012f,
-0.000615f, 0.001904f, 0.000985f, -0.001353f, -0.000745f, 0.001284f, -0.000252f, -0.000376f, 0.0004f, -0.000179f,
0.001043f, -0.000366f, -0.001065f, 0.002228f, 0.001004f, -0.001912f, -0.000089f, 0.000567f, -0.000822f, 0.000349f,
0.00117f, 0.000522f, -0.000394f, -0.000779f, 0.00052f, -0.000034f, -0.000612f, 0.001487f, 0.001661f, -0.000083f,
-0.001002f, -0.000224f, 0.001001f, 0.000078f, -0.000884f, 0.000187f, 0.000958f, 0.000875f, 0.000312f, -0.000581f,
0.000132f, -0.000194f, -0.000745f, 0.002184f, 0.000897f, -0.002379f, 0.000995f, 0.002903f, 0.000029f, -0.002047f,
-0.000977f, 0.002379f, 0.001807f, -0.001509f, -0.000497f, 0.001872f, 0.000467f, -0.001821f, 0.000183f, 0.002561f,
-0.000388f, -0.002117f, 0.000969f, 0.002648f, 0.000535f, -0.001726f, 0.000058f, 0.00146f, -0.000281f, -0.000014f,
0.000286f, 0.000254f, 0.000948f, -0.000075f, 0.00034f, 0.000668f, -0.000756f, 0.000356f, 0.001744f, 0.000005f,
-0.000918f, 0.001292f, 0.001596f, -0.000686f, -0.001255f, 0.00108f, 0.002122f, -0.001632f, -0.00137f, 0.002747f,
0.001117f, -0.000917f, -0.000483f, 0.00021f, 0.001162f, 0.000266f, -0.000205f, 0.00076f, 0.001055f, -0.000104f,
-0.000497f, 0.001378f, 0.000968f, -0.001203f, -0.00068f, 0.00135f, 0.002126f, 0.000278f, -0.001933f, -0.000394f,
0.002045f, 0.000704f, -0.000107f, 0.001164f, 0.000185f, -0.001315f, -0.000093f, 0.00233f, 0.00135f, -0.00153f,
-0.000809f, 0.001579f, 0.001607f, -0.000651f, -0.000691f, 0.001126f, 0.000549f, -0.000259f, -0.000603f, 0.000877f,
0.002841f, -0.000399f, -0.002644f, 0.00095f, 0.002817f, -0.000136f, -0.001446f, 0.000818f, 0.001647f, 0.0001f,
-0.001427f, -0.000052f, 0.00174f, 0.000022f, -0.000362f, 0.001186f, 0.000477f, -0.000623f, 0.00052f, 0.001776f,
0.000372f, -0.001337f, -0.000838f, 0.001622f, 0.002716f, -0.000444f, -0.00161f, 0.00157f, 0.000994f, -0.001858f,
-0.000113f, 0.001862f, 0.001489f, 0.00004f, -0.002311f, 0.000284f, 0.003067f, -0.000585f, -0.002042f, 0.000469f,
0.00172f, 0.000189f, -0.000585f, 0.00183f, 0.000872f, -0.001828f, -0.000478f, 0.001739f, 0.002194f, -0.000397f,
-0.002465f, 0.000892f, 0.003123f, -0.000359f, -0.002039f, 0.000301f, 0.001542f, 0.000642f, -0.000595f, 0.000385f,
0.001553f, -0.000065f, -0.001284f, -0.000352f, 0.001228f, 0.00097f, -0.000641f, -0.000328f, 0.001224f, 0.000889f,
-0.000811f, 0.000307f, 0.001234f, -0.000863f, -0.000654f, 0.001236f, 0.001417f, -0.000244f, -0.001267f, 0.000409f,
0.00138f, 0.000349f, -0.000765f, -0.00013f, 0.001001f, 0.000653f, 0.00024f, -0.000692f, -0.0008f, 0.000658f,
0.001369f, 0.000881f, -0.000534f, -0.001147f, -0.000364f, 0.001564f, 0.001671f, -0.000719f, -0.0008f, -0.000029f,
0.000801f, 0.001164f, -0.000544f, -0.000804f, 0.000179f, 0.001026f, 0.00019f, -0.000406f, 0.001269f, -0.000041f,
-0.001335f, -0.000207f, 0.000329f, 0.00146f, 0.001095f, -0.00071f, -0.001273f, -0.000532f, 0.001002f, 0.001561f,
0.000237f, -0.001197f, -0.000391f, 0.001012f, 0.00077f, -0.000511f, -0.000451f, 0.001234f, 0.000264f, -0.001176f,
0.00063f, 0.001345f, -0.000536f, -0.000939f, 0.000885f, 0.000904f, -0.000679f, -0.000739f, 0.000448f, 0.000655f,
-0.000271f, 0.000314f, -0.00005f, -0.000906f, 0.000752f, 0.000428f, -0.000322f, 0.000755f, 0.000351f, -0.000602f,
-0.000376f, 0.000611f, 0.000527f, -0.000057f, -0.000019f, 0.000192f, 0.000366f, -0.000265f, -0.000061f, 0.000268f,
-0.000045f, 0.000115f, -0.000303f, 0.000546f, 0.000798f, -0.001156f, -0.000468f, 0.001267f, 0.000136f, -0.001362f,
-0.000461f, 0.00133f, 0.001476f, -0.0004f, -0.001731f, -0.000528f, 0.000999f, 0.000885f, -0.000523f, -0.000477f,
0.000709f, 0.000108f, -0.000005f, 0.000117f, -0.000156f, 0.000195f, -0.000471f, -0.000389f, 0.000452f, 0.000868f,
0.000765f, -0.000911f, -0.001413f, 0.000436f, 0.001527f, -0.000252f, -0.001433f, 0.000623f, 0.001406f, -0.000275f,
-0.001381f, -0.000188f, 0.001534f, 0.000185f, -0.001888f, -0.000575f, 0.001651f, 0.000954f, -0.000402f, -0.000714f,
-0.000817f, -0.000058f, 0.000447f, 0.000635f, 0.000141f, -0.000985f, -0.000088f, 0.001101f, -0.000277f, -0.00169f,
0.000575f, 0.00197f, -0.000197f, -0.001226f, -0.001149f, 0.000788f, 0.001809f, -0.000744f, -0.001186f, 0.000167f,
0.000954f, -0.000563f, -0.00132f, 0.001716f, 0.000649f, -0.001735f, -0.000313f, 0.00057f, 0.0006f, -0.000367f,
-0.00076f, 0.000416f, 0.000424f, -0.000572f, -0.000459f, 0.000518f, 0.000395f, 0.000006f, -0.000511f, -0.000572f,
0.000214f, -0.000373f, -0.00001f, 0.001255f, 0.000002f, -0.001681f, -0.000593f, 0.001588f, 0.000985f, -0.001675f,
-0.001938f, 0.001371f, 0.002212f, -0.000825f, -0.001728f, -0.000352f, 0.001292f, 0.000485f, -0.001673f, -0.000206f,
0.001333f, 0.000666f, -0.000193f, -0.000793f, 0.0f,
    };


    const float InputEQ_Train[1024] = {
0.000233f, 0.0038f, 0.028339f, 0.127109f, 0.377107f, 0.759622f, 1.0f, 0.690528f, -0.174587f,
-0.913483f, -0.848103f, -0.232885f, 0.085908f, -0.107568f, -0.26926f, -0.144196f, -0.048091f, -0.106871f, -0.102743f,
-0.03906f, -0.086603f, -0.13277f, -0.024232f, 0.055221f, -0.038219f, -0.093963f, -0.001923f, 0.007767f, -0.130391f,
-0.146279f, 0.025851f, 0.107817f, 0.008369f, -0.047835f, 0.014079f, 0.024564f, -0.043508f, -0.039484f, 0.032371f,
0.02917f, -0.029923f, -0.007693f, 0.074177f, 0.081774f, 0.018181f, -0.007138f, 0.016726f, 0.018796f, -0.002937f,
-0.000309f, 0.018158f, 0.015521f, 0.004552f, 0.012447f, 0.021544f, 0.008554f, -0.0072f, -0.002903f, 0.006336f,
0.003181f, 0.001755f, 0.012706f, 0.016854f, 0.004326f, -0.002318f, 0.007905f, 0.011592f, -0.002912f, -0.012981f,
-0.006191f, -0.000665f, -0.005717f, -0.007091f, -0.000789f, -0.000784f, -0.008738f, -0.00988f, 0.000683f, 0.01261f,
0.017877f, 0.016038f, 0.007423f, -0.005737f, -0.01619f, -0.01928f, -0.019005f, -0.019228f, -0.01617f, -0.007686f,
0.000029f, 0.003598f, 0.007783f, 0.012719f, 0.011386f, 0.004193f, -0.000966f, -0.003978f, -0.010423f, -0.016861f,
-0.015397f, -0.008487f, -0.003662f, 0.000095f, 0.00644f, 0.010952f, 0.009901f, 0.008947f, 0.011571f, 0.01259f,
0.011157f, 0.012744f, 0.014324f, 0.007813f, -0.002407f, -0.006265f, -0.006478f, -0.01004f, -0.011683f, -0.005293f,
0.001094f, -0.000237f, -0.001096f, 0.006965f, 0.015033f, 0.011542f, 0.003252f, 0.004576f, 0.013488f, 0.015336f,
0.007235f, 0.000967f, 0.001428f, 0.00071f, -0.003693f, -0.004215f, -0.000435f, -0.000718f, -0.003653f, 0.000566f,
0.008656f, 0.007403f, -0.001377f, -0.003047f, 0.003702f, 0.006275f, 0.001523f, -0.001486f, 0.000842f, 0.003246f,
0.002645f, 0.000802f, -0.000296f, 0.000729f, 0.003651f, 0.004293f, -0.000232f, -0.004253f, -0.000587f, 0.0062f,
0.005329f, -0.002024f, -0.004118f, 0.001595f, 0.005104f, 0.00144f, -0.002262f, 0.000292f, 0.004785f, 0.003462f,
-0.00242f, -0.003237f, 0.003709f, 0.007542f, 0.000889f, -0.006085f, -0.001957f, 0.006262f, 0.005518f, -0.001683f,
-0.003716f, 0.001253f, 0.005486f, 0.003861f, -0.001422f, -0.003912f, 0.000027f, 0.005146f, 0.003865f, -0.001153f,
-0.00144f, 0.002097f, 0.002084f, -0.000469f, 0.000797f, 0.003829f, 0.002335f, -0.001098f, -0.000092f, 0.002867f,
0.002009f, -0.000011f, 0.001481f, 0.002801f, 0.000058f, -0.00151f, 0.001965f, 0.003896f, -0.000141f, -0.002903f,
0.000882f, 0.004388f, 0.001863f, -0.001297f, -0.000057f, 0.001747f, 0.001151f, 0.001264f, 0.002322f, 0.000836f,
-0.000945f, 0.001338f, 0.003466f, 0.000233f, -0.002567f, 0.001086f, 0.004537f, 0.001358f, -0.001644f, 0.001309f,
0.003021f, -0.000833f, -0.001485f, 0.004291f, 0.005028f, -0.002799f, -0.004928f, 0.003981f, 0.00789f, -0.001178f,
-0.007244f, 0.000029f, 0.007123f, 0.003489f, -0.001404f, -0.000503f, -0.000355f, -0.001841f, 0.00184f, 0.005938f,
0.001206f, -0.004519f, 0.000074f, 0.005827f, 0.00059f, -0.005843f, -0.000778f, 0.006788f, 0.004018f, -0.003004f,
-0.002952f, 0.001793f, 0.002899f, -0.000173f, -0.001791f, 0.000808f, 0.003285f, 0.000611f, -0.002807f, 0.000579f,
0.005261f, 0.00095f, -0.005197f, -0.000124f, 0.007391f, 0.001909f, -0.006635f, -0.001377f, 0.007152f, 0.002191f,
-0.005405f, -0.000789f, 0.004573f, -0.000591f, -0.003141f, 0.003976f, 0.004846f, -0.004133f, -0.004629f, 0.004174f,
0.003054f, -0.005304f, -0.001301f, 0.008274f, 0.002735f, -0.008249f, -0.00304f, 0.007655f, 0.00279f, -0.006595f,
-0.00133f, 0.007139f, 0.001641f, -0.006501f, -0.001925f, 0.005377f, 0.002266f, -0.003454f, -0.00149f, 0.002674f,
0.001796f, -0.000827f, -0.000972f, -0.0003f, -0.000305f, 0.000178f, 0.001046f, 0.000637f, -0.000979f, -0.001265f,
0.001173f, 0.003061f, 0.000486f, -0.003493f, -0.002332f, 0.0027f, 0.003934f, -0.000118f, -0.003253f, -0.002093f,
0.000442f, 0.001392f, 0.000976f, 0.000188f, -0.000644f, -0.001187f, -0.00102f, -0.000139f, 0.000932f, 0.001157f,
-0.000322f, -0.00235f, -0.002048f, 0.000884f, 0.002478f, 0.000262f, -0.002319f, -0.001307f, 0.001276f, 0.001103f,
-0.001153f, -0.001298f, 0.001079f, 0.001811f, -0.000738f, -0.002423f, -0.000329f, 0.001482f, -0.000752f, -0.002489f,
0.000746f, 0.00313f, -0.001059f, -0.004592f, -0.000074f, 0.004245f, -0.000401f, -0.004799f, 0.000635f, 0.005236f,
-0.00146f, -0.007257f, -0.000224f, 0.007247f, 0.001852f, -0.006096f, -0.003721f, 0.002206f, 0.002104f, -0.000016f,
0.000237f, -0.000878f, -0.003143f, -0.001131f, 0.002631f, 0.001058f, -0.002827f, -0.001454f, 0.002036f, 0.000367f,
-0.002943f, -0.00099f, 0.002236f, 0.000021f, -0.003282f, -0.000891f, 0.0028f, 0.000705f, -0.003292f, -0.001869f,
0.002101f, 0.001389f, -0.002299f, -0.002172f, 0.001086f, 0.001487f, -0.000803f, -0.001047f, -0.000021f, -0.001236f,
-0.002038f, 0.00064f, 0.001908f, -0.001548f, -0.003096f, 0.000857f, 0.002485f, -0.001849f, -0.003537f, 0.000911f,
0.002475f, -0.001953f, -0.003167f, 0.001297f, 0.002053f, -0.002574f, -0.002928f, 0.002029f, 0.002489f, -0.002328f,
-0.00301f, 0.001289f, 0.002252f, -0.001345f, -0.003081f, -0.001194f, 0.000771f, 0.001232f, 0.00059f, -0.001228f,
-0.002733f, -0.001259f, 0.00185f, 0.001588f, -0.002355f, -0.003487f, 0.000829f, 0.003544f, -0.000447f, -0.004585f,
-0.001623f, 0.003416f, 0.001938f, -0.003326f, -0.003492f, 0.001295f, 0.002976f, -0.000678f, -0.003384f, -0.001175f,
0.00202f, 0.001165f, -0.002552f, -0.003576f, 0.000158f, 0.003463f, 0.000846f, -0.004097f, -0.003251f, 0.002275f,
0.003365f, -0.001551f, -0.004413f, -0.001602f, 0.001959f, 0.002299f, 0.000022f, -0.002856f, -0.003268f, 0.000257f,
0.003126f, 0.000898f, -0.002258f, -0.001253f, 0.000164f, -0.001711f, -0.001785f, 0.002448f, 0.00326f, -0.002557f,
-0.005372f, 0.000192f, 0.004636f, 0.00063f, -0.004135f, -0.001878f, 0.001896f, 0.000683f, -0.001425f, -0.000314f,
0.000111f, -0.001639f, -0.00089f, 0.001697f, 0.000435f, -0.002508f, -0.000773f, 0.002331f, 0.000101f, -0.003405f,
-0.001331f, 0.002302f, 0.001102f, -0.001763f, -0.001609f, -0.000756f, -0.001002f, 0.000308f, 0.002268f, 0.000557f,
-0.003087f, -0.002703f, 0.001193f, 0.00238f, -0.000614f, -0.002618f, -0.000661f, 0.001431f, 0.000025f, -0.001745f,
-0.000053f, 0.001768f, -0.000398f, -0.002727f, -0.00072f, 0.001725f, 0.000224f, -0.001642f, -0.000398f, 0.000682f,
-0.000504f, -0.000819f, 0.000438f, 0.000215f, -0.001044f, -0.00052f, 0.000452f, -0.000481f, -0.001187f, 0.000304f,
0.001303f, -0.000171f, -0.001692f, -0.001111f, 0.000467f, 0.001135f, -0.000007f, -0.001839f, -0.001214f, 0.001985f,
0.002357f, -0.002031f, -0.004146f, 0.000164f, 0.003751f, 0.00093f, -0.00252f, -0.001266f, 0.000463f, -0.000398f,
0.000028f, 0.001774f, -0.000205f, -0.003345f, -0.000613f, 0.00368f, 0.000549f, -0.004501f, -0.000854f, 0.004992f,
0.000912f, -0.006024f, -0.002266f, 0.005451f, 0.002849f, -0.004529f, -0.003099f, 0.002771f, 0.001582f, -0.002488f,
-0.000495f, 0.002395f, -0.000759f, -0.003275f, 0.000762f, 0.003585f, -0.000359f, -0.003292f, -0.000275f, 0.001817f,
-0.000343f, -0.000839f, 0.001178f, 0.000148f, -0.002175f, -0.000069f, 0.002473f, -0.000634f, -0.003608f, 0.000235f,
0.004153f, 0.000746f, -0.003592f, -0.001385f, 0.002329f, 0.001206f, -0.001156f, -0.000478f, 0.000528f, -0.000156f,
-0.000217f, 0.00042f, -0.000286f, -0.000917f, 0.000217f, 0.000786f, -0.000236f, -0.000206f, 0.000649f, -0.00047f,
-0.001778f, -0.00008f, 0.001875f, 0.000651f, -0.001083f, -0.000477f, 0.000503f, 0.000329f, 0.000004f, -0.000469f,
-0.000767f, 0.000648f, 0.001747f, -0.000666f, -0.002839f, 0.00024f, 0.003655f, 0.000623f, -0.003879f, -0.001762f,
0.003255f, 0.0028f, -0.001708f, -0.003039f, -0.000059f, 0.002477f, 0.001579f, -0.001194f, -0.002291f, -0.000269f,
0.002097f, 0.001447f, -0.000969f, -0.001411f, 0.000179f, 0.000845f, -0.000026f, -0.000473f, 0.000335f, 0.001101f,
0.000313f, -0.001398f, -0.001259f, 0.001192f, 0.002072f, -0.000293f, -0.001655f, 0.000212f, 0.001288f, -0.000202f,
-0.000612f, 0.000665f, 0.000334f, -0.000804f, 0.000104f, 0.000948f, -0.000351f, -0.000558f, 0.001166f, 0.000441f,
-0.002087f, -0.000664f, 0.002988f, 0.001734f, -0.002589f, -0.002117f, 0.002022f, 0.002414f, -0.000623f, -0.001227f,
0.000314f, -0.000056f, -0.000998f, 0.00069f, 0.002388f, 0.00051f, -0.001936f, -0.000776f, 0.001295f, 0.000169f,
-0.001411f, 0.000443f, 0.002309f, -0.000028f, -0.002537f, -0.0003f, 0.002607f, 0.000793f, -0.001973f, -0.000398f,
0.001885f, 0.000102f, -0.001637f, 0.000983f, 0.002734f, -0.000886f, -0.003516f, 0.0002f, 0.0037f, 0.001028f,
-0.002133f, -0.00048f, 0.001401f, -0.000033f, -0.00079f, 0.000687f, 0.000573f, -0.001112f, -0.000521f, 0.001482f,
0.001114f, -0.000764f, -0.000944f, 0.000217f, 0.000734f, 0.000605f, 0.000411f, 0.000033f, -0.000313f, -0.000217f,
0.000322f, 0.00098f, 0.000656f, -0.001126f, -0.001758f, 0.000885f, 0.003099f, 0.000721f, -0.00253f, -0.001168f,
0.001796f, 0.000911f, -0.00129f, -0.000256f, 0.001468f, 0.000398f, -0.00088f, -0.000053f, 0.000509f, -0.00009f,
0.000223f, 0.000949f, 0.000314f, -0.000336f, 0.000051f, -0.000121f, -0.000416f, 0.000898f, 0.001467f, -0.000714f,
-0.001592f, 0.000998f, 0.001824f, -0.000962f, -0.001322f, 0.001784f, 0.001547f, -0.002261f, -0.002135f, 0.001899f,
0.002395f, -0.000675f, -0.001102f, 0.000617f, 0.000112f, -0.0007f, 0.00098f, 0.001373f, -0.001326f, -0.001539f,
0.002122f, 0.002627f, -0.00169f, -0.003123f, 0.000953f, 0.003493f, 0.00079f, -0.002286f, -0.001653f, 0.00093f,
0.002184f, 0.000778f, -0.001652f, -0.001337f, 0.001828f, 0.002235f, -0.00157f, -0.002489f, 0.001733f, 0.00275f,
-0.001943f, -0.002905f, 0.002333f, 0.003738f, -0.001007f, -0.002552f, 0.000334f, 0.000111f, -0.001422f, 0.002027f,
0.00442f, -0.001192f, -0.005626f, -0.000333f, 0.004737f, 0.000739f, -0.002839f, 0.001f, 0.002539f, -0.00246f,
-0.002833f, 0.003615f, 0.003978f, -0.003244f, -0.004355f, 0.002364f, 0.004056f, -0.001123f, -0.002441f, 0.00124f,
0.00156f, -0.001286f, -0.000825f, 0.001397f, 0.00032f, -0.001274f, 0.000749f, 0.002314f, -0.000694f, -0.003153f,
0.000133f, 0.003902f, 0.001286f, -0.00354f, -0.002399f, 0.002583f, 0.00312f, -0.000869f, -0.00249f, -0.000296f,
0.001217f, 0.000666f, 0.000208f, 0.000053f, -0.000464f, -0.000281f, 0.000486f, 0.000168f, -0.000291f, 0.000806f,
0.001203f, -0.000798f, -0.001549f, 0.000757f, 0.001601f, -0.000531f, -0.000774f, 0.001263f, 0.000319f, -0.002303f,
-0.000375f, 0.003398f, 0.001389f, -0.003331f, -0.002116f, 0.002597f, 0.002321f, -0.001275f, -0.001112f, 0.000993f,
-0.000167f, -0.001328f, 0.001371f, 0.002338f, -0.001981f, -0.003449f, 0.002213f, 0.004753f, -0.001482f, -0.005029f,
0.001053f, 0.004918f, -0.001003f, -0.00476f, 0.001334f, 0.005144f, -0.001237f, -0.00569f, 0.000443f, 0.005924f,
0.001166f, -0.004711f, -0.001972f, 0.002922f, 0.001471f, -0.001664f, 0.000034f, 0.002063f, -0.000679f, -0.002827f,
0.000495f, 0.003267f, 0.000271f, -0.002562f, -0.000056f, 0.002257f, -0.000181f, -0.002089f, 0.000297f, 0.001882f,
-0.000306f, -0.001422f, 0.000659f, 0.001184f, -0.001199f, -0.00136f, 0.001735f, 0.002152f, -0.001525f, -0.002471f,
0.00158f, 0.002977f, -0.001535f, -0.00352f, 0.001302f, 0.003909f, -0.000875f, -0.003835f, 0.00076f, 0.003905f,
-0.00032f, -0.00363f, -0.000381f, 0.002443f, 0.000292f, -0.001197f, 0.000667f, 0.000922f, -0.001282f, -0.000995f,
0.001422f, 0.000934f, -0.001408f, -0.000665f, 0.001587f, 0.00059f, -0.001585f, -0.000324f, 0.001803f, 0.000193f,
-0.002144f, -0.000373f, 0.002318f, 0.000796f, -0.001916f, -0.000619f, 0.001877f, 0.000441f, -0.002303f, -0.001125f,
0.002005f, 0.001957f, -0.000608f, -0.001597f, -0.000543f, 0.00029f, 0.000379f, 0.000519f, 0.00041f, -0.000456f,
-0.000941f, 0.000133f, 0.001247f, 0.000237f, -0.001402f, -0.000726f, 0.001008f, 0.000738f, -0.0003f, 0.000305f,
0.000577f, -0.001106f, -0.00134f, 0.00128f, 0.002025f, -0.00095f, -0.002411f, 0.000201f, 0.002271f, 0.000773f,
-0.001355f, -0.001377f, 0.000026f, 0.001368f, 0.0f,
    };
    

//R5.00 Grandma
    const float InputEQ_Grandma[1024] = {
0.004662f, -0.046295f, -0.062679f, -0.075526f, -0.113891f, -0.12423f, -0.134925f, -0.133836f, -0.00485f, 0.465889f,
1.0f, 0.982366f, 0.435691f, -0.094779f, -0.244252f, -0.187143f, -0.131123f, -0.04981f, -0.031105f, -0.052407f,
-0.044181f, -0.050311f, -0.042882f, -0.018993f, 0.006215f, 0.00953f, -0.007329f, 0.006063f, -0.0081f, -0.040861f,
-0.006501f, 0.014872f, -0.015871f, -0.012376f, 0.010115f, -0.012893f, -0.036059f, -0.000119f, 0.014486f, -0.011711f,
-0.005932f, 0.005597f, -0.006276f, -0.020436f, -0.004981f, 0.011929f, -0.001057f, -0.017299f, -0.008933f, 0.00408f,
-0.016443f, -0.00754f, 0.018645f, -0.000558f, -0.007504f, 0.003904f, -0.000773f, -0.0097f, 0.000455f, 0.014238f,
-0.010053f, -0.02644f, 0.000658f, -0.003712f, -0.010011f, 0.004213f, -0.003209f, -0.00116f, -0.001359f, -0.007783f,
0.000898f, 0.018973f, -0.00575f, -0.021436f, 0.01806f, 0.002501f, -0.026884f, 0.00666f, 0.013766f, -0.013998f,
-0.008498f, -0.003456f, -0.005237f, 0.00927f, -0.00593f, -0.015272f, 0.013986f, 0.007635f, -0.018729f, -0.011564f,
0.026339f, 0.011434f, -0.046154f, 0.00077f, 0.037017f, -0.028188f, -0.025459f, 0.034963f, 0.006758f, -0.035521f,
0.00984f, 0.014895f, -0.006621f, 0.00073f, -0.01244f, 0.004907f, 0.000725f, -0.015786f, 0.001638f, 0.008234f,
-0.002334f, -0.015346f, 0.005738f, 0.004653f, -0.01108f, 0.010926f, 0.000654f, -0.012488f, 0.004378f, 0.003599f,
-0.003349f, 0.00002f, 0.001048f, -0.005053f, -0.001502f, -0.000295f, 0.000307f, -0.001425f, -0.005908f, 0.007134f,
-0.00098f, -0.009518f, 0.005955f, 0.003568f, -0.00701f, -0.000347f, 0.004167f, -0.003441f, -0.005925f, 0.004845f,
0.005868f, -0.006242f, -0.003369f, 0.005393f, 0.00195f, -0.005706f, -0.002034f, 0.006122f, -0.000094f, -0.008125f,
0.001294f, 0.006358f, -0.002521f, -0.006056f, 0.004716f, 0.002984f, -0.00617f, -0.000943f, 0.003945f, 0.003077f,
-0.006103f, -0.002816f, 0.011075f, -0.002589f, -0.009788f, 0.009511f, 0.003845f, -0.010033f, 0.0014f, 0.006598f,
-0.005058f, -0.002509f, 0.005852f, -0.002155f, -0.003337f, 0.004647f, -0.000734f, -0.003451f, 0.004132f, 0.002495f,
-0.005809f, 0.000217f, 0.006832f, -0.002643f, -0.003405f, 0.0032f, -0.000412f, -0.001023f, 0.001945f, -0.001283f,
0.00009f, 0.002237f, -0.002196f, 0.000014f, 0.004204f, -0.002003f, -0.002368f, 0.002448f, 0.001412f, -0.001992f,
-0.00173f, 0.002505f, 0.00157f, -0.001303f, -0.001307f, 0.002364f, 0.00128f, -0.001649f, 0.000728f, 0.000848f,
-0.000174f, -0.00001f, -0.000998f, 0.001169f, 0.000891f, -0.002196f, 0.001483f, 0.000471f, -0.001019f, 0.001372f,
0.000266f, -0.000148f, 0.000306f, 0.001045f, -0.000455f, -0.000677f, 0.00216f, -0.000611f, -0.001818f, 0.001311f,
0.000575f, -0.000437f, -0.000294f, 0.000415f, 0.000801f, 0.000087f, -0.000431f, 0.000516f, 0.001339f, -0.000433f,
-0.001057f, 0.000747f, 0.001164f, -0.000944f, -0.0006f, 0.001664f, -0.000486f, -0.001063f, 0.001473f, 0.000368f,
-0.001111f, 0.000627f, 0.001214f, -0.001317f, 0.000499f, 0.00114f, -0.001221f, 0.000596f, 0.000655f, -0.000384f,
-0.000224f, 0.000023f, 0.000987f, -0.00026f, -0.000361f, 0.000671f, -0.000501f, 0.000347f, 0.000774f, -0.000756f,
0.000155f, 0.00046f, -0.000505f, 0.00067f, 0.000192f, -0.000645f, 0.000747f, -0.000141f, -0.000313f, 0.001015f,
-0.000375f, -0.000594f, 0.000948f, 0.000189f, -0.000881f, 0.000575f, 0.000742f, -0.000688f, -0.000082f, 0.000511f,
0.000124f, -0.0001f, -0.000273f, 0.000358f, 0.000386f, -0.000428f, 0.000062f, 0.000339f, -0.00002f, 0.000002f,
0.000114f, 0.000003f, 0.000191f, 0.000083f, -0.000286f, 0.000255f, 0.000483f, -0.000383f, -0.000315f, 0.000711f,
-0.00002f, -0.000413f, 0.000361f, 0.000114f, -0.000085f, -0.000062f, 0.000284f, 0.000174f, -0.000558f, 0.000469f,
0.000357f, -0.0006f, 0.000195f, 0.000418f, -0.000102f, -0.000302f, 0.000278f, 0.000391f, -0.000372f, -0.000112f,
0.000425f, 0.000086f, -0.000309f, -0.000069f, 0.000522f, 0.000004f, -0.00054f, 0.000342f, 0.000445f, -0.000379f,
-0.000141f, 0.000369f, 0.000105f, -0.000215f, 0.000015f, 0.000219f, -0.00004f, -0.000042f, 0.000098f, 0.00004f,
0.000054f, -0.000079f, 0.000052f, 0.000141f, -0.000075f, 0.000092f, -0.000007f, -0.00007f, 0.00018f, 0.000012f,
-0.000093f, 0.000109f, 0.000003f, 0.000001f, 0.00008f, -0.000024f, 0.000055f, 0.000027f, 0.000005f, 0.000009f,
0.00003f, 0.000094f, -0.000026f, -0.000126f, 0.000215f, 0.000095f, -0.000299f, 0.000203f, 0.000186f, -0.000266f,
0.000135f, 0.000121f, -0.000196f, 0.000162f, 0.000073f, -0.000158f, 0.000108f, 0.000113f, -0.000126f, -0.000004f,
0.000189f, -0.000051f, -0.000092f, 0.000093f, 0.000041f, 0.000014f, -0.000009f, -0.000045f, 0.00013f, 0.000045f,
-0.000203f, 0.000121f, 0.00022f, -0.000221f, -0.000062f, 0.000247f, -0.000036f, -0.000116f, 0.000094f, 0.00005f,
-0.000037f, 0.000007f, 0.000018f, 0.000039f, 0.000021f, -0.000048f, 0.000025f, 0.000072f, -0.000034f, 0.0f,
0.000044f, -0.000012f, 0.000024f, 0.000019f, -0.000034f, 0.000038f, 0.000059f, -0.000062f, 0.000001f, 0.000092f,
-0.000028f, -0.000051f, 0.000081f, 0.000026f, -0.000074f, 0.000046f, 0.000051f, -0.000032f, 0.000012f, 0.000006f,
0.000017f, 0.000033f, -0.00005f, 0.000023f, 0.000076f, -0.000065f, -0.000015f, 0.000081f, -0.000003f, -0.000048f,
0.000036f, 0.000046f, -0.000041f, 0.000002f, 0.000038f, 0.000001f, 0.000005f, -0.000015f, 0.000015f, 0.000042f,
-0.00003f, 0.000002f, 0.00003f, -0.000009f, 0.000008f, 0.000002f, 0.000009f, 0.000015f, -0.000004f, -0.000009f,
0.000024f, 0.000029f, -0.000041f, -0.000007f, 0.000076f, -0.000026f, -0.000049f, 0.000062f, 0.000011f, -0.000031f,
0.00002f, 0.000014f, -0.000014f, 0.00001f, 0.000024f, -0.000023f, 0.000007f, 0.000031f, -0.000028f, 0.000011f,
0.000027f, -0.000021f, 0.000002f, 0.000021f, 0.000001f, -0.000007f, 0.000004f, 0.000013f, -0.000001f, 0.000003f,
0.00001f, -0.000012f, 0.000009f, 0.000022f, -0.000014f, -0.000009f, 0.000022f, 0.00001f, -0.000019f, 0.000003f,
0.00003f, -0.000013f, -0.000015f, 0.000026f, 0.000006f, -0.000012f, -0.000002f, 0.000018f, 0.000006f, -0.000017f,
0.00001f, 0.00001f, -0.000003f, 0.000004f, -0.000001f, 0.0f, 0.00001f, 0.0f, -0.000004f, 0.000004f,
0.00001f, -0.000002f, -0.000007f, 0.000014f, 0.000003f, -0.00001f, 0.000007f, 0.000009f, -0.000003f, -0.000002f,
0.000004f, 0.000007f, 0.0f, -0.000003f, 0.000004f, 0.000003f, 0.000001f, 0.0f, -0.000001f, 0.000006f,
0.000001f, -0.000002f, 0.000005f, 0.000002f, 0.0f, 0.000001f, 0.000004f, 0.000001f, -0.000001f, 0.000003f,
0.000001f, 0.000001f, 0.000003f, -0.000001f, 0.000003f, 0.000001f, -0.000002f, 0.000007f, -0.000001f, -0.000004f,
0.000008f, 0.000003f, -0.000009f, 0.000003f, 0.000011f, -0.000007f, -0.000003f, 0.00001f, -0.000001f, -0.000002f,
0.000003f, 0.000002f, 0.000001f, -0.000001f, 0.000002f, 0.000001f, 0.000001f, -0.000001f, 0.000001f, 0.000005f,
-0.000004f, 0.0f, 0.000006f, -0.000004f, 0.0f, 0.000005f, -0.000001f, -0.000002f, 0.000002f, 0.000004f,
0.0f, -0.000004f, 0.000003f, 0.000006f, -0.000005f, -0.000002f, 0.000007f, -0.000001f, -0.000004f, 0.000002f,
0.000004f, -0.000002f, -0.000002f, 0.000004f, 0.0f, -0.000002f, 0.000002f, 0.000001f, 0.0f, 0.000002f,
-0.000001f, 0.0f, 0.000004f, -0.000002f, -0.000001f, 0.000003f, 0.0f, 0.0f, 0.000001f, 0.0f,
0.000001f, 0.000001f, 0.0f, 0.0f, 0.000001f, 0.000001f, -0.000001f, 0.000001f, 0.000001f, 0.0f,
0.0f, 0.000001f, 0.000002f, -0.000001f, -0.000001f, 0.000003f, 0.0f, -0.000001f, 0.000001f, 0.0f,
0.0f, 0.000001f, 0.0f, -0.000001f, 0.000002f, 0.000001f, -0.000002f, 0.000001f, 0.000001f, -0.000001f,
0.000001f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.000001f, 0.0f, -0.000001f, 0.000001f,
0.000001f, -0.000001f, 0.0f, 0.000001f, 0.0f, 0.0f, 0.0f, 0.000001f, 0.000001f, 0.0f,
-0.000001f, 0.000001f, 0.000001f, -0.000001f, -0.000001f, 0.000002f, 0.0f, -0.000001f, 0.0f, 0.000001f,
0.0f, -0.000001f, 0.000001f, 0.000001f, -0.000001f, 0.0f, 0.000001f, 0.0f, -0.000001f, 0.0f,
0.000001f, -0.000001f, 0.0f, 0.000001f, 0.0f, 0.0f, 0.000001f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.000001f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
-0.000001f, 0.0f, 0.000001f, 0.0f, 0.0f, 0.000001f, 0.0f, -0.000001f, 0.0f, 0.000001f,
0.0f, 0.0f, 0.000001f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f,
    };

        /*
    const float InputEQ_Bassman[1024] = {
        0.001654f, 0.019915f, 0.105672f, 0.318271f, 0.571688f, 0.535999f, -0.031103f, -0.778717f, -1.0f,
-0.519032f, 0.123726f, 0.412484f, 0.292738f, -0.000247f, -0.140849f, 0.013559f, 0.203891f, 0.145332f, -0.02319f,
-0.041948f, 0.010796f, -0.045815f, -0.117653f, -0.059334f, 0.031077f, 0.032449f, 0.003246f, -0.006551f, -0.027382f,
-0.019938f, 0.048736f, 0.069517f, -0.015842f, -0.07376f, -0.023991f, 0.023147f, 0.001896f, -0.009644f, 0.013207f,
0.009628f, -0.006615f, 0.012914f, 0.024449f, -0.010106f, -0.02906f, -0.002998f, 0.005441f, -0.01802f, -0.017698f,
0.002256f, -0.005477f, -0.022585f, -0.011726f, 0.001304f, -0.008452f, -0.013936f, -0.006603f, -0.013524f, -0.02642f,
-0.01545f, 0.003201f, 0.001056f, -0.005467f, 0.001592f, 0.004114f, -0.0038f, -0.001518f, 0.008804f, 0.007527f,
0.000838f, 0.002113f, 0.002123f, -0.003811f, -0.002999f, 0.003111f, 0.001598f, -0.001457f, 0.003917f, 0.006933f,
0.000219f, -0.00389f, -0.001359f, -0.002742f, -0.006561f, -0.003832f, -0.000273f, -0.002535f, -0.002757f, 0.001768f,
0.001723f, -0.002449f, -0.001468f, 0.002726f, 0.00272f, 0.000352f, -0.001295f, -0.004411f, -0.006998f, -0.004584f,
-0.000495f, 0.000435f, 0.000922f, 0.004101f, 0.006524f, 0.003916f, -0.001615f, -0.003572f, -0.00001f, 0.003298f,
0.001933f, -0.000299f, 0.001421f, 0.004845f, 0.005375f, 0.003066f, 0.000526f, -0.000772f, -0.000525f, 0.000293f,
0.000576f, 0.001416f, 0.003719f, 0.004484f, 0.001342f, -0.001547f, 0.000115f, 0.00281f, 0.002525f, 0.002251f,
0.003403f, 0.001828f, -0.001673f, -0.001489f, 0.001772f, 0.003577f, 0.003788f, 0.003739f, 0.002286f, 0.000129f,
0.001135f, 0.004814f, 0.004681f, 0.000021f, -0.001507f, 0.001091f, 0.001373f, 0.00062f, 0.002925f, 0.00308f,
-0.001087f, -0.001222f, 0.002893f, 0.001559f, -0.002192f, 0.001631f, 0.005716f, 0.00031f, -0.004171f, 0.000308f,
0.003291f, 0.00088f, 0.00091f, 0.001742f, -0.001411f, -0.002548f, 0.00146f, 0.003395f, 0.000782f, -0.000435f,
0.001086f, 0.000376f, -0.002107f, -0.00024f, 0.004384f, 0.00339f, -0.002132f, -0.003227f, -0.000015f, 0.000891f,
0.000541f, 0.002555f, 0.003274f, 0.000014f, -0.002262f, -0.000419f, 0.001243f, -0.000271f, -0.000731f, 0.00219f,
0.00253f, -0.001481f, -0.001876f, 0.002421f, 0.002939f, -0.000369f, -0.000557f, 0.000541f, -0.001907f, -0.002793f,
0.002556f, 0.005872f, 0.000782f, -0.003683f, -0.001027f, 0.001085f, -0.000109f, 0.002154f, 0.004854f, -0.000033f,
-0.005735f, -0.002276f, 0.003517f, 0.002099f, -0.000821f, 0.001201f, 0.002033f, -0.001612f, -0.001929f, 0.002747f,
0.003219f, -0.001724f, -0.002763f, 0.000674f, 0.000548f, -0.001139f, 0.002799f, 0.006084f, 0.000174f, -0.005987f,
-0.002575f, 0.002081f, 0.001111f, 0.001886f, 0.004488f, 0.00012f, -0.005613f, -0.001977f, 0.003791f, 0.001917f,
-0.000903f, 0.001212f, 0.001348f, -0.002309f, -0.001545f, 0.003237f, 0.003123f, -0.001049f, -0.001764f, -0.000308f,
-0.001187f, -0.000832f, 0.003304f, 0.004499f, -0.000464f, -0.004065f, -0.001866f, 0.001097f, 0.001601f, 0.002098f,
0.002654f, 0.000445f, -0.002862f, -0.00267f, 0.000001f, 0.000887f, 0.00091f, 0.00196f, 0.001196f, -0.001211f,
-0.000574f, 0.001869f, 0.001309f, -0.00065f, -0.000921f, -0.001339f, -0.002007f, 0.000425f, 0.004158f, 0.003595f,
-0.000534f, -0.002858f, -0.002251f, -0.000515f, 0.001954f, 0.00329f, 0.001156f, -0.00187f, -0.002288f, -0.00118f,
0.000088f, 0.002008f, 0.002994f, 0.00122f, -0.001386f, -0.002227f, -0.001207f, 0.000846f, 0.002466f, 0.001414f,
-0.001563f, -0.002404f, -0.000248f, 0.00175f, 0.00248f, 0.002105f, -0.000675f, -0.003851f, -0.002874f, 0.000838f,
0.002326f, 0.002106f, 0.002539f, 0.001048f, -0.003099f, -0.003927f, 0.000264f, 0.002453f, 0.000028f, -0.001235f,
0.00072f, 0.001673f, 0.000658f, 0.000551f, 0.000715f, -0.000952f, -0.001851f, -0.000358f, -0.000409f, -0.001711f,
0.001095f, 0.004666f, 0.001425f, -0.003775f, -0.002294f, 0.001514f, 0.000989f, 0.000355f, 0.00232f, 0.000813f,
-0.003893f, -0.003448f, 0.001147f, 0.001882f, 0.000383f, 0.001577f, 0.001427f, -0.00196f, -0.001811f, 0.00226f,
0.002269f, -0.001886f, -0.003027f, -0.000854f, 0.000339f, 0.001237f, 0.002782f, 0.001714f, -0.001678f, -0.002654f,
-0.001014f, -0.000036f, 0.000642f, 0.002018f, 0.001672f, -0.000915f, -0.00202f, -0.000418f, 0.000663f, -0.000046f,
-0.000497f, 0.000071f, 0.000722f, 0.000557f, -0.000862f, -0.001577f, 0.000564f, 0.002361f, 0.000158f, -0.002457f,
-0.001297f, 0.001046f, 0.001511f, 0.000944f, -0.000343f, -0.002064f, -0.001466f, 0.001309f, 0.001894f, -0.000233f,
-0.001003f, 0.000187f, 0.000189f, -0.001316f, -0.001594f, -0.000186f, 0.000671f, 0.000947f, 0.001882f, 0.001277f,
-0.001324f, -0.001157f, 0.001024f, -0.000779f, -0.003332f, -0.000525f, 0.002227f, 0.000016f, -0.00116f, 0.00114f,
0.001617f, 0.000104f, -0.000121f, -0.000611f, -0.001794f, -0.000341f, 0.00189f, 0.000177f, -0.002266f, -0.000451f,
0.001602f, -0.000117f, -0.001356f, 0.000178f, 0.000949f, 0.000414f, 0.000385f, -0.000344f, -0.001941f, -0.001341f,
0.001231f, 0.001529f, -0.000427f, -0.000493f, 0.00049f, -0.000844f, -0.001636f, 0.000761f, 0.001567f, -0.000907f,
-0.0009f, 0.001335f, -0.000215f, -0.002383f, 0.000813f, 0.003244f, -0.000998f, -0.004001f, -0.000211f, 0.002366f,
-0.000444f, -0.001232f, 0.001848f, 0.001491f, -0.00197f, -0.00147f, 0.000935f, -0.000156f, -0.000723f, 0.001552f,
0.000245f, -0.003643f, -0.001539f, 0.003442f, 0.002243f, -0.001433f, -0.000743f, 0.00027f, -0.001522f, -0.001233f,
0.001456f, 0.001227f, -0.00105f, -0.000827f, 0.000441f, -0.000233f, -0.000542f, 0.000988f, 0.000995f, -0.001142f,
-0.001761f, -0.000582f, 0.000137f, 0.001032f, 0.001751f, -0.000375f, -0.002789f, -0.000844f, 0.00191f, 0.000659f,
-0.00054f, 0.001164f, 0.00063f, -0.002672f, -0.002554f, 0.000491f, 0.00129f, 0.000892f, 0.001159f, -0.000592f,
-0.00288f, -0.000823f, 0.00264f, 0.001696f, -0.00102f, -0.000963f, -0.000227f, -0.000933f, -0.000695f, 0.000997f,
0.001164f, -0.000687f, -0.0018f, -0.001053f, 0.000259f, 0.001388f, 0.001769f, 0.000361f, -0.0014f, -0.00097f,
0.000101f, -0.000726f, -0.00129f, 0.000446f, 0.001589f, 0.000337f, -0.000748f, -0.000572f, -0.000653f, -0.000595f,
0.000536f, 0.00103f, -0.000095f, -0.000661f, 0.000243f, 0.000274f, -0.000896f, -0.000554f, 0.00054f, -0.000601f,
-0.001468f, 0.001052f, 0.00248f, -0.000386f, -0.002037f, -0.000021f, 0.000355f, -0.001157f, 0.000091f, 0.001662f,
-0.000277f, -0.001504f, 0.000486f, 0.00076f, -0.001438f, -0.000963f, 0.001394f, 0.000656f, -0.001267f, -0.000046f,
0.001561f, 0.000061f, -0.001534f, -0.00071f, -0.000024f, -0.000596f, -0.000141f, 0.00135f, 0.001375f, -0.000073f,
-0.000944f, -0.001041f, -0.001034f, -0.00037f, 0.000618f, 0.000502f, -0.000031f, 0.000555f, 0.001028f, -0.000154f,
-0.001279f, -0.000776f, -0.000191f, -0.000376f, -0.000007f, 0.000719f, 0.000508f, -0.000088f, -0.000251f, -0.0004f,
-0.000421f, 0.00018f, 0.000588f, 0.000008f, -0.000553f, -0.000244f, 0.000019f, -0.000237f, -0.000188f, 0.000138f,
0.000032f, -0.000057f, 0.000344f, 0.000241f, -0.000564f, -0.000483f, 0.00024f, -0.000284f, -0.000919f, 0.000328f,
0.00139f, 0.000349f, -0.000542f, -0.000316f, -0.000852f, -0.000994f, 0.001029f, 0.001549f, -0.001442f, -0.002158f,
0.001654f, 0.002932f, -0.000756f, -0.002673f, -0.000685f, 0.00065f, 0.000482f, 0.000634f, 0.000315f, -0.000515f,
-0.000305f, 0.000268f, -0.000193f, -0.000719f, -0.000143f, 0.000481f, 0.000121f, -0.000176f, 0.00017f, -0.000014f,
-0.000425f, 0.000264f, 0.000601f, -0.000549f, -0.000636f, 0.000662f, 0.000067f, -0.001423f, -0.000285f, 0.00135f,
0.000337f, -0.000766f, 0.000214f, 0.000817f, -0.000075f, -0.000452f, -0.000169f, -0.000621f, -0.000749f, 0.00055f,
0.000972f, -0.00072f, -0.0013f, 0.000881f, 0.002157f, 0.0002f, -0.001646f, -0.000587f, 0.000875f, 0.000126f,
-0.001093f, -0.000752f, -0.000033f, 0.000036f, 0.000548f, 0.001226f, 0.000415f, -0.000759f, -0.000278f, 0.000434f,
-0.0002f, -0.000581f, 0.000038f, -0.000064f, -0.000842f, -0.000355f, 0.001073f, 0.001209f, -0.000153f, -0.000982f,
-0.000435f, 0.000228f, 0.000317f, 0.000319f, 0.000076f, -0.000425f, -0.000125f, 0.000473f, -0.000415f, -0.001522f,
-0.000243f, 0.001726f, 0.001279f, -0.000284f, -0.000566f, -0.0004f, -0.000546f, 0.000013f, 0.000706f, 0.000203f,
-0.00038f, -0.000021f, 0.000017f, -0.000402f, 0.000064f, 0.000503f, -0.000525f, -0.001134f, 0.000479f, 0.001854f,
0.000572f, -0.001087f, -0.000556f, 0.000361f, -0.000237f, -0.000653f, -0.000025f, 0.000034f, 0.000074f, 0.001251f,
0.000928f, -0.001742f, -0.002078f, 0.001047f, 0.002267f, 0.000105f, -0.001042f, -0.000161f, -0.000153f, -0.000583f,
0.000694f, 0.001476f, -0.000583f, -0.00205f, -0.000229f, 0.001226f, 0.000258f, 0.000145f, 0.000917f, -0.000597f,
-0.001945f, 0.000311f, 0.001962f, -0.000173f, -0.001045f, 0.001202f, 0.0009f, -0.002075f, -0.00152f, 0.001531f,
0.001232f, -0.000744f, -0.00024f, 0.000282f, -0.000915f, -0.000238f, 0.001887f, 0.000892f, -0.001499f, -0.000709f,
0.000933f, 0.000046f, -0.000596f, 0.000531f, 0.000232f, -0.001178f, -0.000344f, 0.000981f, -0.000111f, -0.000671f,
0.001323f, 0.001646f, -0.001198f, -0.002158f, 0.000178f, 0.001267f, 0.000274f, 0.00001f, -0.000148f, -0.000858f,
0.000168f, 0.001654f, 0.000073f, -0.002035f, -0.000563f, 0.001509f, 0.000246f, -0.001216f, 0.000517f, 0.001914f,
-0.000135f, -0.001853f, -0.000383f, 0.000981f, 0.000386f, -0.000053f, -0.000283f, -0.000955f, -0.000163f, 0.001573f,
0.000948f, -0.001046f, -0.000773f, 0.000682f, 0.000219f, -0.000723f, 0.000219f, 0.000917f, -0.000425f, -0.001149f,
0.000015f, 0.000712f, 0.000547f, 0.000575f, -0.000286f, -0.00156f, -0.000579f, 0.001468f, 0.001382f, 0.000149f,
-0.000359f, -0.001208f, -0.00186f, 0.000083f, 0.002544f, 0.001443f, -0.001238f, -0.001094f, 0.000324f, -0.000194f,
-0.000546f, 0.00111f, 0.001505f, -0.000591f, -0.001492f, -0.000349f, 0.00003f, 0.00009f, 0.001415f, 0.001363f,
-0.001351f, -0.002411f, 0.00001f, 0.001737f, 0.000986f, 0.000432f, 0.000203f, -0.001379f, -0.00209f, 0.000254f,
0.00238f, 0.001339f, -0.000452f, -0.000849f, -0.001043f, -0.001019f, 0.000404f, 0.0018f, 0.001136f, -0.000708f,
-0.001528f, -0.000769f, 0.000524f, 0.00126f, 0.00092f, -0.000245f, -0.001089f, -0.000724f, 0.000205f, 0.000559f,
0.00035f, 0.000175f, 0.000033f, -0.000237f, -0.000381f, -0.000121f, 0.00039f, 0.00048f, -0.000175f, -0.000611f,
-0.000006f, 0.000642f, 0.000283f, -0.000314f, -0.000219f, 0.000086f, 0.000032f, -0.000024f, 0.000073f, -0.000061f,
-0.000114f, 0.000352f, 0.000437f, -0.000313f, -0.000443f, 0.000325f, 0.000119f, -0.000898f, -0.000354f, 0.001394f,
0.001457f, -0.000362f, -0.001431f, -0.000899f, -0.00003f, 0.000796f, 0.001321f, 0.000349f, -0.001335f, -0.001196f,
0.000406f, 0.000904f, 0.000333f, 0.000392f, 0.000533f, -0.000569f, -0.00167f, -0.000807f, 0.001109f, 0.001727f,
0.000728f, -0.000679f, -0.001614f, -0.001233f, 0.000593f, 0.00186f, 0.000958f, -0.000433f, -0.000549f, -0.000668f,
-0.001177f, 0.000142f, 0.002304f, 0.001459f, -0.001357f, -0.002032f, -0.000776f, 0.00042f, 0.001618f, 0.001709f,
-0.00051f, -0.002114f, -0.000678f, 0.000966f, 0.000574f, 0.00023f, 0.000619f, -0.00018f, -0.001248f, -0.000507f,
0.000575f, 0.000557f, 0.000672f, 0.000605f, -0.000895f, -0.001749f, -0.000123f, 0.001557f, 0.001177f, -0.000101f,
-0.001059f, -0.00111f, 0.000273f, 0.001477f, 0.000549f, -0.000879f, -0.000593f, 0.000228f, 0.000147f, -0.000009f,
0.000036f, -0.000451f, -0.000518f, 0.00077f, 0.00142f, 0.000014f, -0.001059f, -0.00018f, 0.000384f, -0.000462f,
-0.000378f, 0.000801f, 0.000404f, -0.000934f, -0.000498f, 0.000575f, 0.000252f, 0.000084f, 0.00086f, 0.000281f,
-0.001479f, -0.001205f, 0.000867f, 0.001432f, 0.000459f, -0.000026f, -0.000589f, -0.00157f, -0.000944f, 0.00106f,
0.001796f, 0.001011f, -0.000174f, -0.00156f, -0.001874f, -0.000063f, 0.0017f, 0.001381f, 0.000167f, -0.000665f,
-0.001207f, -0.000886f, 0.000547f, 0.001415f, 0.0f,
    };
    */

    const float InputEQ_Div13[1024] = {
0.039622f, 0.254113f, 0.633253f, 0.680246f, 0.019752f, -0.781449f, -1.0f, -0.645442f, -0.022895f,
0.448135f, 0.417341f, 0.114599f, -0.071203f, -0.019836f, 0.101256f, 0.014056f, -0.112813f, -0.061177f, 0.009947f,
0.027618f, -0.010435f, -0.031112f, 0.025589f, 0.03237f, 0.018449f, -0.017473f, -0.101031f, -0.093102f, -0.012799f,
0.083256f, 0.098127f, -0.013259f, -0.064226f, -0.030929f, 0.028599f, 0.054558f, -0.002867f, -0.03375f, -0.038818f,
-0.023922f, 0.015473f, 0.011476f, 0.003986f, -0.008904f, -0.002648f, 0.025114f, 0.008192f, 0.001989f, -0.000353f,
-0.007197f, -0.009885f, -0.02794f, -0.016209f, -0.008618f, -0.004646f, 0.00598f, 0.001449f, 0.015246f, 0.009718f,
0.00265f, 0.004975f, -0.009634f, -0.006628f, -0.012764f, -0.006658f, 0.008465f, 0.002886f, 0.006402f, -0.003986f,
-0.003754f, -0.002222f, -0.015373f, -0.008028f, -0.007053f, 0.003473f, 0.011156f, 0.007977f, 0.013657f, 0.000742f,
-0.000833f, 0.002229f, 0.000634f, 0.001887f, -0.008466f, -0.002237f, 0.000714f, -0.000357f, 0.000005f, -0.005837f,
0.001664f, -0.003127f, -0.001437f, 0.003324f, -0.002965f, 0.003023f, -0.002064f, 0.000604f, 0.003717f, -0.001185f,
0.004604f, 0.001239f, 0.005937f, 0.005178f, 0.000958f, 0.003518f, -0.003708f, 0.000674f, -0.002511f, -0.00186f,
0.006532f, 0.002387f, 0.005862f, 0.000559f, 0.002806f, 0.005185f, -0.003641f, 0.004917f, 0.004534f, 0.001721f,
0.000166f, -0.000763f, 0.004513f, -0.000897f, 0.001789f, 0.000746f, -0.001112f, 0.000372f, -0.003649f, 0.005568f,
0.004387f, 0.002902f, 0.004232f, -0.000119f, 0.004901f, 0.000128f, 0.003365f, 0.005566f, 0.0004f, 0.003586f,
-0.001903f, 0.004f, 0.004151f, -0.001874f, 0.003935f, 0.00177f, 0.003364f, -0.002453f, -0.002071f, 0.00753f,
0.001599f, 0.000946f, 0.000199f, 0.001563f, 0.000804f, -0.003018f, 0.004837f, 0.003938f, 0.00096f, -0.002145f,
-0.001195f, 0.0045f, 0.000561f, 0.002321f, 0.000722f, 0.000193f, 0.001159f, -0.00293f, 0.002806f, 0.002501f,
0.002843f, 0.001623f, -0.003986f, 0.000467f, -0.000458f, 0.001068f, 0.003569f, 0.00295f, 0.001346f, -0.004022f,
0.000452f, 0.001893f, 0.001354f, 0.001685f, -0.000423f, 0.001623f, -0.002481f, -0.000441f, 0.003027f, 0.001625f,
0.002242f, -0.002033f, -0.000201f, -0.000257f, -0.000285f, 0.003599f, 0.0013f, 0.001179f, -0.002675f, -0.002316f,
0.001494f, 0.001869f, 0.004261f, 0.000133f, -0.000534f, -0.001578f, -0.003337f, 0.001237f, 0.002581f, 0.004678f,
-0.000669f, -0.004839f, -0.000497f, 0.000562f, 0.002771f, 0.001989f, 0.001143f, -0.000606f, -0.003421f, -0.000593f,
0.001274f, 0.002665f, 0.001161f, -0.000159f, -0.001435f, -0.003249f, -0.000071f, 0.002154f, 0.00479f, 0.001379f,
-0.002786f, -0.00191f, -0.002883f, 0.001218f, 0.001568f, 0.001715f, 0.001925f, -0.002726f, -0.001369f, -0.001853f,
0.00151f, 0.003275f, -0.00102f, -0.000134f, -0.001833f, -0.00114f, -0.00029f, 0.003118f, 0.004451f, -0.003803f,
-0.003012f, -0.002653f, -0.00142f, 0.003761f, 0.003756f, 0.002958f, -0.003036f, -0.003546f, -0.002636f, -0.001166f,
0.004458f, 0.00197f, 0.000735f, -0.003844f, -0.003599f, 0.001754f, -0.000498f, 0.00363f, 0.001849f, -0.002482f,
-0.003028f, -0.003561f, 0.002597f, 0.002391f, 0.001474f, -0.000493f, -0.003302f, -0.001879f, -0.002449f, 0.003666f,
0.003493f, -0.000367f, -0.001041f, -0.004729f, -0.001303f, 0.00027f, 0.002444f, 0.002921f, -0.001819f, -0.001832f,
-0.00283f, 0.000455f, 0.000689f, -0.000069f, 0.003244f, -0.001479f, -0.003976f, -0.0028f, 0.001439f, 0.003199f,
0.000636f, 0.00049f, -0.004307f, -0.003513f, -0.000707f, 0.002117f, 0.005901f, -0.000523f, -0.002309f, -0.002675f,
-0.004253f, -0.001233f, 0.001532f, 0.004721f, 0.00096f, -0.00213f, -0.003f, -0.002617f, 0.001403f, 0.001018f,
0.001632f, -0.001213f, -0.002354f, -0.001303f, -0.001947f, 0.004146f, 0.00098f, -0.002664f, -0.002192f, -0.003273f,
0.002227f, -0.000394f, 0.000994f, 0.005017f, -0.00263f, -0.004366f, -0.002085f, 0.000867f, 0.001235f, -0.00068f,
0.00053f, -0.001014f, -0.0019f, -0.001576f, 0.000904f, 0.002637f, -0.000306f, -0.002171f, -0.002205f, -0.000779f,
-0.000188f, 0.00166f, 0.00187f, -0.000889f, -0.002257f, -0.003777f, 0.000016f, 0.001657f, 0.000364f, 0.00152f,
-0.001197f, -0.001224f, -0.00165f, -0.001419f, 0.001537f, 0.000242f, -0.000158f, -0.001037f, -0.000512f, -0.000615f,
-0.001727f, 0.001146f, 0.000723f, -0.000682f, -0.001563f, -0.000103f, 0.00098f, -0.001533f, 0.000162f, -0.000532f,
-0.001443f, 0.000062f, -0.000153f, 0.000597f, -0.000377f, 0.000066f, -0.000234f, -0.001198f, -0.000945f, -0.001218f,
0.000439f, -0.000262f, 0.000914f, 0.000465f, -0.002025f, 0.000377f, -0.00078f, -0.000732f, 0.000437f, -0.000077f,
-0.000681f, -0.001957f, 0.001266f, 0.000125f, -0.001148f, 0.000644f, -0.001205f, 0.000048f, 0.000188f, -0.000363f,
-0.000096f, -0.000494f, 0.000372f, 0.00014f, -0.000189f, -0.001973f, -0.000777f, -0.000186f, -0.001175f, 0.001213f,
0.000108f, 0.000991f, -0.000196f, -0.00223f, 0.001062f, -0.000136f, 0.000262f, 0.000304f, -0.001214f, -0.000913f,
-0.001052f, 0.000921f, -0.000756f, -0.000238f, 0.001333f, -0.00036f, -0.000724f, -0.001644f, 0.001368f, 0.001042f,
-0.00018f, 0.000621f, -0.002674f, -0.001256f, -0.000389f, 0.000948f, 0.001895f, -0.000595f, 0.000118f, -0.002121f,
-0.001107f, 0.000579f, 0.000683f, 0.002845f, -0.0012f, -0.00265f, -0.001365f, 0.000634f, 0.002272f, -0.000121f,
0.000302f, -0.000977f, -0.001292f, -0.000552f, 0.000076f, 0.002409f, -0.000207f, -0.000751f, -0.000924f, -0.001322f,
0.000518f, 0.000373f, 0.001845f, 0.000457f, -0.001324f, -0.001763f, -0.001176f, 0.001536f, 0.00115f, 0.001328f,
-0.001005f, -0.001942f, -0.000596f, -0.001069f, 0.002519f, 0.002091f, 0.000203f, -0.001664f, -0.002532f, 0.001248f,
-0.000111f, 0.000641f, 0.001305f, 0.000118f, -0.000442f, -0.004077f, 0.000339f, 0.003002f, 0.000826f, 0.000507f,
-0.000886f, 0.000447f, -0.001766f, -0.001469f, 0.002643f, 0.001681f, -0.000978f, -0.002559f, 0.000433f, 0.000973f,
-0.000086f, 0.001054f, 0.00106f, -0.000021f, -0.003404f, -0.000214f, 0.002188f, 0.000619f, 0.001476f, -0.001569f,
-0.000675f, -0.000584f, -0.001244f, 0.002226f, 0.000921f, 0.000937f, -0.000793f, -0.001845f, 0.000798f, 0.000144f,
0.000811f, 0.000622f, 0.000158f, -0.000993f, -0.001366f, 0.000929f, 0.000547f, 0.001531f, 0.000371f, -0.001608f,
-0.000531f, -0.000144f, 0.000741f, 0.000595f, 0.001281f, 0.000285f, -0.000956f, 0.000012f, -0.000713f, 0.000113f,
0.000213f, 0.001001f, 0.000518f, -0.001369f, 0.000907f, 0.000201f, -0.000805f, -0.000069f, 0.001203f, 0.000939f,
-0.001988f, 0.00048f, 0.001975f, 0.001008f, -0.001176f, -0.002028f, 0.001826f, -0.000406f, -0.000986f, 0.001334f,
0.000933f, 0.000563f, -0.001903f, 0.000907f, 0.001861f, -0.001334f, -0.000987f, 0.000101f, 0.002079f, -0.000029f,
-0.000718f, 0.000753f, -0.000013f, 0.000421f, -0.000679f, 0.001f, 0.000158f, -0.002094f, 0.000967f, 0.001023f,
0.000548f, -0.000233f, -0.000113f, 0.001258f, -0.000322f, -0.000948f, -0.000295f, 0.001224f, 0.000143f, -0.00006f,
0.001008f, -0.000632f, 0.000484f, -0.00015f, -0.000077f, 0.000702f, -0.000705f, 0.000764f, -0.000025f, -0.000206f,
0.000046f, 0.000588f, 0.001569f, -0.001363f, 0.000274f, 0.000784f, -0.001187f, 0.000044f, 0.000642f, 0.001619f,
-0.000464f, -0.001171f, 0.000148f, 0.000268f, 0.001349f, 0.000352f, 0.000249f, -0.000618f, -0.000681f, 0.000707f,
0.000138f, 0.000409f, -0.000789f, 0.001117f, 0.001509f, -0.00157f, -0.00036f, -0.000032f, 0.001422f, 0.000501f,
-0.001288f, 0.000828f, -0.000225f, 0.000256f, 0.000517f, -0.000305f, 0.000227f, 0.000043f, 0.001051f, -0.000252f,
-0.000548f, 0.000213f, -0.000015f, 0.000656f, -0.000278f, 0.000119f, 0.000437f, 0.000375f, 0.000175f, -0.000373f,
0.000414f, -0.000245f, 0.000792f, 0.000416f, -0.000914f, -0.000128f, -0.000399f, 0.001488f, 0.000292f, -0.000738f,
0.001253f, -0.000548f, -0.000719f, 0.000201f, 0.001251f, 0.000206f, -0.002264f, 0.00119f, 0.002343f, -0.000759f,
-0.00089f, 0.000984f, -0.000008f, -0.001941f, 0.00026f, 0.001857f, 0.000945f, -0.000968f, -0.000838f, 0.001193f,
0.000132f, -0.000153f, 0.000762f, 0.00019f, -0.001205f, -0.000672f, 0.00133f, 0.000111f, -0.000505f, -0.000147f,
0.000631f, 0.001423f, -0.00035f, -0.000308f, -0.000094f, -0.000199f, -0.000024f, -0.000073f, 0.000594f, 0.00002f,
0.000565f, -0.000366f, -0.000341f, 0.001045f, -0.001137f, -0.000279f, 0.001097f, 0.001391f, -0.000199f, -0.002494f,
0.000836f, 0.000886f, -0.000278f, 0.000284f, -0.000123f, 0.000963f, -0.000745f, -0.000542f, 0.000982f, 0.000327f,
-0.000145f, -0.00095f, 0.000488f, -0.00001f, -0.000302f, 0.001423f, 0.000722f, -0.000343f, -0.001595f, -0.000294f,
0.000454f, 0.000157f, 0.00123f, -0.000023f, -0.000205f, -0.000544f, -0.000312f, 0.00044f, -0.000189f, 0.001099f,
-0.000187f, -0.00071f, 0.000246f, -0.000316f, 0.000811f, 0.000265f, 0.0002f, -0.000314f, -0.001653f, 0.000275f,
0.001f, 0.000548f, 0.000118f, 0.000206f, 0.000216f, -0.001451f, -0.001143f, 0.000957f, 0.001673f, 0.000327f,
-0.000535f, -0.000803f, -0.000757f, 0.000809f, 0.000788f, -0.000084f, -0.000531f, -0.000415f, 0.000117f, -0.000641f,
0.000263f, 0.002195f, 0.001127f, -0.001915f, -0.001543f, 0.000868f, -0.000105f, -0.000698f, 0.000349f, 0.000881f,
0.00016f, -0.000511f, 0.000237f, -0.000214f, 0.000269f, 0.000352f, -0.000507f, -0.000017f, -0.000704f, -0.000148f,
0.000249f, 0.000149f, 0.000858f, 0.000035f, 0.000003f, -0.000306f, -0.000503f, -0.000186f, -0.000133f, 0.000516f,
0.000116f, 0.000309f, 0.000238f, -0.000285f, -0.000836f, -0.00061f, 0.001425f, 0.000576f, -0.000728f, -0.00081f,
-0.00027f, 0.000028f, -0.000434f, 0.001291f, 0.000124f, 0.000204f, 0.000927f, -0.001894f, -0.00051f, 0.000261f,
0.001436f, 0.000428f, -0.003081f, 0.000602f, 0.000664f, -0.000141f, 0.001743f, 0.000475f, -0.000382f, -0.002694f,
-0.001209f, 0.001435f, 0.001045f, 0.00115f, -0.000346f, -0.000162f, -0.0011f, -0.001495f, 0.000967f, 0.000926f,
0.000429f, -0.000974f, -0.000653f, 0.000797f, -0.000354f, -0.000594f, 0.001003f, 0.001332f, -0.001707f, -0.001552f,
0.00056f, 0.00087f, 0.001459f, -0.000636f, -0.000388f, -0.000121f, -0.002041f, -0.000041f, 0.001325f, 0.001625f,
0.000273f, -0.001465f, -0.000592f, -0.000957f, -0.000532f, 0.001279f, 0.001593f, -0.000732f, -0.001295f, 0.001086f,
0.000066f, -0.00118f, -0.000071f, 0.000683f, -0.000022f, -0.000637f, 0.000204f, 0.000001f, 0.000074f, 0.000146f,
-0.000087f, -0.000431f, -0.000644f, 0.000911f, 0.000022f, -0.000538f, 0.000292f, -0.000062f, 0.000556f, -0.000418f,
-0.000656f, -0.000296f, -0.000548f, 0.000458f, 0.000546f, 0.00107f, 0.000242f, -0.00119f, -0.001007f, -0.000326f,
0.000641f, 0.000165f, 0.000582f, -0.000071f, -0.000967f, 0.000031f, -0.000243f, 0.000736f, 0.000301f, -0.00028f,
0.000044f, -0.001624f, -0.000492f, 0.001001f, 0.001345f, 0.000396f, -0.001084f, -0.000268f, -0.000585f, -0.000452f,
0.000235f, 0.001203f, 0.000725f, -0.002159f, -0.001168f, 0.000532f, 0.001214f, 0.000927f, -0.000007f, 0.000398f,
-0.001915f, -0.001811f, 0.001237f, 0.001689f, 0.000522f, -0.000988f, -0.000639f, -0.000894f, -0.000921f, 0.0005f,
0.001718f, 0.001628f, -0.001264f, -0.001171f, -0.000371f, -0.000645f, 0.000752f, -0.000214f, 0.000237f, 0.000854f,
-0.000647f, -0.000038f, 0.000592f, 0.000267f, -0.000954f, -0.00139f, -0.000454f, 0.000295f, 0.001082f, 0.000774f,
0.000362f, 0.000346f, -0.000371f, -0.001373f, -0.001026f, -0.000282f, 0.00015f, 0.00118f, 0.000381f, 0.000265f,
0.000395f, -0.000988f, -0.000656f, -0.000618f, 0.00052f, 0.00086f, -0.000579f, 0.000346f, 0.000182f, -0.000499f,
-0.000875f, -0.000407f, 0.000894f, 0.000441f, 0.000508f, -0.000201f, -0.00084f, -0.000646f, 0.000073f, 0.001352f,
-0.00047f, -0.001134f, -0.000016f, 0.000364f, 0.000559f, 0.000316f, 0.000863f, -0.000926f, -0.001835f, -0.000199f,
0.000513f, 0.00082f, 0.000091f, 0.001023f, 0.000212f, -0.001806f, -0.000804f, -0.000038f, 0.001584f, 0.000294f,
-0.00122f, 0.000177f, -0.000846f, -0.000159f,0.0f,

    };

    const float InputEQ_Krank[1024] = {
0.01194f, 0.058053f, 0.192397f, 0.45658f, 0.791367f, 1.0f, 0.900666f, 0.556514f, 0.24371f, 0.123022f,
0.078959f, -0.03104f, -0.155524f, -0.206631f, -0.236967f, -0.302985f, -0.339033f, -0.30855f, -0.297878f, -0.344837f,
-0.35901f, -0.303856f, -0.271382f, -0.3006f, -0.304459f, -0.242633f, -0.195399f, -0.206329f, -0.207156f, -0.155291f,
-0.109324f, -0.112943f, -0.120068f, -0.089428f, -0.057372f, -0.063254f, -0.079369f, -0.066971f, -0.042003f, -0.035707f,
-0.036116f, -0.016435f, 0.012328f, 0.022396f, 0.019097f, 0.027468f, 0.045118f, 0.048718f, 0.038502f, 0.038128f,
0.052556f, 0.060947f, 0.054104f, 0.047496f, 0.050414f, 0.050383f, 0.038875f, 0.028649f, 0.031872f, 0.039737f,
0.038659f, 0.032202f, 0.031205f, 0.033025f, 0.027464f, 0.016651f, 0.011681f, 0.012454f, 0.00827f, -0.001776f,
-0.006741f, -0.004257f, -0.005312f, -0.014384f, -0.021708f, -0.02098f, -0.019277f, -0.023029f, -0.027866f, -0.029004f,
-0.029743f, -0.032749f, -0.032801f, -0.025536f, -0.015897f, -0.010557f, -0.007551f, -0.001027f, 0.007704f, 0.01207f,
0.011021f, 0.009738f, 0.010327f, 0.009705f, 0.007073f, 0.006083f, 0.008255f, 0.010391f, 0.009901f, 0.007911f,
0.006346f, 0.005598f, 0.005424f, 0.005942f, 0.007452f, 0.009299f, 0.008943f, 0.004524f, -0.001054f, -0.002672f,
-0.000601f, -0.000165f, -0.002595f, -0.003106f, -0.00026f, 0.000724f, -0.00251f, -0.00489f, -0.003265f, -0.001706f,
-0.002586f, -0.001691f, 0.002347f, 0.00354f, -0.000702f, -0.004104f, -0.002422f, -0.000083f, -0.000781f, -0.000963f,
0.0022f, 0.00502f, 0.004181f, 0.002066f, 0.001472f, 0.001446f, 0.001044f, 0.001428f, 0.002417f, 0.002158f,
0.000991f, 0.000839f, 0.001145f, 0.000181f, -0.000809f, 0.000509f, 0.002994f, 0.00364f, 0.002252f, 0.001098f,
0.001134f, 0.001117f, 0.000064f, -0.00083f, 0.000329f, 0.002716f, 0.00318f, 0.00132f, 0.000453f, 0.001566f,
0.001614f, 0.000084f, 0.000439f, 0.002827f, 0.003294f, 0.001798f, 0.002214f, 0.003745f, 0.001954f, -0.001552f,
-0.000637f, 0.004026f, 0.005394f, 0.0022f, 0.000634f, 0.003013f, 0.004386f, 0.002125f, 0.000202f, 0.001469f,
0.003145f, 0.002929f, 0.002931f, 0.004286f, 0.004104f, 0.001431f, 0.000226f, 0.002502f, 0.004494f, 0.00363f,
0.00306f, 0.004961f, 0.005778f, 0.003084f, 0.000962f, 0.003041f, 0.005818f, 0.004813f, 0.002289f, 0.002691f,
0.004885f, 0.005091f, 0.003576f, 0.002773f, 0.0025f, 0.001964f, 0.002593f, 0.00475f, 0.005721f, 0.004193f,
0.002634f, 0.002947f, 0.003776f, 0.003712f, 0.003491f, 0.003875f, 0.00428f, 0.004156f, 0.003712f, 0.003298f,
0.003226f, 0.003549f, 0.003687f, 0.003446f, 0.003802f, 0.004954f, 0.005255f, 0.004242f, 0.003913f, 0.004563f,
0.00368f, 0.00171f, 0.002793f, 0.006458f, 0.006463f, 0.001954f, 0.000287f, 0.004039f, 0.006088f, 0.002827f,
0.000582f, 0.003305f, 0.005687f, 0.00401f, 0.002539f, 0.004126f, 0.005015f, 0.003232f, 0.002504f, 0.004448f,
0.0055f, 0.004109f, 0.003262f, 0.004141f, 0.004274f, 0.003024f, 0.002664f, 0.00352f, 0.003669f, 0.003267f,
0.003948f, 0.004721f, 0.003654f, 0.002346f, 0.003374f, 0.004974f, 0.004033f, 0.00226f, 0.003178f, 0.005217f,
0.004439f, 0.001943f, 0.001845f, 0.00388f, 0.004459f, 0.003231f, 0.002764f, 0.003411f, 0.003598f, 0.003458f,
0.003824f, 0.003618f, 0.00216f, 0.001704f, 0.003621f, 0.004918f, 0.003091f, 0.00107f, 0.002122f, 0.003847f,
0.003133f, 0.002258f, 0.003681f, 0.004456f, 0.002395f, 0.001306f, 0.003703f, 0.005398f, 0.003391f, 0.001548f,
0.002861f, 0.004011f, 0.002668f, 0.002003f, 0.00348f, 0.003511f, 0.001202f, 0.000918f, 0.003617f, 0.004252f,
0.001223f, -0.000194f, 0.002547f, 0.00466f, 0.002958f, 0.001248f, 0.002498f, 0.003513f, 0.001972f, 0.001173f,
0.003112f, 0.004127f, 0.001996f, 0.000393f, 0.001946f, 0.003563f, 0.002641f, 0.001569f, 0.002484f, 0.003349f,
0.002332f, 0.001201f, 0.001869f, 0.003252f, 0.003331f, 0.002022f, 0.000994f, 0.001488f, 0.002552f, 0.002184f,
0.000748f, 0.000884f, 0.002756f, 0.003129f, 0.001071f, -0.000148f, 0.001077f, 0.002324f, 0.002266f, 0.002271f,
0.002214f, 0.000919f, 0.000201f, 0.001979f, 0.003492f, 0.001883f, -0.000058f, 0.000894f, 0.002354f, 0.001488f,
0.000561f, 0.00181f, 0.002697f, 0.001121f, -0.000252f, 0.001042f, 0.002862f, 0.002431f, 0.000766f, 0.00031f,
0.001052f, 0.00139f, 0.000993f, 0.000784f, 0.001044f, 0.001104f, 0.000702f, 0.000464f, 0.000809f, 0.001238f,
0.00119f, 0.000936f, 0.00098f, 0.001125f, 0.000896f, 0.000531f, 0.000644f, 0.001071f, 0.001061f, 0.000567f,
0.000307f, 0.00057f, 0.000803f, 0.000453f, -0.000231f, -0.000313f, 0.000664f, 0.001662f, 0.001269f, -0.000116f,
-0.000699f, 0.000111f, 0.001226f, 0.001636f, 0.000935f, -0.000767f, -0.001795f, -0.000149f, 0.002522f, 0.002038f,
-0.001366f, -0.002606f, -0.00022f, 0.001449f, 0.000449f, -0.000134f, 0.000617f, 0.000012f, -0.001433f, -0.000475f,
0.00154f, 0.000729f, -0.001278f, -0.000353f, 0.00171f, 0.000825f, -0.00106f, -0.000126f, 0.001366f, -0.000172f,
-0.001995f, -0.000312f, 0.001959f, 0.000639f, -0.001643f, -0.000601f, 0.001463f, 0.000294f, -0.002043f, -0.001242f,
0.001095f, 0.000843f, -0.000915f, -0.000685f, 0.000474f, -0.000428f, -0.00202f, -0.001302f, 0.000438f, 0.000341f,
-0.000533f, -0.000004f, 0.000374f, -0.001249f, -0.002363f, -0.000533f, 0.001344f, -0.000048f, -0.002255f, -0.00149f,
0.000713f, 0.000788f, -0.000755f, -0.001489f, -0.001578f, -0.001789f, -0.000856f, 0.001257f, 0.001528f, -0.00106f,
-0.002921f, -0.001734f, -0.000226f, -0.000804f, -0.001414f, -0.000202f, 0.000697f, -0.000477f, -0.001606f, -0.000901f,
-0.000291f, -0.001414f, -0.002237f, -0.000913f, 0.000606f, 0.000063f, -0.001216f, -0.001176f, -0.000792f, -0.001602f,
-0.002211f, -0.000902f, 0.000642f, 0.000002f, -0.001583f, -0.001362f, -0.000002f, -0.0003f, -0.002097f, -0.002599f,
-0.001209f, -0.000061f, -0.000022f, -0.000025f, -0.000117f, -0.001362f, -0.002863f, -0.002461f, -0.000448f, 0.000533f,
-0.000534f, -0.00174f, -0.00139f, -0.000368f, -0.000412f, -0.001392f, -0.0017f, -0.000952f, -0.000581f, -0.001175f,
-0.001215f, -0.000046f, 0.000114f, -0.002123f, -0.003894f, -0.002203f, 0.000729f, 0.000827f, -0.001208f, -0.001743f,
-0.000659f, -0.000578f, -0.001501f, -0.001529f, -0.001118f, -0.001666f, -0.001929f, -0.000504f, 0.000551f, -0.000948f,
-0.002991f, -0.002555f, -0.000484f, 0.000358f, -0.000552f, -0.001589f, -0.001611f, -0.000874f, -0.000538f, -0.001327f,
-0.002102f, -0.00137f, -0.000245f, -0.000852f, -0.002127f, -0.001448f, 0.000223f, -0.000168f, -0.002081f, -0.002425f,
-0.001057f, -0.000293f, -0.000556f, -0.000797f, -0.001137f, -0.001674f, -0.00131f, -0.000168f, -0.00004f, -0.001041f,
-0.001485f, -0.001318f, -0.001656f, -0.001761f, -0.00072f, -0.000223f, -0.001442f, -0.002129f, -0.000867f, -0.000206f,
-0.001642f, -0.002357f, -0.000729f, 0.000289f, -0.001077f, -0.002002f, -0.000793f, -0.000191f, -0.001736f, -0.002688f,
-0.001493f, -0.000561f, -0.001137f, -0.001179f, -0.000209f, -0.000453f, -0.001859f, -0.001873f, -0.000751f, -0.001095f,
-0.002126f, -0.000816f, 0.001515f, 0.000626f, -0.002686f, -0.003266f, -0.000643f, 0.000195f, -0.001926f, -0.002287f,
0.000552f, 0.001662f, -0.001204f, -0.003385f, -0.001796f, -0.000077f, -0.001191f, -0.002093f, -0.00022f, 0.001376f,
-0.00009f, -0.002052f, -0.001709f, -0.000865f, -0.001696f, -0.002488f, -0.001226f, 0.000531f, 0.000506f, -0.000699f,
-0.001355f, -0.00147f, -0.001796f, -0.001788f, -0.000604f, 0.000766f, 0.00043f, -0.001327f, -0.002006f, -0.000834f,
-0.000301f, -0.00195f, -0.003245f, -0.001551f, 0.001145f, 0.001208f, -0.000803f, -0.001492f, -0.000611f, -0.00097f,
-0.002652f, -0.002381f, 0.000447f, 0.001991f, 0.000115f, -0.002177f, -0.001925f, -0.000702f, -0.000979f, -0.001805f,
-0.001276f, -0.000113f, 0.000134f, -0.000218f, -0.000386f, -0.000778f, -0.001587f, -0.001893f, -0.00121f, -0.000204f,
0.000401f, 0.00032f, -0.000357f, -0.000884f, -0.000743f, -0.000833f, -0.001777f, -0.001995f, -0.000363f, 0.000975f,
-0.000001f, -0.001387f, -0.000881f, -0.000103f, -0.001172f, -0.002258f, -0.000963f, 0.000959f, 0.000657f, -0.000871f,
-0.00104f, -0.000373f, -0.000837f, -0.001675f, -0.000974f, 0.000342f, 0.00006f, -0.001156f, -0.000997f, 0.000125f,
-0.000123f, -0.001517f, -0.001617f, -0.000321f, 0.000044f, -0.000817f, -0.000818f, 0.000203f, 0.000109f, -0.001231f,
-0.001506f, -0.000302f, 0.000189f, -0.000706f, -0.001101f, -0.000193f, 0.000412f, -0.000269f, -0.001032f, -0.000779f,
-0.00022f, -0.000325f, -0.000719f, -0.000647f, -0.000361f, -0.000485f, -0.000818f, -0.000714f, -0.00015f, 0.000237f,
-0.000065f, -0.000806f, -0.001119f, -0.000536f, 0.000286f, 0.000394f, -0.000201f, -0.000724f, -0.000717f, -0.00038f,
-0.000166f, -0.000302f, -0.000502f, -0.000289f, 0.000166f, 0.000084f, -0.000662f, -0.001104f, -0.000616f, 0.000021f,
-0.000161f, -0.000772f, -0.00074f, 0.000012f, 0.000645f, 0.000649f, 0.000039f, -0.000991f, -0.001624f, -0.000764f,
0.000999f, 0.00137f, -0.000281f, -0.001592f, -0.000901f, 0.000246f, 0.000109f, -0.000518f, -0.000454f, -0.000198f,
-0.000254f, -0.000065f, 0.000314f, -0.000011f, -0.000835f, -0.001016f, -0.000522f, -0.000192f, -0.000012f, 0.000429f,
0.000607f, -0.00005f, -0.000834f, -0.000787f, -0.00021f, 0.000032f, -0.000105f, -0.000118f, 0.000004f, -0.00007f,
-0.000281f, -0.000337f, -0.000248f, -0.000104f, 0.000161f, 0.000303f, -0.000045f, -0.000378f, 0.000115f, 0.000749f,
0.000124f, -0.001132f, -0.001053f, 0.000154f, 0.000477f, -0.000145f, -0.000098f, 0.000319f, -0.000325f, -0.00105f,
-0.000131f, 0.001006f, 0.000185f, -0.001093f, -0.000415f, 0.000775f, 0.000095f, -0.000966f, -0.000094f, 0.00112f,
0.000317f, -0.000994f, -0.000395f, 0.000976f, 0.000831f, -0.000272f, -0.000581f, -0.000217f, -0.000115f, -0.000043f,
0.0004f, 0.000494f, -0.000311f, -0.000988f, -0.000287f, 0.001056f, 0.001053f, -0.000445f, -0.001244f, -0.000251f,
0.000761f, 0.000314f, -0.00036f, 0.000033f, 0.000469f, -0.000081f, -0.000577f, -0.000068f, 0.000512f, 0.000239f,
-0.000218f, -0.000085f, 0.000203f, 0.000057f, -0.000218f, -0.000106f, 0.000258f, 0.000383f, 0.000117f, -0.000191f,
-0.000113f, 0.000288f, 0.000461f, 0.000139f, -0.000189f, -0.000015f, 0.00038f, 0.000423f, 0.000093f, -0.000252f,
-0.000356f, -0.000024f, 0.000593f, 0.000621f, -0.00036f, -0.000995f, 0.000051f, 0.001434f, 0.000895f, -0.000872f,
-0.001208f, 0.000143f, 0.000983f, 0.000492f, -0.000073f, -0.00005f, 0.000043f, 0.0001f, 0.000357f, 0.000419f,
0.000043f, -0.00003f, 0.000585f, 0.000889f, 0.000179f, -0.000517f, -0.000147f, 0.000519f, 0.000311f, -0.000313f,
-0.000214f, 0.000455f, 0.000597f, -0.000118f, -0.000806f, -0.000513f, 0.00047f, 0.000814f, 0.000081f, -0.000394f,
0.000347f, 0.001086f, 0.000437f, -0.000686f, -0.000635f, 0.000275f, 0.000659f, 0.000424f, 0.000346f, 0.000426f,
0.000297f, 0.000207f, 0.000302f, 0.000108f, -0.000264f, 0.000056f, 0.000877f, 0.000897f, 0.000096f, -0.000139f,
0.000328f, 0.000238f, -0.000361f, -0.000183f, 0.000602f, 0.000592f, -0.000177f, -0.000425f, 0.000018f, 0.000261f,
0.000072f, -0.000088f, 0.000012f, 0.000347f, 0.00069f, 0.000567f, 0.000054f, -0.000049f, 0.000303f, 0.000154f,
-0.000422f, -0.000173f, 0.000731f, 0.000679f, -0.000274f, -0.000388f, 0.000433f, 0.000643f, 0.000143f, 0.000078f,
0.000326f, 0.000201f, 0.000227f, 0.00071f, 0.000634f, -0.00014f, -0.000239f, 0.000453f, 0.000469f, -0.000228f,
-0.000205f, 0.000436f, 0.000333f, -0.000275f, -0.000127f, 0.000414f, 0.000178f, -0.000356f, -0.000016f, 0.000722f,
0.000625f, -0.000057f, -0.00016f, 0.000323f, 0.000486f, 0.000229f, 0.000158f, 0.000169f, -0.00021f, -0.00041f,
0.000353f, 0.001158f, 0.000531f, -0.000737f, -0.000566f, 0.000785f, 0.001055f, -0.000057f, -0.000491f, 0.000389f,
0.00085f, 0.000147f, -0.000234f, 0.000462f, 0.000799f, -0.00009f, -0.000696f, 0.000216f, 0.001232f, 0.000687f,
-0.000383f, -0.000182f, 0.000563f, 0.000132f, -0.000748f, -0.000183f, 0.001125f, 0.000839f, -0.000761f, -0.001024f,
0.000491f, 0.001228f, 0.00009f, -0.000802f,

    };

    
    const float InputEQ_Tweed[1024] = {
         0.020645f, 0.164689f, 0.545617f, 0.946916f, 0.87041f, 0.298192f, -0.290303f, -0.749343f, -1.0f,
-0.738645f, -0.256843f, 0.034065f, 0.313875f, 0.424192f, 0.136893f, -0.130261f, -0.218078f, -0.212564f, -0.021439f,
0.155879f, 0.154398f, 0.085268f, -0.014145f, -0.09081f, -0.107481f, -0.089105f, -0.043277f, -0.01292f, -0.003624f,
-0.002779f, -0.007833f, -0.007635f, -0.013741f, -0.008446f, -0.000204f, -0.004343f, 0.002765f, -0.003297f, -0.021046f,
-0.019006f, -0.007172f, 0.000178f, 0.000605f, 0.004185f, 0.00081f, -0.005758f, -0.004495f, -0.020666f, -0.036069f,
-0.039851f, -0.047649f, -0.038976f, -0.019911f, -0.006198f, 0.002235f, 0.005617f, 0.008859f, 0.009232f, 0.010959f,
0.009721f, 0.003126f, -0.001508f, -0.009799f, -0.020621f, -0.032216f, -0.033168f, -0.022648f, -0.018515f, -0.007611f,
0.008148f, 0.009321f, 0.005307f, 0.00384f, -0.000055f, -0.004107f, -0.000517f, -0.001546f, -0.01036f, -0.00914f,
-0.004283f, -0.004347f, -0.004528f, -0.000939f, 0.001214f, -0.00255f, -0.001063f, 0.001061f, -0.000978f, -0.00142f,
-0.003684f, -0.006136f, -0.008356f, -0.005926f, -0.00276f, -0.004772f, -0.000461f, 0.002821f, 0.000494f, -0.000653f,
-0.001204f, -0.000029f, -0.002751f, -0.003089f, 0.001814f, 0.003582f, 0.006291f, 0.005684f, 0.000308f, -0.002556f,
-0.003586f, -0.004965f, -0.003498f, 0.002958f, 0.006104f, 0.007744f, 0.009896f, 0.004786f, -0.001096f, -0.002311f,
-0.003484f, -0.008408f, -0.009474f, -0.002288f, 0.001439f, 0.004266f, 0.008758f, 0.009067f, 0.01037f, 0.009678f,
0.001858f, -0.001384f, 0.002987f, -0.002439f, -0.00772f, 0.002215f, 0.002481f, -0.003168f, 0.003929f, 0.004342f,
-0.001906f, 0.002266f, 0.004291f, -0.002715f, 0.000356f, 0.005977f, 0.001327f, 0.002889f, 0.004138f, 0.000145f,
0.002684f, 0.002808f, 0.001868f, 0.003499f, -0.000078f, -0.001491f, 0.003386f, 0.003311f, -0.000245f, 0.002129f,
0.00225f, -0.000783f, 0.001507f, 0.0056f, 0.006303f, 0.001282f, 0.001822f, 0.006468f, 0.000628f, 0.000149f,
0.0054f, 0.000426f, -0.000347f, 0.004807f, 0.001313f, -0.001952f, 0.002346f, 0.003555f, 0.000911f, 0.001053f,
0.002996f, 0.0029f, 0.001919f, 0.004126f, 0.002845f, -0.000069f, 0.00298f, 0.002418f, 0.000507f, 0.002607f,
0.001714f, 0.00079f, 0.003416f, 0.003299f, -0.000983f, 0.001146f, 0.004794f, 0.001093f, 0.002887f, 0.005774f,
0.000872f, -0.000265f, 0.003449f, 0.003274f, -0.000814f, 0.000028f, 0.002457f, -0.000399f, 0.000453f, 0.003403f,
0.001833f, 0.001256f, 0.002139f, 0.001622f, 0.001923f, 0.002577f, 0.002155f, 0.003288f, 0.003284f, 0.000648f,
0.000891f, 0.002942f, 0.001759f, -0.000533f, 0.002441f, 0.004062f, -0.000896f, -0.000164f, 0.003532f, 0.000943f,
0.000035f, 0.002364f, 0.001597f, 0.001414f, 0.004158f, 0.002122f, -0.000403f, 0.002528f, 0.0019f, 0.000273f,
0.001959f, 0.001166f, 0.000943f, 0.002321f, 0.001246f, 0.000847f, 0.001695f, 0.000476f, 0.001076f, 0.003328f,
0.002023f, 0.001234f, 0.002044f, 0.001035f, 0.000954f, 0.002494f, 0.002066f, 0.000254f, 0.00003f, -0.000178f,
0.000678f, 0.001974f, 0.00032f, 0.001338f, 0.002794f, 0.000255f, 0.000962f, 0.003233f, 0.00246f, 0.0022f,
0.002233f, 0.000573f, 0.000347f, 0.001299f, 0.000674f, 0.000803f, 0.001218f, 0.000923f, 0.000861f, 0.001087f,
0.001734f, 0.000383f, -0.000056f, 0.00125f, 0.000601f, 0.001413f, 0.002978f, 0.002372f, 0.000025f, -0.001132f,
0.00193f, 0.002593f, -0.000502f, -0.000331f, 0.002172f, 0.001819f, -0.000614f, -0.000099f, 0.001657f, 0.001539f,
0.001069f, 0.000851f, 0.001288f, 0.001224f, 0.00084f, 0.001649f, 0.000906f, -0.0006f, 0.001117f, 0.000993f,
-0.001701f, 0.001459f, 0.003032f, -0.001303f, -0.000012f, 0.00178f, -0.000797f, 0.001834f, 0.003707f, -0.001814f,
-0.000538f, 0.005445f, 0.000377f, -0.002421f, 0.002899f, 0.000695f, -0.001657f, 0.001628f, 0.000292f, -0.001201f,
0.001644f, 0.000248f, -0.001606f, 0.002586f, 0.001824f, -0.001846f, 0.000808f, 0.001542f, 0.00013f, 0.001683f,
0.001779f, -0.000588f, -0.000924f, 0.001019f, 0.000555f, -0.000184f, 0.001565f, 0.00099f, -0.001273f, -0.00007f,
0.001527f, 0.000343f, 0.000416f, 0.000149f, -0.000082f, 0.002113f, 0.000185f, -0.000604f, 0.002201f, -0.001287f,
-0.00237f, 0.002308f, 0.000229f, -0.001689f, 0.002637f, 0.000863f, -0.002754f, 0.000692f, 0.001511f, 0.000231f,
0.001726f, 0.000453f, -0.001181f, 0.00084f, 0.00194f, -0.000558f, -0.000918f, 0.001072f, -0.000886f, -0.001369f,
0.001659f, 0.000301f, -0.001584f, 0.000832f, 0.000381f, -0.001645f, 0.001132f, 0.000923f, -0.002264f, 0.000438f,
0.002124f, -0.000705f, 0.000131f, 0.002009f, -0.001233f, -0.002235f, 0.001575f, 0.001166f, -0.001415f, -0.000636f,
0.00102f, 0.001522f, -0.000291f, -0.001984f, 0.000249f, 0.001972f, -0.000815f, -0.0008f, 0.001585f, -0.000486f,
-0.0004f, 0.000567f, -0.002147f, -0.001021f, 0.00162f, 0.000197f, -0.001566f, -0.000026f, 0.001033f, -0.000755f,
-0.000597f, -0.000358f, -0.000145f, 0.001108f, -0.000636f, -0.000581f, 0.000957f, -0.000174f, -0.000359f, -0.000766f,
-0.001085f, 0.000783f, 0.00093f, -0.001152f, -0.001345f, 0.000918f, 0.000966f, -0.001802f, -0.001192f, 0.001023f,
-0.000214f, -0.000253f, 0.000461f, -0.000785f, 0.000143f, 0.000436f, -0.001242f, -0.000315f, 0.000723f, -0.001008f,
-0.000668f, 0.001526f, -0.00147f, -0.001854f, 0.002678f, -0.000688f, -0.002749f, 0.001794f, -0.000105f, -0.002599f,
0.000808f, 0.001184f, -0.001916f, -0.001526f, 0.000979f, 0.000774f, -0.001498f, -0.001078f, 0.001622f, -0.000527f,
-0.00224f, 0.00148f, 0.000426f, -0.002222f, 0.000281f, 0.000614f, -0.001232f, -0.000536f, 0.0005f, 0.000061f,
-0.000808f, -0.000698f, 0.000796f, -0.000204f, -0.002206f, 0.000468f, 0.000509f, -0.002325f, 0.000616f, 0.001052f,
-0.002409f, -0.000116f, 0.001327f, -0.001832f, -0.000959f, 0.00094f, -0.000857f, -0.000905f, 0.000571f, 0.000366f,
-0.001504f, -0.001605f, 0.001453f, 0.000195f, -0.001665f, 0.000767f, -0.000777f, -0.00169f, 0.001317f, 0.000083f,
-0.001896f, -0.00083f, 0.00003f, -0.000135f, -0.001046f, -0.000428f, 0.000898f, -0.000477f, -0.000831f, 0.000376f,
-0.000657f, -0.000827f, 0.000266f, 0.000142f, -0.000679f, -0.000908f, 0.000441f, -0.001035f, -0.002372f, 0.001316f,
0.000129f, -0.002771f, 0.001102f, 0.001512f, -0.001211f, 0.000153f, 0.000292f, -0.001566f, -0.001407f, 0.000261f,
0.000476f, -0.000772f, -0.000662f, -0.000937f, -0.000737f, 0.000621f, -0.000803f, -0.000718f, 0.000433f, -0.001012f,
0.000575f, 0.001007f, -0.001977f, -0.000685f, 0.000426f, -0.000968f, 0.000266f, -0.000035f, -0.001859f, 0.000311f,
0.001293f, -0.001296f, -0.001443f, 0.000048f, -0.000634f, -0.001628f, 0.000247f, 0.001404f, -0.000788f, -0.00063f,
0.000435f, -0.001161f, -0.000224f, 0.001187f, -0.001166f, -0.000895f, 0.001094f, -0.001456f, -0.001538f, 0.000728f,
-0.001159f, -0.000639f, 0.000075f, -0.001445f, 0.001254f, 0.001274f, -0.001306f, 0.000428f, -0.000345f, -0.002298f,
0.000657f, 0.000471f, -0.002536f, 0.000585f, 0.001691f, -0.001932f, -0.000589f, 0.000471f, -0.001388f, -0.000725f,
-0.000107f, 0.000149f, 0.000361f, -0.000605f, -0.000403f, 0.000313f, -0.000178f, -0.000611f, -0.000342f, 0.000034f,
0.000162f, -0.00009f, -0.000416f, -0.000923f, -0.001186f, -0.000701f, -0.000834f, -0.000255f, 0.001199f, 0.000464f,
-0.000089f, 0.000513f, -0.000651f, -0.001231f, 0.00049f, 0.000827f, -0.00119f, -0.001549f, 0.000131f, -0.000125f,
-0.001062f, -0.000115f, -0.000429f, -0.001383f, 0.000315f, 0.001308f, 0.00041f, -0.000164f, -0.000932f, -0.000308f,
0.000716f, -0.000778f, -0.000821f, 0.000572f, -0.000492f, -0.00056f, 0.000161f, -0.00085f, -0.00039f, -0.00006f,
-0.000807f, 0.000085f, 0.000463f, -0.00028f, -0.000283f, 0.000385f, -0.000243f, -0.001141f, 0.000591f, 0.000621f,
-0.001096f, -0.000133f, 0.000061f, -0.000727f, -0.000102f, -0.000197f, -0.000884f, -0.00026f, 0.000266f, -0.000513f,
0.000162f, 0.000996f, -0.000983f, -0.001039f, 0.001268f, -0.000151f, -0.001414f, 0.001271f, 0.000362f, -0.001995f,
0.000316f, 0.000238f, -0.001903f, -0.000121f, 0.0008f, -0.000565f, 0.000314f, 0.000702f, -0.001232f, -0.000262f,
0.001034f, -0.00057f, -0.000272f, 0.000516f, 0.00006f, -0.000029f, -0.000451f, -0.000302f, -0.000526f, -0.000668f,
0.000448f, -0.000073f, -0.000712f, 0.000304f, 0.000452f, -0.000151f, -0.00065f, -0.00056f, 0.000275f, 0.00006f,
0.000037f, 0.000561f, -0.000205f, -0.000172f, -0.000561f, -0.001417f, 0.00019f, 0.000357f, -0.000478f, 0.000508f,
0.000753f, 0.000167f, -0.00059f, -0.000559f, 0.000097f, 0.000256f, 0.000307f, -0.000729f, -0.000521f, 0.000907f,
-0.000231f, -0.000726f, -0.000108f, -0.001015f, -0.000201f, 0.000898f, -0.000167f, 0.000473f, 0.000712f, -0.001424f,
-0.000915f, 0.000683f, 0.000054f, -0.000151f, 0.000399f, 0.000427f, 0.000581f, 0.000071f, -0.000949f, -0.000305f,
-0.000026f, -0.000943f, 0.000195f, 0.001016f, -0.000588f, -0.000497f, 0.000693f, -0.000669f, -0.000691f, 0.000983f,
-0.000394f, -0.00014f, 0.001346f, -0.00062f, -0.000384f, 0.000752f, -0.001168f, -0.001549f, 0.000352f, 0.001507f,
0.00086f, -0.000248f, -0.000584f, -0.000044f, 0.00049f, -0.000001f, -0.000285f, -0.000282f, 0.000046f, 0.000577f,
-0.000267f, -0.000993f, -0.000212f, 0.000457f, -0.000164f, -0.000058f, 0.000655f, -0.000212f, -0.000309f, 0.000125f,
-0.000203f, 0.00006f, -0.000079f, -0.000337f, -0.000072f, 0.000514f, 0.000583f, -0.000129f, 0.000346f, 0.000268f,
-0.000784f, 0.000009f, 0.000831f, -0.000165f, -0.000611f, 0.000063f, -0.000243f, -0.000132f, 0.000619f, -0.000382f,
-0.000734f, 0.000502f, 0.000571f, 0.000155f, 0.000152f, -0.000977f, -0.000755f, 0.001367f, 0.000313f, -0.000658f,
0.000795f, 0.000138f, -0.000509f, -0.000068f, 0.000088f, -0.00022f, -0.0008f, 0.000876f, 0.000911f, -0.001255f,
0.000261f, 0.000914f, -0.000999f, -0.000167f, 0.000515f, -0.000251f, 0.000602f, 0.000933f, 0.000041f, -0.00051f,
-0.0009f, -0.00027f, 0.000557f, 0.000262f, -0.000067f, 0.000095f, 0.000315f, 0.000408f, -0.000179f, -0.001235f,
-0.000025f, 0.001313f, -0.000165f, -0.000012f, 0.000607f, -0.000376f, 0.000329f, 0.000199f, -0.001177f, -0.00052f,
0.000507f, 0.00033f, 0.000483f, 0.00049f, -0.000734f, -0.000066f, 0.000539f, -0.001139f, 0.000167f, 0.001423f,
-0.000318f, 0.000024f, 0.000775f, -0.000113f, -0.000416f, 0.000088f, 0.000311f, -0.000584f, -0.000164f, 0.001249f,
-0.000294f, -0.001043f, 0.000742f, -0.000173f, -0.000816f, 0.000946f, 0.000086f, -0.000667f, 0.001098f, 0.000344f,
-0.001103f, 0.000744f, 0.000768f, -0.001443f, 0.000049f, 0.001006f, -0.000734f, 0.000524f, 0.00096f, -0.001124f,
-0.000104f, 0.00095f, -0.00056f, -0.000458f, 0.001034f, 0.000316f, -0.000838f, 0.000721f, 0.000899f, -0.000889f,
-0.00012f, 0.000162f, -0.000601f, 0.000487f, 0.000396f, -0.000743f, -0.000422f, 0.000423f, 0.000503f, -0.000228f,
-0.000144f, 0.000815f, 0.000348f, -0.000834f, 0.000376f, 0.001062f, -0.000732f, 0.000179f, 0.000947f, -0.00132f,
-0.00076f, 0.000953f, 0.000127f, -0.000466f, 0.000665f, 0.000877f, -0.000487f, -0.000058f, 0.000332f, -0.000532f,
0.000175f, 0.000333f, -0.000081f, 0.000294f, -0.000232f, -0.000116f, 0.000779f, 0.000052f, -0.000797f, -0.000242f,
0.000326f, 0.000024f, -0.00027f, 0.000794f, 0.000759f, -0.001158f, -0.000063f, 0.001238f, -0.00064f, -0.000446f,
0.000731f, 0.000008f, 0.000227f, 0.000468f, -0.000845f, -0.00052f, 0.000904f, -0.000283f, -0.000684f, 0.001126f,
0.000506f, -0.000674f, 0.000309f, 0.000488f, -0.000623f, -0.000088f, 0.000794f, -0.000433f, -0.000202f, 0.00117f,
-0.000243f, -0.000665f, 0.000754f, -0.000598f, -0.001153f, 0.001423f, 0.000569f, -0.001418f, 0.001055f, 0.001222f,
-0.001324f, 0.000013f, 0.000505f, -0.000991f, 0.000398f, 0.000702f, -0.000538f, 0.000167f, 0.000438f, 0.000344f,
0.00019f, -0.000773f, -0.000569f, 0.000401f, 0.000604f, -0.000296f, -0.000357f, 0.000778f, 0.000249f, -0.000342f,
0.00017f, 0.000047f, -0.000351f, -0.000015f, 0.000719f, 0.000088f, -0.000287f, 0.000405f, -0.000049f, -0.000191f,
-0.000068f, -0.000245f, 0.000523f, 0.000321f,0.0f,
    };

   
    const float InputEQ_JSX[1024] = {
        0.039847f, 0.267791f, 0.727224f, 1.0f, 0.74584f, 0.43629f, 0.439735f, 0.357419f, 0.144325f, 0.113269f,
0.101818f, -0.003421f, -0.09765f, -0.156688f, -0.140013f, -0.181919f, -0.308545f, -0.323486f, -0.301179f, -0.332216f,
-0.375763f, -0.405981f, -0.37821f, -0.377057f, -0.4074f, -0.390396f, -0.370674f, -0.349758f, -0.348363f, -0.351987f,
-0.311693f, -0.284746f, -0.265689f, -0.249485f, -0.23049f, -0.188108f, -0.170369f, -0.144471f, -0.10764f, -0.08494f,
-0.054275f, -0.038229f, -0.010007f, 0.020348f, 0.030841f, 0.050131f, 0.060312f, 0.080545f, 0.09623f, 0.09309f,
0.105028f, 0.111216f, 0.119757f, 0.123825f, 0.120425f, 0.129523f, 0.128869f, 0.131549f, 0.130824f, 0.125407f,
0.124734f, 0.110772f, 0.107594f, 0.106492f, 0.100483f, 0.092991f, 0.076972f, 0.078076f, 0.077263f, 0.072702f,
0.069815f, 0.057908f, 0.055378f, 0.046121f, 0.041748f, 0.045075f, 0.03373f, 0.024278f, 0.016139f, 0.017312f,
0.018398f, 0.011632f, 0.011125f, 0.008187f, 0.011651f, 0.008552f, 0.00179f, 0.008124f, 0.008754f, 0.00788f,
0.00377f, 0.004891f, 0.01039f, 0.007323f, 0.008602f, 0.003197f, 0.002972f, 0.008843f, 0.00417f, 0.001347f,
-0.002727f, 0.001521f, 0.005869f, 0.00435f, 0.009439f, 0.011664f, 0.016329f, 0.013467f, 0.012876f, 0.024089f,
0.024951f, 0.025178f, 0.019985f, 0.015877f, 0.021155f, 0.021022f, 0.020943f, 0.019423f, 0.023295f, 0.021126f,
0.011053f, 0.016677f, 0.022614f, 0.023161f, 0.01399f, 0.001366f, 0.004292f, 0.010532f, 0.011353f, 0.002725f,
-0.001858f, -0.00021f, 0.000937f, 0.00863f, 0.006097f, 0.001325f, 0.002606f, 0.004278f, 0.009097f, 0.007241f,
0.005796f, 0.002876f, 0.003663f, 0.009177f, 0.003564f, 0.003916f, 0.005297f, 0.004023f, 0.007002f, 0.006464f,
0.006647f, 0.001348f, 0.000529f, 0.006302f, 0.007927f, 0.008194f, 0.001436f, -0.000036f, 0.003871f, 0.006041f,
0.006603f, 0.001871f, 0.002829f, 0.00335f, 0.004569f, 0.006495f, 0.002729f, 0.004157f, 0.003958f, 0.004993f,
0.005941f, 0.002776f, 0.003112f, 0.002083f, 0.005037f, 0.004448f, 0.001634f, 0.002176f, -0.001014f, 0.004537f,
0.007094f, 0.002471f, 0.001581f, 0.000362f, 0.002051f, 0.003045f, 0.005742f, 0.004934f, 0.000261f, 0.000593f,
-0.001288f, 0.000606f, 0.002689f, 0.002902f, 0.002583f, -0.003537f, -0.003747f, -0.000617f, 0.004471f, 0.005465f,
-0.001322f, -0.001094f, -0.000886f, -0.000121f, 0.001504f, 0.000467f, 0.001395f, -0.001812f, -0.002636f, -0.001099f,
-0.001369f, -0.0015f, -0.002839f, -0.00055f, 0.00204f, 0.00019f, -0.006152f, -0.004993f, 0.002868f, 0.00154f,
-0.000643f, -0.002465f, -0.003377f, -0.003014f, -0.004191f, 0.000453f, -0.000302f, -0.003124f, -0.00241f, -0.004917f,
-0.005264f, -0.002987f, 0.002613f, 0.000335f, -0.005648f, -0.003368f, -0.004212f, -0.003817f, -0.001826f, 0.000194f,
0.000072f, -0.007159f, -0.007747f, -0.003625f, -0.002073f, -0.004064f, -0.00463f, -0.001704f, -0.005456f, -0.008895f,
-0.007406f, -0.000317f, 0.002693f, -0.005991f, -0.008162f, -0.007093f, -0.004039f, 0.00039f, -0.003646f, -0.005157f,
-0.006351f, -0.008491f, -0.005351f, -0.001388f, -0.001996f, -0.006517f, -0.007621f, -0.007217f, -0.002572f, 0.000495f,
-0.005526f, -0.007879f, -0.006009f, -0.003447f, -0.004092f, -0.004781f, -0.003437f, -0.008079f, -0.008389f, -0.005563f,
-0.003678f, -0.00199f, -0.005667f, -0.007571f, -0.008306f, -0.005972f, -0.002869f, -0.002376f, -0.000881f, -0.006868f,
-0.010301f, -0.006694f, -0.003718f, -0.001647f, -0.005127f, -0.007086f, -0.007685f, -0.007824f, -0.004857f, -0.004636f,
-0.004504f, -0.004972f, -0.005608f, -0.006277f, -0.006821f, -0.005499f, -0.003593f, -0.000671f, -0.006145f, -0.010609f,
-0.004327f, -0.002241f, -0.004326f, -0.005843f, -0.005717f, -0.006744f, -0.007192f, -0.001623f, -0.000449f, -0.005866f,
-0.010198f, -0.005302f, 0.000605f, -0.003866f, -0.005483f, -0.004426f, -0.005347f, -0.005194f, -0.004893f, -0.002955f,
-0.002171f, -0.003983f, -0.009672f, -0.007844f, 0.000946f, -0.002745f, -0.006827f, -0.003159f, -0.002474f, -0.006034f,
-0.006405f, -0.00033f, -0.001219f, -0.006789f, -0.006103f, -0.00297f, -0.002645f, -0.005059f, -0.004967f, -0.004651f,
-0.004139f, -0.003146f, -0.0041f, -0.004391f, -0.004899f, -0.0034f, -0.002505f, -0.002527f, -0.002967f, -0.004985f,
-0.002194f, -0.003081f, -0.004414f, -0.001425f, -0.004166f, -0.004534f, -0.001804f, -0.001243f, -0.004129f, -0.005807f,
-0.000785f, 0.000391f, -0.001082f, -0.004241f, -0.006235f, -0.00071f, 0.000541f, -0.002285f, -0.003997f, -0.002607f,
-0.000201f, -0.002809f, -0.002734f, -0.000287f, -0.001902f, -0.005278f, -0.003188f, 0.002518f, 0.001568f, -0.003597f,
-0.006461f, -0.001339f, 0.003885f, 0.000086f, -0.003043f, -0.003322f, -0.002382f, -0.001772f, -0.000211f, 0.001377f,
-0.003255f, -0.004393f, -0.000931f, 0.000447f, -0.00033f, -0.002292f, -0.001666f, -0.000622f, 0.000523f, -0.001248f,
-0.002089f, 0.001305f, -0.001007f, -0.001905f, 0.0002f, -0.000106f, -0.000502f, -0.001005f, 0.000299f, -0.001321f,
-0.000948f, 0.002186f, 0.00014f, -0.000463f, -0.000126f, -0.001071f, -0.0005f, 0.003276f, 0.00281f, -0.004016f,
-0.001545f, 0.003174f, 0.001151f, -0.000721f, 0.00008f, 0.001981f, -0.000185f, 0.000785f, 0.002399f, -0.000538f,
-0.000079f, -0.000145f, 0.000969f, 0.00394f, 0.003136f, -0.000953f, -0.002848f, 0.001166f, 0.001846f, 0.002048f,
0.003884f, 0.000907f, -0.001604f, -0.001183f, 0.002015f, 0.00244f, 0.001493f, 0.002504f, 0.000731f, 0.000453f,
-0.001134f, -0.00031f, 0.006153f, 0.005773f, -0.000354f, -0.003619f, 0.000253f, 0.003082f, 0.003088f, 0.00596f,
0.002338f, -0.00361f, -0.002196f, 0.003856f, 0.007025f, 0.003105f, -0.001154f, -0.00171f, 0.002207f, 0.004071f,
0.002f, 0.002651f, 0.002231f, 0.000877f, 0.000109f, 0.00167f, 0.004335f, 0.002433f, 0.001282f, 0.001566f,
0.002756f, 0.003235f, 0.000862f, 0.001892f, 0.002389f, 0.00095f, 0.002114f, 0.003219f, 0.002426f, 0.002661f,
0.003493f, -0.000443f, -0.001025f, 0.00425f, 0.005683f, 0.004108f, 0.000314f, -0.001254f, 0.001727f, 0.003709f,
0.003751f, 0.001912f, 0.002168f, 0.00305f, 0.000112f, 0.000261f, 0.004245f, 0.004435f, 0.002528f, 0.00182f,
0.000906f, 0.002146f, 0.003342f, 0.00281f, 0.00313f, 0.002177f, 0.00191f, 0.001923f, 0.001984f, 0.003028f,
0.001319f, 0.001246f, 0.003328f, 0.003447f, 0.001742f, 0.000661f, 0.00253f, 0.003305f, 0.004203f, 0.003669f,
-0.000566f, 0.000455f, 0.00468f, 0.003842f, 0.000567f, 0.0013f, 0.00334f, 0.00251f, 0.001434f, 0.001328f,
0.003102f, 0.00275f, 0.00117f, 0.002457f, 0.002803f, 0.003366f, 0.002397f, 0.000673f, 0.001629f, 0.002522f,
0.003534f, 0.002613f, 0.001873f, 0.001757f, 0.000161f, 0.000004f, 0.001579f, 0.00561f, 0.005138f, -0.000051f,
-0.001498f, 0.000439f, 0.004552f, 0.005647f, 0.004043f, 0.0011f, -0.002384f, 0.000381f, 0.003795f, 0.003771f,
0.003193f, 0.002568f, -0.000187f, -0.002204f, 0.002544f, 0.004677f, 0.003133f, 0.001954f, 0.000117f, 0.001731f,
0.001666f, 0.002465f, 0.004893f, 0.00223f, -0.0012f, -0.001355f, 0.003853f, 0.005529f, 0.000834f, -0.00177f,
-0.000797f, 0.003244f, 0.003526f, 0.002526f, 0.001667f, -0.00115f, 0.001163f, 0.002689f, 0.003223f, 0.003471f,
-0.000244f, -0.000674f, 0.000587f, 0.00219f, 0.002854f, 0.000545f, 0.000418f, 0.00153f, 0.000545f, -0.001011f,
0.001871f, 0.004012f, 0.001482f, 0.000564f, 0.0001f, 0.001442f, 0.002926f, 0.000764f, 0.00073f, 0.001797f,
0.000137f, -0.000288f, 0.002156f, 0.001442f, -0.000775f, 0.000076f, 0.001198f, 0.002873f, 0.002139f, -0.00071f,
-0.000218f, 0.002143f, 0.002784f, 0.000548f, -0.000052f, 0.000876f, 0.000998f, 0.0012f, 0.000067f, -0.000282f,
0.00001f, 0.000425f, 0.001097f, 0.001404f, 0.001158f, -0.001347f, -0.000416f, 0.002845f, 0.002414f, 0.000565f,
-0.000236f, 0.000674f, -0.000146f, 0.000471f, 0.001674f, -0.000534f, 0.000585f, 0.00066f, -0.001682f, -0.000977f,
0.001266f, 0.002133f, -0.001043f, -0.000662f, 0.00264f, 0.001122f, -0.001635f, -0.001761f, 0.001758f, 0.003397f,
0.001002f, -0.001953f, -0.002678f, 0.000036f, 0.000802f, 0.000733f, 0.000902f, -0.000697f, -0.00162f, -0.000852f,
0.002176f, 0.002231f, -0.000992f, -0.001224f, 0.000791f, 0.000687f, -0.001509f, 0.000313f, 0.002135f, -0.000325f,
-0.002532f, -0.002367f, 0.001084f, 0.001784f, -0.000958f, -0.002266f, -0.000934f, 0.002185f, 0.000727f, -0.001245f,
-0.000339f, -0.000135f, 0.000602f, 0.000145f, -0.000414f, -0.00086f, -0.000723f, 0.000395f, -0.000519f, -0.001197f,
-0.001859f, -0.000566f, 0.001676f, 0.000015f, -0.001673f, -0.001666f, -0.000424f, -0.000092f, 0.000139f, 0.001487f,
-0.000528f, -0.002403f, -0.002111f, -0.000796f, 0.001639f, 0.001103f, -0.001888f, -0.003125f, -0.001372f, 0.000478f,
0.001079f, -0.00008f, -0.00212f, -0.001042f, -0.000136f, -0.000558f, 0.000283f, -0.000088f, -0.002014f, -0.002197f,
0.000131f, 0.000115f, -0.00149f, -0.001131f, -0.000516f, -0.000583f, -0.001788f, -0.001755f, 0.000179f, 0.0013f,
-0.001057f, -0.003323f, 0.000155f, 0.000932f, -0.001525f, -0.000943f, -0.000598f, -0.000833f, -0.002154f, -0.000924f,
0.000985f, -0.001269f, -0.001905f, -0.002439f, -0.001445f, 0.001874f, 0.000553f, -0.002699f, -0.003548f, -0.000772f,
0.001371f, -0.000911f, -0.002002f, -0.000138f, -0.00069f, -0.003002f, -0.00069f, 0.001534f, -0.00158f, -0.003507f,
-0.001047f, 0.001347f, -0.000097f, -0.001815f, -0.001656f, -0.001605f, -0.00168f, -0.000861f, 0.001184f, -0.000194f,
-0.002705f, -0.002039f, -0.001395f, -0.000274f, -0.000247f, -0.000952f, -0.001092f, -0.002031f, -0.001038f, -0.000424f,
-0.001346f, -0.001202f, -0.000561f, -0.000412f, -0.00108f, -0.001489f, -0.001229f, -0.000801f, -0.001741f, -0.000954f,
0.001419f, -0.000742f, -0.003199f, -0.002443f, 0.000135f, 0.000893f, -0.001173f, -0.000741f, -0.001328f, -0.00234f,
-0.001229f, -0.000857f, -0.0006f, -0.001187f, 0.000094f, -0.000697f, -0.003359f, -0.000527f, 0.000764f, -0.000652f,
-0.001762f, -0.001525f, 0.000692f, -0.000247f, -0.001641f, -0.001488f, -0.001328f, -0.001443f, -0.001457f, -0.000079f,
-0.000347f, -0.001388f, -0.001813f, -0.000832f, 0.000381f, -0.001753f, -0.002024f, 0.000217f, 0.000878f, -0.000935f,
-0.002492f, -0.000668f, -0.000618f, -0.001364f, -0.000215f, -0.000473f, -0.001571f, -0.00199f, -0.000353f, 0.000721f,
-0.000769f, -0.001887f, -0.001074f, 0.000088f, -0.000161f, -0.000041f, -0.000601f, -0.001429f, -0.000624f, -0.000839f,
-0.001285f, -0.000432f, 0.000189f, -0.00191f, -0.003083f, -0.000082f, 0.001284f, -0.000179f, -0.001722f, -0.00106f,
-0.000757f, -0.001811f, 0.001338f, 0.002153f, -0.002094f, -0.002967f, -0.000187f, 0.000558f, -0.001621f, -0.000959f,
0.000006f, -0.00103f, -0.000809f, -0.001065f, -0.00084f, -0.000312f, 0.000122f, 0.000052f, -0.000404f, 0.00033f,
-0.001289f, -0.001797f, 0.000333f, 0.000747f, 0.000002f, -0.00151f, -0.001174f, -0.000373f, -0.000675f, -0.00032f,
-0.000721f, -0.000626f, 0.000266f, 0.00043f, -0.000657f, -0.001231f, -0.000248f, 0.000876f, 0.001126f, -0.001343f,
-0.002238f, -0.000372f, 0.000447f, 0.000291f, -0.001024f, -0.000687f, -0.000827f, -0.001487f, 0.000578f, 0.000785f,
-0.000263f, -0.001306f, -0.000901f, 0.000443f, -0.000343f, 0.000612f, 0.000972f, -0.000763f, -0.00163f, -0.001122f,
0.000509f, 0.000421f, 0.000024f, -0.000119f, -0.000266f, -0.000985f, -0.002041f, 0.000938f, 0.002841f, -0.000073f,
-0.002473f, -0.000195f, 0.002246f, -0.000585f, -0.001282f, 0.000505f, 0.000457f, -0.000586f, -0.001581f, 0.000915f,
0.001185f, -0.001345f, -0.000728f, 0.000143f, 0.000074f, 0.000173f, 0.000954f, 0.000021f, -0.000803f, 0.000265f,
-0.000638f, -0.000132f, 0.001448f, 0.000677f, -0.00182f, -0.002536f, 0.001636f, 0.003091f, -0.000627f, -0.002887f,
-0.000703f, 0.001412f, 0.00031f, 0.000981f, 0.000798f, -0.001445f, -0.001486f, 0.000134f, 0.002516f, 0.001741f,
-0.001835f, -0.002608f, 0.001044f, 0.002482f, -0.000504f, -0.000424f, 0.000112f, -0.000509f, -0.000056f, 0.000704f,
0.001412f, -0.000665f, -0.000252f, 0.001023f, -0.000573f, 0.000055f, -0.000071f, 0.000216f, 0.001275f, 0.00072f,
-0.000368f, -0.001579f, 0.000357f, 0.000919f,
    };

        const float InputEQ_DrZ[1024] = {
        0.029045f, 0.219471f, 0.669307f, 1.0f, 0.636624f, -0.068789f, -0.255908f, -0.092692f, -0.09596f,
-0.085594f, -0.075874f, -0.19949f, -0.203271f, -0.160946f, -0.161093f, -0.082953f, -0.108686f, -0.180949f, -0.13749f,
-0.129077f, -0.117624f, -0.088127f, -0.101379f, -0.083914f, -0.091852f, -0.100947f, -0.060966f, -0.044903f, -0.041805f,
-0.064177f, -0.071165f, -0.031258f, -0.021394f, -0.014549f, -0.015234f, -0.035263f, -0.030101f, -0.017484f, 0.001152f,
0.004671f, -0.004709f, -0.008919f, -0.017837f, 0.00181f, 0.012972f, 0.009464f, 0.017325f, -0.001958f, -0.008488f,
-0.007973f, -0.020025f, -0.007509f, -0.003906f, -0.003766f, -0.000919f, -0.012493f, -0.008819f, 0.005393f, 0.00947f,
-0.002875f, -0.007751f, 0.002807f, 0.006538f, 0.014846f, 0.018507f, 0.013422f, 0.005674f, -0.001758f, 0.007434f,
0.004505f, -0.003329f, 0.005654f, 0.003285f, -0.004183f, -0.00787f, -0.007184f, -0.000046f, 0.005904f, 0.012669f,
0.012708f, 0.008159f, 0.009115f, 0.01549f, 0.019241f, 0.016392f, 0.015483f, 0.012179f, 0.009849f, 0.011919f,
0.013367f, 0.012923f, 0.004174f, 0.001167f, 0.004688f, 0.007655f, 0.009979f, -0.001159f, -0.003902f, 0.006451f,
0.007178f, 0.002802f, -0.00162f, 0.001084f, 0.007434f, 0.01191f, 0.011725f, 0.003805f, 0.005672f, 0.011431f,
0.006846f, 0.000664f, 0.001019f, 0.004274f, 0.006258f, 0.010713f, 0.004242f, 0.000565f, 0.012866f, 0.009366f,
0.0006f, -0.001283f, -0.001268f, 0.008777f, 0.008943f, 0.003381f, 0.008958f, 0.009807f, 0.003717f, 0.00397f,
0.007376f, 0.007754f, 0.009351f, 0.00591f, 0.003737f, 0.006986f, 0.004591f, 0.008368f, 0.009019f, 0.000607f,
0.002537f, 0.007499f, 0.006406f, 0.00081f, 0.00346f, 0.00856f, 0.001444f, 0.002107f, 0.004654f, 0.000492f,
0.003336f, 0.004277f, 0.001552f, 0.001695f, 0.004595f, 0.006166f, 0.000415f, -0.004961f, 0.000685f, 0.01008f,
0.007393f, -0.002853f, -0.004424f, 0.003742f, 0.006186f, 0.002437f, 0.002006f, -0.001702f, 0.002402f, 0.005497f,
-0.00381f, 0.00378f, 0.005903f, -0.004297f, 0.002386f, 0.003422f, -0.000417f, 0.001355f, 0.001927f, 0.003251f,
0.000304f, 0.001176f, 0.002308f, 0.00091f, 0.002668f, -0.002127f, 0.0016f, 0.008803f, -0.001916f, -0.00337f,
0.005078f, 0.001214f, 0.002174f, 0.003178f, -0.003033f, 0.003182f, 0.004538f, -0.003189f, 0.001252f, 0.005106f,
0.001536f, -0.001016f, 0.000796f, 0.002474f, 0.001033f, 0.001683f, 0.000069f, 0.000707f, 0.002388f, -0.000304f,
0.002164f, 0.001088f, -0.002115f, 0.002294f, 0.003242f, -0.001088f, -0.000747f, 0.004519f, 0.001324f, -0.002488f,
0.002731f, 0.002204f, 0.002047f, 0.003759f, -0.003128f, -0.003435f, 0.003768f, 0.001238f, 0.00055f, 0.005973f,
-0.00249f, -0.005761f, 0.004938f, 0.003152f, 0.000317f, 0.002195f, -0.001541f, -0.001462f, 0.002398f, 0.00419f,
0.001295f, -0.002904f, -0.001693f, 0.003024f, 0.003228f, -0.001344f, -0.00093f, 0.000725f, 0.001163f, 0.001379f,
-0.001376f, 0.000993f, 0.001776f, -0.00179f, 0.001584f, 0.003008f, -0.001886f, -0.002024f, 0.002311f, 0.001927f,
-0.000343f, -0.001274f, -0.000478f, 0.004029f, 0.001371f, -0.003527f, -0.000669f, 0.003029f, 0.003857f, -0.003761f,
-0.006329f, 0.004333f, 0.006311f, -0.001141f, -0.004266f, 0.000392f, 0.003743f, -0.00086f, -0.00136f, 0.002339f,
0.001006f, -0.001839f, -0.00272f, 0.000215f, 0.005242f, 0.001595f, -0.004961f, -0.001875f, 0.001393f, 0.002806f,
0.001739f, -0.004154f, -0.001003f, 0.003277f, -0.0009f, -0.002606f, 0.000159f, 0.002094f, -0.001661f, -0.002433f,
0.002574f, 0.001507f, -0.002469f, -0.002996f, 0.000165f, 0.001951f, -0.000642f, -0.000663f, 0.000414f, -0.000397f,
-0.000588f, -0.001559f, -0.000183f, 0.00344f, -0.000024f, -0.003177f, 0.001143f, 0.000929f, -0.001084f, -0.000803f,
-0.001324f, 0.000776f, 0.000395f, -0.001143f, -0.001017f, -0.000741f, 0.000927f, -0.000966f, -0.001045f, 0.001123f,
-0.000893f, -0.001614f, -0.000914f, 0.000368f, 0.001244f, -0.00031f, -0.002544f, -0.002212f, 0.002229f, 0.001538f,
-0.00343f, -0.002722f, 0.001103f, 0.001931f, -0.00053f, -0.001437f, -0.00292f, -0.003149f, 0.002338f, 0.002596f,
-0.001542f, -0.001431f, -0.002672f, -0.003397f, 0.00259f, 0.004207f, -0.002148f, -0.003383f, -0.001557f, -0.001532f,
0.000987f, 0.003314f, 0.000791f, -0.004624f, -0.004079f, 0.000872f, 0.002589f, 0.001543f, -0.002665f, -0.004441f,
-0.000665f, 0.002012f, 0.000984f, -0.001153f, -0.002228f, -0.002412f, 0.001232f, 0.002007f, -0.003721f, -0.002984f,
0.000616f, 0.000867f, 0.000883f, -0.002492f, -0.004375f, -0.000729f, 0.001672f, 0.000928f, -0.001027f, -0.003254f,
-0.000007f, 0.00265f, -0.002957f, -0.001772f, 0.002127f, -0.001564f, -0.001388f, -0.000573f, 0.000046f, 0.001357f,
-0.002779f, -0.003009f, 0.000652f, 0.001469f, -0.000023f, -0.003379f, -0.002436f, 0.001152f, 0.000787f, 0.000058f,
-0.000619f, -0.003268f, -0.002277f, 0.000693f, -0.000022f, 0.000105f, -0.000357f, -0.003563f, -0.001358f, 0.002847f,
-0.0003f, -0.003458f, -0.000149f, 0.001545f, -0.000997f, -0.002889f, -0.001275f, 0.001944f, 0.001536f, -0.001734f,
-0.004784f, -0.00202f, 0.004255f, 0.001579f, -0.00398f, -0.003512f, 0.000134f, 0.002704f, -0.001208f, -0.004191f,
0.000299f, 0.002922f, -0.001097f, -0.003689f, -0.00067f, 0.000498f, 0.000217f, 0.000875f, -0.001507f, -0.002317f,
-0.000429f, -0.000366f, -0.000173f, 0.000174f, -0.001685f, -0.002675f, -0.000169f, 0.002239f, 0.00041f, -0.003156f,
-0.001961f, 0.000553f, -0.000254f, 0.000162f, 0.000885f, -0.001072f, -0.003214f, -0.000191f, 0.002995f, -0.002111f,
-0.003706f, 0.000226f, 0.001552f, 0.001714f, -0.002729f, -0.003421f, 0.001341f, -0.000147f, -0.000553f, 0.000672f,
-0.001158f, -0.000086f, -0.000252f, -0.003452f, -0.001432f, 0.003733f, 0.002044f, -0.004554f, -0.003387f, 0.002936f,
0.000893f, -0.002146f, 0.000749f, -0.000307f, -0.002029f, -0.000561f, -0.000033f, 0.000983f, -0.00019f, -0.003248f,
-0.001446f, 0.003449f, 0.000525f, -0.00489f, -0.00042f, 0.00182f, 0.000037f, 0.000885f, -0.002101f, -0.002034f,
0.000474f, 0.000532f, 0.002069f, -0.002493f, -0.005159f, 0.003148f, 0.004575f, -0.002744f, -0.004408f, -0.001394f,
0.001583f, 0.002356f, -0.001028f, -0.002988f, -0.000311f, 0.00164f, 0.000022f, -0.000932f, 0.000748f, 0.000312f,
-0.002124f, -0.002283f, 0.00094f, 0.003839f, 0.000611f, -0.004648f, -0.003406f, 0.001939f, 0.00268f, 0.000791f,
0.000198f, -0.002823f, -0.002377f, 0.001334f, 0.001333f, 0.001863f, -0.000876f, -0.004576f, 0.000345f, 0.003627f,
-0.000267f, -0.001969f, -0.00127f, -0.001123f, 0.00162f, 0.001675f, -0.003106f, -0.002425f, 0.002884f, 0.003028f,
-0.002041f, -0.00278f, 0.000319f, 0.001485f, 0.001993f, -0.002138f, -0.002888f, 0.00294f, 0.000477f, -0.002291f,
0.000313f, -0.000162f, -0.000438f, 0.000726f, 0.000284f, -0.001101f, -0.000301f, 0.000366f, 0.000392f, 0.001395f,
-0.001578f, -0.001595f, 0.002866f, 0.000744f, -0.002674f, -0.000714f, 0.001773f, 0.000687f, -0.001643f, -0.002012f,
-0.000215f, 0.002241f, 0.001138f, -0.001345f, -0.000929f, -0.000152f, 0.000171f, 0.000935f, 0.000784f, -0.00044f,
-0.000537f, 0.000228f, 0.000489f, -0.000249f, -0.000846f, 0.00118f, 0.001783f, -0.000958f, -0.002882f, -0.001416f,
0.002692f, 0.00283f, -0.000695f, -0.002482f, -0.001469f, 0.002008f, 0.001591f, -0.001152f, 0.000237f, 0.000081f,
-0.001173f, 0.000496f, 0.000327f, 0.000377f, 0.001441f, -0.001275f, -0.001437f, 0.000598f, -0.000078f, 0.000975f,
0.000728f, -0.000158f, 0.000195f, -0.000803f, 0.000536f, 0.000793f, 0.000534f, 0.000679f, -0.00222f, -0.000164f,
0.002738f, -0.000619f, -0.002214f, 0.000873f, 0.002483f, -0.001183f, -0.0021f, 0.002f, 0.002103f, -0.001394f,
-0.002397f, 0.000892f, 0.003071f, 0.000066f, -0.001916f, 0.000164f, 0.000178f, -0.001332f, 0.001493f, 0.003084f,
-0.001129f, -0.003749f, -0.000227f, 0.003882f, 0.002204f, -0.001946f, -0.002735f, 0.000639f, 0.003356f, 0.000896f,
-0.001765f, -0.000949f, 0.000874f, 0.001177f, 0.000116f, -0.000501f, -0.001327f, -0.00056f, 0.001962f, 0.00226f,
-0.000409f, -0.002313f, -0.000691f, 0.001264f, 0.002813f, 0.001153f, -0.003945f, -0.001585f, 0.004536f, 0.002878f,
-0.002296f, -0.002383f, 0.000083f, 0.000633f, 0.002184f, 0.000975f, -0.002273f, -0.000814f, 0.001341f, 0.00191f,
-0.000077f, -0.00173f, 0.000751f, 0.001159f, -0.000618f, -0.000349f, 0.001041f, 0.000228f, -0.001351f, 0.000501f,
0.001461f, 0.000086f, -0.000477f, -0.000124f, 0.00093f, 0.00066f, -0.000184f, 0.000271f, 0.000355f, -0.000185f,
-0.000119f, 0.000084f, 0.000871f, 0.001185f, -0.000674f, -0.00046f, 0.000297f, -0.000658f, 0.000854f, 0.001512f,
-0.000037f, -0.001473f, -0.001161f, 0.001921f, 0.002056f, -0.000384f, -0.000914f, -0.000172f, 0.000335f, 0.000521f,
0.001397f, 0.000463f, -0.001237f, -0.000357f, 0.00146f, 0.000791f, -0.001809f, 0.000092f, 0.002506f, 0.00054f,
-0.00075f, -0.001927f, -0.000748f, 0.003438f, 0.002542f, -0.00276f, -0.003139f, 0.002427f, 0.003123f, -0.001657f,
-0.002405f, 0.000555f, 0.002778f, 0.001758f, -0.001684f, -0.001578f, 0.001598f, 0.000758f, -0.001316f, 0.000734f,
0.00254f, 0.000517f, -0.002724f, -0.00169f, 0.002314f, 0.003326f, 0.000563f, -0.003878f, -0.002274f, 0.003429f,
0.002258f, -0.001278f, -0.001142f, 0.000381f, 0.000574f, -0.000195f, 0.000132f, -0.000078f, 0.000442f, 0.001326f,
-0.000172f, -0.000987f, -0.000279f, 0.000782f, 0.001523f, 0.000197f, -0.000996f, 0.000168f, 0.000363f, 0.000078f,
0.000765f, -0.000777f, -0.000276f, 0.001522f, -0.000511f, 0.000004f, 0.001477f, -0.000106f, -0.000659f, -0.00036f,
0.000596f, 0.00109f, 0.000049f, 0.00016f, 0.000194f, -0.001632f, -0.000829f, 0.002569f, 0.0017f, -0.001352f,
-0.001804f, 0.000074f, 0.002325f, 0.000704f, -0.001319f, -0.000243f, 0.000033f, 0.000416f, 0.001026f, -0.000402f,
-0.00117f, -0.00016f, 0.000945f, 0.002093f, 0.00047f, -0.002768f, -0.000789f, 0.002317f, 0.001593f, -0.000356f,
-0.002016f, 0.000009f, 0.002167f, -0.000533f, -0.000617f, 0.001765f, -0.000668f, -0.001512f, 0.001901f, 0.001384f,
-0.001411f, -0.001435f, 0.001739f, 0.00299f, -0.002141f, -0.003653f, 0.000989f, 0.003422f, 0.001634f, -0.00295f,
-0.002661f, 0.001949f, 0.002513f, 0.000177f, -0.001667f, -0.000894f, 0.000867f, 0.001511f, 0.00051f, -0.001776f,
-0.000845f, 0.001385f, 0.001316f, -0.000095f, -0.001112f, 0.000244f, 0.000546f, -0.000707f, -0.000432f, 0.000449f,
0.00135f, 0.000236f, -0.002072f, -0.000089f, 0.002677f, -0.000133f, -0.002032f, 0.00064f, 0.001603f, 0.000084f,
-0.001747f, -0.000982f, 0.00184f, 0.001342f, -0.000575f, -0.000858f, -0.000013f, 0.000896f, 0.000064f, -0.000612f,
0.001137f, 0.0012f, -0.002561f, -0.001575f, 0.003242f, 0.001605f, -0.001461f, -0.001024f, -0.000479f, 0.000571f,
0.001039f, -0.000438f, -0.000944f, 0.000709f, 0.001067f, -0.000889f, -0.002185f, 0.000278f, 0.003686f, 0.000534f,
-0.003048f, -0.000399f, 0.00086f, 0.000357f, 0.000774f, -0.000305f, -0.000881f, -0.000356f, -0.000016f, 0.000745f,
0.000185f, -0.000434f, 0.001436f, 0.000481f, -0.00208f, 0.000314f, 0.001966f, 0.000032f, -0.000785f, -0.000791f,
-0.000126f, 0.001107f, 0.000605f, -0.000365f, -0.000761f, -0.00091f, 0.000884f, 0.000921f, -0.00118f, 0.000394f,
0.000888f, -0.001063f, -0.00021f, 0.001346f, 0.001015f, -0.001586f, -0.001523f, 0.001612f, 0.001013f, -0.000377f,
-0.000613f, -0.000979f, 0.000805f, 0.001031f, -0.001335f, -0.000625f, 0.000784f, -0.000792f, -0.000093f, 0.001765f,
-0.000368f, -0.001925f, -0.00008f, 0.001685f, 0.000821f, -0.001141f, -0.000937f, 0.000738f, 0.00117f, -0.000295f,
-0.001405f, -0.000138f, 0.001679f, 0.000306f, -0.001563f, 0.000373f, 0.000652f, -0.000697f, 0.000629f, 0.000394f,
-0.000823f, -0.000413f, 0.00005f, 0.0003f, 0.000439f, -0.000143f, -0.001233f, -0.000153f, 0.000726f, -0.000616f,
0.000606f, 0.00207f, -0.000694f, -0.002879f, -0.000387f, 0.002267f, 0.001613f, -0.000781f, -0.002527f, -0.000907f,
0.001672f, 0.0027f, 0.000302f, -0.004154f, -0.001025f, 0.003535f, 0.000698f, -0.001215f, -0.000594f, -0.000088f,
0.000263f, -0.000014f, 0.000397f, -0.000049f, 0.0f,
    };

    const float InputEQ_MatNight[1024] = {
0.0f, 0.022195f, 0.159216f, 0.480488f, 0.757932f, 0.548048f, -0.204674f, -0.933651f, -1.0f, -0.370843f,
0.289217f, 0.369616f, 0.028102f, -0.169312f, -0.025149f, 0.157399f, 0.084914f, -0.105296f, -0.133751f, -0.022223f,
0.022212f, -0.04972f, -0.082844f, -0.006631f, 0.052182f, 0.013938f, -0.044062f, -0.026031f, 0.031404f, 0.02377f,
-0.029639f, -0.036204f, 0.013723f, 0.042117f, 0.005829f, -0.029252f, -0.012028f, 0.017132f, 0.008429f, -0.020643f,
-0.013464f, 0.018242f, 0.021876f, -0.002553f, -0.013561f, 0.010281f, 0.029948f, 0.015837f, -0.005831f, -0.007346f,
0.005771f, 0.001321f, -0.021324f, -0.030986f, -0.018287f, 0.001479f, 0.005692f, 0.00102f, 0.004526f, 0.010848f,
0.012565f, 0.005574f, -0.000554f, -0.000294f, -0.00177f, -0.003137f, -0.001312f, 0.005119f, 0.010145f, 0.009528f,
0.009754f, 0.01103f, 0.01127f, 0.004932f, -0.004202f, -0.006503f, -0.005993f, -0.005269f, -0.006574f, -0.006327f,
-0.000629f, 0.003887f, 0.005297f, 0.002664f, 0.001462f, 0.004375f, 0.004903f, 0.004209f, 0.00305f, 0.002703f,
0.001922f, -0.000349f, 0.000923f, 0.005035f, 0.010387f, 0.012224f, 0.009406f, 0.006235f, 0.001835f, -0.001835f,
-0.00475f, -0.005852f, -0.003799f, -0.001597f, 0.000355f, 0.000769f, 0.002393f, 0.004838f, 0.005196f, 0.005793f,
0.005511f, 0.005174f, 0.004216f, 0.002995f, 0.002853f, 0.000809f, -0.000559f, -0.000778f, 0.000967f, 0.004469f,
0.005122f, 0.004159f, 0.000849f, -0.002209f, -0.001812f, 0.000596f, 0.005635f, 0.010077f, 0.012382f, 0.010857f,
0.005726f, 0.001409f, -0.001769f, -0.001633f, 0.000574f, 0.002504f, 0.003232f, 0.001167f, 0.000968f, 0.00298f,
0.004482f, 0.003812f, 0.000167f, -0.00216f, -0.00118f, 0.00228f, 0.004214f, 0.003321f, 0.001795f, -0.001395f,
-0.003655f, -0.003181f, -0.000033f, 0.003955f, 0.00468f, 0.002691f, -0.000848f, -0.003129f, -0.003115f, -0.001904f,
0.000847f, 0.00234f, 0.002149f, 0.000472f, -0.001261f, -0.000194f, 0.001593f, 0.001336f, -0.002126f, -0.00441f,
-0.002534f, 0.001288f, 0.005012f, 0.004297f, 0.000493f, -0.003283f, -0.005424f, -0.002812f, 0.001271f, 0.003396f,
0.002342f, -0.0006f, -0.001649f, -0.001064f, -0.000101f, -0.000546f, -0.000799f, 0.001262f, 0.001952f, -0.000272f,
-0.002995f, -0.002699f, 0.000618f, 0.002697f, 0.000777f, -0.002941f, -0.003356f, -0.000576f, 0.002329f, 0.003603f,
0.002337f, -0.000699f, -0.004171f, -0.005325f, -0.002493f, 0.002454f, 0.004575f, 0.001739f, -0.002195f, -0.004085f,
-0.002132f, 0.001208f, 0.002114f, 0.001082f, -0.001331f, -0.002699f, -0.001666f, 0.000922f, 0.00263f, 0.000271f,
-0.00288f, -0.003552f, -0.00177f, 0.000691f, 0.001603f, 0.002313f, 0.002562f, 0.000241f, -0.005135f, -0.007945f,
-0.002768f, 0.004861f, 0.007551f, 0.002608f, -0.004625f, -0.006306f, -0.002546f, 0.001858f, 0.002042f, -0.000192f,
-0.001765f, -0.002135f, -0.000076f, 0.001765f, 0.002242f, 0.000147f, -0.003966f, -0.004436f, -0.001671f, 0.001187f,
0.002321f, 0.001623f, 0.000678f, -0.000906f, -0.003245f, -0.004901f, -0.002683f, 0.002193f, 0.004896f, 0.003226f,
-0.001856f, -0.004658f, -0.003582f, -0.000894f, 0.002093f, 0.002559f, 0.000165f, -0.003501f, -0.004289f, -0.0005f,
0.003516f, 0.003642f, -0.001499f, -0.005754f, -0.004107f, 0.000807f, 0.004804f, 0.003758f, -0.000546f, -0.003818f,
-0.004866f, -0.003529f, -0.000285f, 0.003236f, 0.003604f, 0.000846f, -0.002216f, -0.00349f, -0.002358f, -0.000715f,
0.001005f, 0.00213f, 0.001425f, -0.001147f, -0.003812f, -0.002967f, 0.000514f, 0.002641f, 0.000873f, -0.002597f,
-0.003259f, -0.001045f, 0.002033f, 0.002932f, 0.000952f, -0.002002f, -0.004184f, -0.002969f, 0.000649f, 0.003585f,
0.002598f, -0.001649f, -0.003906f, -0.002986f, 0.000206f, 0.002141f, 0.000962f, -0.000309f, -0.001477f, -0.001943f,
-0.001254f, 0.000434f, 0.00259f, 0.002182f, -0.001177f, -0.005225f, -0.005096f, 0.000056f, 0.004337f, 0.005217f,
0.002341f, -0.002994f, -0.006245f, -0.004774f, -0.00035f, 0.003524f, 0.004164f, 0.000909f, -0.002275f, -0.002183f,
-0.000279f, 0.000565f, -0.000566f, -0.001025f, -0.00078f, -0.000936f, -0.000697f, -0.000009f, 0.001369f, 0.001513f,
-0.000434f, -0.00226f, -0.00218f, 0.000125f, 0.002072f, 0.001861f, 0.000051f, -0.001778f, -0.002746f, -0.002634f,
-0.000222f, 0.002737f, 0.003323f, 0.000716f, -0.002758f, -0.003132f, -0.000848f, 0.001445f, 0.001721f, 0.000345f,
-0.000773f, -0.001357f, -0.00095f, -0.000104f, 0.00061f, 0.000408f, -0.001097f, -0.001652f, -0.000776f, 0.000939f,
0.002266f, 0.002023f, 0.000749f, -0.001128f, -0.002578f, -0.003072f, -0.001388f, 0.001498f, 0.001929f, 0.000692f,
-0.000184f, -0.000001f, 0.000454f, -0.000449f, -0.001675f, -0.00113f, 0.001103f, 0.001794f, 0.000322f, -0.000828f,
-0.000648f, 0.000111f, -0.000326f, -0.000789f, -0.000207f, 0.000545f, 0.000845f, 0.000004f, 0.000024f, 0.000679f,
-0.000183f, -0.001279f, -0.000945f, 0.000709f, 0.001418f, 0.000306f, -0.001169f, -0.000864f, 0.000823f, 0.00033f,
-0.001435f, -0.001765f, 0.000195f, 0.002888f, 0.002894f, 0.00085f, -0.001673f, -0.002985f, -0.001694f, 0.000857f,
0.00283f, 0.001811f, -0.001266f, -0.00307f, -0.001668f, 0.001738f, 0.002949f, 0.001127f, -0.001593f, -0.001955f,
0.000195f, 0.001084f, 0.00086f, 0.001014f, 0.000927f, -0.000659f, -0.002238f, -0.001218f, 0.000882f, 0.002219f,
0.001463f, -0.000807f, -0.002115f, -0.001524f, 0.00049f, 0.001698f, 0.002345f, 0.002337f, 0.000259f, -0.002221f,
-0.003641f, -0.001716f, 0.00237f, 0.003546f, 0.000941f, -0.002655f, -0.002995f, 0.000496f, 0.003842f, 0.003486f,
0.000071f, -0.002524f, -0.002935f, -0.001174f, 0.001341f, 0.002524f, 0.002246f, 0.000468f, -0.001794f, -0.002782f,
-0.000996f, 0.001756f, 0.00252f, 0.001948f, 0.000222f, -0.001697f, -0.00242f, -0.001456f, 0.001633f, 0.003809f,
0.002239f, -0.001896f, -0.003732f, -0.00083f, 0.002549f, 0.002795f, 0.000236f, -0.001917f, -0.001659f, -0.000368f,
0.001128f, 0.002664f, 0.002983f, 0.000193f, -0.003628f, -0.004098f, -0.000437f, 0.003879f, 0.003858f, 0.000477f,
-0.001874f, -0.002059f, -0.001271f, -0.000434f, 0.001908f, 0.003983f, 0.002208f, -0.002059f, -0.004263f, -0.001297f,
0.003009f, 0.003278f, 0.000106f, -0.001913f, -0.000733f, 0.00015f, -0.000455f, -0.000135f, 0.001836f, 0.002561f,
-0.000282f, -0.002621f, -0.001204f, 0.001676f, 0.002019f, -0.000379f, -0.001181f, 0.0f, 0.000615f, 0.000211f,
0.000248f, 0.001542f, 0.001525f, -0.001142f, -0.003487f, -0.001631f, 0.00261f, 0.003686f, 0.001127f, -0.001476f,
-0.001158f, 0.000541f, 0.00047f, -0.000783f, -0.000975f, 0.000461f, 0.000858f, -0.000058f, 0.000135f, 0.001068f,
0.001168f, -0.000354f, -0.001211f, 0.000018f, 0.001161f, 0.000696f, -0.001156f, -0.001586f, 0.000383f, 0.002102f,
0.001558f, -0.000442f, -0.000795f, 0.000219f, 0.00026f, -0.000442f, -0.000495f, 0.000596f, 0.001262f, 0.000122f,
-0.00171f, -0.001134f, 0.001618f, 0.002653f, 0.000996f, -0.001585f, -0.00237f, -0.000841f, 0.000939f, 0.001761f,
0.001434f, 0.000747f, -0.000855f, -0.00221f, -0.000538f, 0.002286f, 0.002754f, -0.000406f, -0.003412f, -0.001916f,
0.001573f, 0.002514f, 0.00065f, -0.000442f, 0.000041f, 0.00015f, -0.000607f, -0.001226f, 0.000469f, 0.002263f,
0.000666f, -0.002167f, -0.002513f, 0.000245f, 0.002435f, 0.001923f, 0.000738f, 0.000458f, -0.000081f, -0.002268f,
-0.002885f, 0.000131f, 0.002893f, 0.001954f, -0.001015f, -0.001641f, 0.000241f, 0.001618f, 0.00111f, -0.000459f,
-0.001061f, -0.000889f, -0.001217f, -0.000875f, 0.001797f, 0.004224f, 0.002214f, -0.002471f, -0.004299f, -0.001415f,
0.002107f, 0.002283f, 0.000314f, -0.000903f, -0.000532f, -0.000104f, 0.000155f, 0.001203f, 0.001729f, 0.000331f,
-0.002403f, -0.003481f, -0.000832f, 0.002792f, 0.003256f, 0.000582f, -0.001594f, -0.001577f, -0.000308f, 0.000651f,
0.000933f, 0.001366f, 0.000931f, -0.000875f, -0.002549f, -0.002151f, 0.000539f, 0.002555f, 0.002177f, 0.000155f,
-0.001479f, -0.001258f, -0.000275f, 0.000499f, 0.000671f, 0.000332f, -0.000314f, -0.001042f, -0.000537f, 0.001147f,
0.002072f, 0.000565f, -0.001814f, -0.002177f, -0.0006f, 0.001226f, 0.001315f, 0.000092f, -0.000126f, 0.000538f,
0.000504f, -0.000539f, -0.001022f, -0.000383f, 0.000341f, 0.000295f, -0.000401f, -0.000304f, 0.000241f, 0.000112f,
-0.000134f, 0.000131f, 0.00067f, 0.000478f, -0.000385f, -0.00092f, -0.000346f, 0.000563f, 0.000349f, -0.000061f,
0.000002f, 0.000177f, -0.000019f, -0.00077f, -0.000608f, 0.000443f, 0.001007f, 0.000332f, -0.000901f, -0.000771f,
0.000188f, 0.000457f, 0.000362f, 0.000654f, 0.00074f, -0.000345f, -0.001721f, -0.0018f, 0.000022f, 0.001763f,
0.00123f, -0.000287f, -0.000872f, -0.00035f, 0.000207f, 0.000244f, 0.000206f, 0.000141f, -0.000105f, -0.000642f,
-0.000619f, 0.000479f, 0.001234f, 0.000434f, -0.001441f, -0.002308f, -0.001f, 0.001063f, 0.002222f, 0.002135f,
0.00085f, -0.001149f, -0.002409f, -0.001928f, 0.000007f, 0.001485f, 0.001153f, 0.000151f, -0.000631f, -0.000851f,
-0.000525f, 0.000107f, 0.000933f, 0.00081f, -0.000253f, -0.001176f, -0.000943f, 0.000719f, 0.001707f, 0.000684f,
-0.001145f, -0.001763f, -0.00075f, 0.000513f, 0.001179f, 0.000907f, 0.000014f, -0.001071f, -0.001532f, -0.000382f,
0.001114f, 0.001427f, 0.000472f, -0.000479f, -0.000303f, -0.000077f, -0.000605f, -0.001051f, -0.00063f, 0.000215f,
0.000667f, 0.000405f, -0.000289f, -0.000259f, 0.000449f, 0.000668f, 0.00011f, -0.000573f, -0.000877f, -0.001024f,
-0.0006f, 0.000496f, 0.001373f, 0.001245f, -0.000024f, -0.00132f, -0.001478f, -0.00019f, 0.001097f, 0.000853f,
-0.00032f, -0.0012f, -0.000675f, 0.000265f, 0.000278f, 0.000342f, 0.000802f, 0.000824f, -0.000549f, -0.001963f,
-0.001235f, 0.000469f, 0.001119f, 0.00024f, -0.000218f, 0.001077f, 0.001607f, -0.000218f, -0.002024f, -0.001425f,
0.000211f, 0.000394f, -0.000792f, -0.000757f, 0.001413f, 0.002306f, 0.000337f, -0.001923f, -0.001498f, 0.001053f,
0.001321f, -0.000936f, -0.001867f, -0.000465f, 0.000908f, 0.000335f, -0.000347f, 0.000601f, 0.00163f, 0.000724f,
-0.001202f, -0.001539f, -0.000646f, -0.000359f, -0.000802f, -0.000446f, 0.001311f, 0.002505f, 0.001527f, -0.000998f,
-0.00218f, -0.001015f, -0.000077f, -0.00025f, -0.000248f, 0.000876f, 0.001829f, 0.000747f, -0.001189f, -0.001768f,
-0.000537f, 0.000821f, 0.000652f, -0.000462f, -0.000491f, 0.00073f, 0.000746f, -0.000592f, -0.001201f, -0.000334f,
0.000672f, 0.0002f, -0.000375f, 0.000451f, 0.001284f, 0.000176f, -0.002005f, -0.002065f, 0.000189f, 0.001888f,
0.00107f, -0.000623f, -0.000126f, 0.001224f, 0.00032f, -0.002009f, -0.002144f, 0.000368f, 0.001624f, 0.000081f,
-0.00126f, 0.000199f, 0.00217f, 0.000778f, -0.002535f, -0.002917f, 0.000575f, 0.003382f, 0.002234f, -0.000545f,
-0.00147f, -0.00086f, -0.000984f, -0.001319f, -0.000218f, 0.001649f, 0.001829f, -0.0003f, -0.001594f, -0.0002f,
0.00162f, 0.000915f, -0.00142f, -0.001881f, -0.000304f, 0.000982f, 0.000728f, 0.000205f, 0.000875f, 0.001066f,
-0.000475f, -0.002268f, -0.001849f, 0.000837f, 0.002372f, 0.000766f, -0.001967f, -0.002094f, 0.000586f, 0.002482f,
0.00202f, 0.000628f, -0.000383f, -0.001588f, -0.002818f, -0.002238f, 0.000444f, 0.002898f, 0.002261f, -0.000454f,
-0.001854f, -0.000925f, 0.000782f, 0.000763f, -0.000586f, -0.000576f, 0.000576f, 0.000484f, -0.000756f, -0.000777f,
0.000828f, 0.001776f, 0.000189f, -0.002041f, -0.00161f, 0.000783f, 0.001678f, -0.000003f, -0.001495f, -0.000931f,
0.000521f, 0.0012f, 0.000748f, 0.000643f, 0.000805f, -0.000033f, -0.001409f, -0.002018f, -0.001013f, 0.0001f,
0.000334f, 0.000656f, 0.001455f, 0.00206f, 0.000694f, -0.001717f, -0.002488f, -0.001393f, 0.000145f, 0.000697f,
0.001009f, 0.00146f, 0.000858f, -0.000785f, -0.001991f, -0.000901f, 0.00132f, 0.001878f, 0.00014f, -0.00199f,
-0.00183f, 0.000407f, 0.002392f, 0.002143f, -0.000022f, -0.001925f, -0.002249f, -0.000597f, 0.001456f, 0.00211f,
0.001f, -0.001153f, -0.002071f, -0.001055f, 0.000827f, 0.002076f, 0.001476f, -0.000307f, -0.001794f, -0.001579f,
-0.00011f, 0.001046f, 0.001361f, 0.000588f,
    };

    const float InputEQ_VM410[1024] = {
0.0f, 0.002778f, 0.032035f, 0.163158f, 0.477399f, 0.870921f, 1.0f, 0.692866f, 0.286615f, 0.144723f,
0.123691f, -0.013345f, -0.168609f, -0.261108f, -0.357868f, -0.391379f, -0.323306f, -0.316468f, -0.397057f, -0.386641f,
-0.279397f, -0.245602f, -0.276731f, -0.232039f, -0.159036f, -0.172969f, -0.182423f, -0.096238f, -0.04247f, -0.099307f,
-0.123306f, -0.046466f, -0.010538f, -0.068291f, -0.089081f, -0.035182f, -0.01535f, -0.04697f, -0.039429f, 0.003427f,
0.00314f, -0.018801f, 0.004468f, 0.040629f, 0.036496f, 0.027398f, 0.046456f, 0.054864f, 0.041814f, 0.050023f,
0.068039f, 0.04658f, 0.014687f, 0.035145f, 0.074114f, 0.057783f, 0.017634f, 0.030893f, 0.067785f, 0.051585f,
0.012278f, 0.024499f, 0.058663f, 0.046022f, 0.014517f, 0.023409f, 0.044526f, 0.024915f, -0.008361f, -0.006032f,
0.011281f, 0.002121f, -0.019913f, -0.02326f, -0.014647f, -0.013245f, -0.016446f, -0.017763f, -0.019112f, -0.016297f,
-0.005722f, -0.001402f, -0.010705f, -0.011521f, 0.005808f, 0.010947f, -0.008914f, -0.017624f, 0.001485f, 0.009545f,
-0.014255f, -0.030839f, -0.013708f, 0.000958f, -0.016543f, -0.030345f, -0.008641f, 0.011827f, -0.002179f, -0.015176f,
0.005876f, 0.026766f, 0.011548f, -0.011453f, -0.004694f, 0.012015f, 0.004974f, -0.01147f, -0.010481f, -0.001011f,
0.001281f, 0.00004f, -0.002549f, -0.007798f, -0.006665f, 0.00321f, 0.006282f, -0.001081f, -0.000395f, 0.010236f,
0.008714f, -0.003455f, 0.001098f, 0.01813f, 0.014494f, -0.006165f, -0.005629f, 0.017284f, 0.020673f, -0.003932f,
-0.014307f, 0.003958f, 0.013418f, -0.001407f, -0.010609f, -0.001012f, 0.005638f, -0.000303f, -0.002756f, 0.004369f,
0.005264f, -0.004177f, -0.005621f, 0.004766f, 0.008246f, 0.000421f, -0.004104f, -0.001425f, 0.001026f, 0.003331f,
0.006613f, 0.002657f, -0.006483f, -0.001842f, 0.013781f, 0.011197f, -0.007639f, -0.008631f, 0.007631f, 0.009754f,
-0.001059f, -0.000328f, 0.006722f, 0.001129f, -0.00587f, 0.003136f, 0.011611f, 0.001449f, -0.007952f, 0.001791f,
0.011868f, 0.00555f, -0.002167f, 0.000792f, 0.003857f, 0.002051f, 0.003442f, 0.005946f, 0.001722f, -0.002246f,
0.002904f, 0.008274f, 0.00404f, -0.002164f, -0.000522f, 0.004965f, 0.006035f, 0.003442f, 0.00302f, 0.004758f,
0.003772f, 0.0005f, 0.001213f, 0.005533f, 0.005544f, 0.001398f, 0.001149f, 0.005058f, 0.0065f, 0.004034f,
0.001366f, 0.000627f, 0.002222f, 0.005723f, 0.006552f, 0.001344f, -0.001726f, 0.004497f, 0.008973f, 0.002237f,
-0.003556f, 0.001804f, 0.007907f, 0.004954f, 0.000043f, 0.002573f, 0.007354f, 0.00356f, -0.003193f, 0.001042f,
0.010103f, 0.008083f, -0.000749f, -0.001696f, 0.005437f, 0.009454f, 0.004609f, -0.002451f, -0.001184f, 0.007139f,
0.009508f, 0.001762f, -0.002989f, 0.002968f, 0.007122f, 0.001574f, -0.001426f, 0.003764f, 0.006125f, 0.002475f,
0.000683f, 0.002995f, 0.005391f, 0.004206f, -0.000304f, -0.001789f, 0.003615f, 0.007989f, 0.002674f, -0.004526f,
0.000462f, 0.010324f, 0.005927f, -0.005559f, -0.001756f, 0.010672f, 0.008312f, -0.003963f, -0.003433f, 0.007966f,
0.009024f, -0.001641f, -0.00428f, 0.005545f, 0.009814f, 0.001573f, -0.004418f, 0.000972f, 0.008121f, 0.005762f,
-0.002478f, -0.003592f, 0.004465f, 0.008289f, 0.001118f, -0.004925f, 0.000974f, 0.009241f, 0.005116f, -0.005326f,
-0.003705f, 0.007966f, 0.008866f, -0.002695f, -0.005461f, 0.005093f, 0.00966f, 0.000884f, -0.005592f, 0.001296f,
0.009896f, 0.004937f, -0.005595f, -0.002861f, 0.008665f, 0.007827f, -0.004758f, -0.006938f, 0.005206f, 0.010084f,
-0.000427f, -0.006922f, 0.001285f, 0.008653f, 0.003472f, -0.004159f, -0.002312f, 0.004885f, 0.005725f, -0.001067f,
-0.004192f, 0.002402f, 0.007914f, 0.001687f, -0.00638f, -0.00106f, 0.009298f, 0.005374f, -0.006709f, -0.005017f,
0.007256f, 0.007883f, -0.00335f, -0.006177f, 0.003145f, 0.007692f, 0.00037f, -0.005376f, 0.00064f, 0.007939f,
0.003503f, -0.005426f, -0.003879f, 0.005191f, 0.006354f, -0.002398f, -0.00609f, 0.002053f, 0.007866f, 0.001023f,
-0.005933f, -0.000983f, 0.006195f, 0.003019f, -0.004622f, -0.003657f, 0.004043f, 0.005257f, -0.001386f, -0.004123f,
-0.000128f, 0.002506f, 0.000978f, -0.001541f, -0.001832f, 0.001277f, 0.00228f, -0.002394f, -0.003719f, 0.00273f,
0.005123f, -0.002155f, -0.006553f, 0.000418f, 0.006988f, 0.001106f, -0.006328f, -0.001558f, 0.005358f, 0.001849f,
-0.004106f, -0.002432f, 0.002313f, 0.001711f, -0.002524f, -0.002285f, 0.001523f, 0.001139f, -0.001982f, -0.001512f,
0.00096f, 0.000959f, -0.0011f, -0.002363f, -0.001464f, 0.000891f, 0.002202f, -0.000336f, -0.004391f, -0.002708f,
0.003732f, 0.003646f, -0.003843f, -0.005246f, 0.001731f, 0.00369f, -0.001893f, -0.003224f, 0.001052f, 0.001198f,
-0.0023f, -0.001801f, 0.000833f, -0.000082f, -0.002091f, -0.001026f, 0.000348f, -0.00088f, -0.001577f, -0.000362f,
-0.00064f, -0.002164f, -0.001662f, 0.000166f, 0.000601f, -0.001124f, -0.002488f, -0.000671f, 0.000728f, -0.001543f,
-0.002109f, 0.000425f, -0.000026f, -0.001954f, -0.000271f, 0.001094f, -0.001453f, -0.002958f, -0.000743f, 0.000589f,
-0.000889f, -0.001599f, -0.001107f, -0.00187f, -0.001732f, 0.001175f, 0.001728f, -0.002538f, -0.004494f, -0.000342f,
0.002116f, -0.001768f, -0.003962f, 0.000196f, 0.002407f, -0.002025f, -0.005133f, -0.001323f, 0.0028f, 0.000225f,
-0.004449f, -0.003733f, 0.00012f, 0.00109f, -0.00131f, -0.003421f, -0.001504f, 0.002284f, 0.000809f, -0.004523f,
-0.004296f, 0.001362f, 0.002537f, -0.002951f, -0.005225f, 0.000467f, 0.003668f, -0.00198f, -0.005726f, -0.001038f,
0.002794f, -0.00025f, -0.003968f, -0.002313f, 0.002106f, 0.002105f, -0.003536f, -0.006326f, -0.000854f, 0.004278f,
-0.000304f, -0.00687f, -0.002953f, 0.004768f, 0.001741f, -0.006914f, -0.005641f, 0.00302f, 0.003697f, -0.003965f,
-0.005728f, 0.001153f, 0.004214f, -0.001674f, -0.006485f, -0.001967f, 0.004646f, 0.00168f, -0.006063f, -0.00468f,
0.003201f, 0.00377f, -0.003091f, -0.005777f, -0.000788f, 0.003408f, 0.000008f, -0.005531f, -0.003303f, 0.004059f,
0.003408f, -0.006069f, -0.008274f, 0.001919f, 0.006693f, -0.002802f, -0.008336f, 0.000642f, 0.00628f, -0.001906f,
-0.007405f, -0.000695f, 0.004191f, -0.000993f, -0.005144f, -0.001034f, 0.003142f, 0.000599f, -0.003966f, -0.004322f,
-0.000417f, 0.003323f, 0.001264f, -0.005199f, -0.004983f, 0.003552f, 0.004852f, -0.00533f, -0.00879f, 0.00169f,
0.007231f, -0.002803f, -0.009707f, 0.000057f, 0.008123f, -0.000506f, -0.008811f, -0.00214f, 0.005539f, 0.001224f,
-0.005538f, -0.003853f, 0.001904f, 0.002954f, -0.001695f, -0.005255f, -0.00186f, 0.003769f, 0.002283f, -0.004174f,
-0.004523f, 0.002324f, 0.004508f, -0.002855f, -0.007491f, -0.000643f, 0.005898f, 0.000727f, -0.006013f, -0.0021f,
0.004786f, 0.002138f, -0.005494f, -0.00469f, 0.003129f, 0.003448f, -0.004187f, -0.0048f, 0.002503f, 0.003285f,
-0.003406f, -0.004681f, 0.001074f, 0.003332f, -0.000828f, -0.003953f, -0.002154f, 0.000666f, 0.000976f, -0.00082f,
-0.002736f, -0.001649f, 0.002285f, 0.001862f, -0.004013f, -0.003904f, 0.003573f, 0.003985f, -0.00392f, -0.004985f,
0.002259f, 0.003786f, -0.002963f, -0.005553f, 0.000658f, 0.004494f, -0.000435f, -0.003989f, -0.000108f, 0.002256f,
-0.001005f, -0.002645f, -0.000255f, 0.001076f, -0.00032f, -0.001291f, -0.000509f, 0.000216f, 0.000182f, 0.00002f,
-0.000911f, -0.001742f, 0.000055f, 0.00193f, -0.000448f, -0.002991f, -0.00014f, 0.002719f, -0.000811f, -0.004481f,
-0.000603f, 0.004587f, 0.00132f, -0.004719f, -0.001741f, 0.004631f, 0.001622f, -0.004748f, -0.002408f, 0.002559f,
0.000881f, -0.001669f, -0.000069f, 0.000409f, -0.001213f, -0.00047f, 0.001037f, -0.000318f, -0.001861f, -0.000307f,
0.001357f, 0.000013f, -0.000907f, 0.000885f, 0.000928f, -0.00171f, -0.001386f, 0.001757f, 0.001253f, -0.002282f,
-0.001995f, 0.001539f, 0.001541f, -0.001763f, -0.001995f, 0.000921f, 0.001205f, -0.000937f, -0.000526f, 0.00129f,
0.00027f, -0.001373f, 0.000065f, 0.001225f, -0.00108f, -0.001921f, 0.001385f, 0.002231f, -0.001781f, -0.002908f,
0.001286f, 0.002544f, -0.001547f, -0.002449f, 0.001722f, 0.002428f, -0.001026f, -0.001006f, 0.001427f, 0.000451f,
-0.000947f, 0.00089f, 0.001345f, -0.001088f, -0.000849f, 0.001375f, -0.00008f, -0.00207f, 0.000653f, 0.002369f,
-0.001419f, -0.002705f, 0.002329f, 0.004158f, -0.001211f, -0.003868f, 0.001123f, 0.004301f, -0.000119f, -0.003638f,
-0.000281f, 0.002765f, -0.000138f, -0.002774f, 0.000335f, 0.003216f, 0.000214f, -0.002906f, -0.000685f, 0.002361f,
0.00188f, -0.000055f, -0.000956f, -0.000376f, 0.001361f, 0.001986f, -0.000657f, -0.002931f, 0.000252f, 0.0041f,
0.000556f, -0.004658f, -0.000802f, 0.005633f, 0.00147f, -0.00608f, -0.001968f, 0.006205f, 0.003064f, -0.004058f,
-0.001504f, 0.004092f, 0.001578f, -0.003368f, -0.001576f, 0.00259f, 0.001814f, -0.001015f, -0.001333f, -0.000572f,
0.000641f, 0.002366f, 0.000754f, -0.003049f, -0.001273f, 0.004046f, 0.002457f, -0.003591f, -0.002293f, 0.003828f,
0.002688f, -0.003213f, -0.002118f, 0.003684f, 0.002748f, -0.003056f, -0.002272f, 0.003495f, 0.002826f, -0.002798f,
-0.002692f, 0.002389f, 0.003638f, 0.000121f, -0.002244f, -0.000751f, 0.001687f, 0.001527f, -0.000696f, -0.001501f,
0.000469f, 0.002236f, 0.000905f, -0.001389f, -0.000725f, 0.001795f, 0.001325f, -0.001687f, -0.000829f, 0.003603f,
0.003233f, -0.002172f, -0.003286f, 0.001498f, 0.003548f, -0.00042f, -0.003051f, 0.000435f, 0.003681f, 0.000926f,
-0.002441f, -0.000598f, 0.002226f, 0.000718f, -0.002079f, -0.000968f, 0.00243f, 0.002578f, -0.00096f, -0.002596f,
0.000547f, 0.00331f, 0.000801f, -0.002332f, -0.000175f, 0.003332f, 0.002043f, -0.001568f, -0.001644f, 0.001245f,
0.001991f, -0.00024f, -0.001396f, 0.000391f, 0.002578f, 0.001846f, -0.001551f, -0.002582f, 0.001126f, 0.003191f,
-0.000623f, -0.002829f, 0.001601f, 0.004211f, -0.000238f, -0.003152f, 0.000575f, 0.003441f, 0.000556f, -0.002394f,
-0.000377f, 0.002697f, 0.001473f, -0.001611f, -0.00143f, 0.000775f, 0.00118f, 0.000401f, 0.000427f, 0.000712f,
0.000651f, 0.000301f, -0.000525f, -0.000408f, 0.001376f, 0.001601f, -0.000863f, -0.001778f, 0.000449f, 0.001831f,
0.000026f, -0.001772f, -0.000236f, 0.002084f, 0.001239f, -0.001014f, -0.000946f, 0.000868f, 0.001421f, 0.000175f,
-0.000442f, 0.000852f, 0.001725f, -0.000029f, -0.001883f, -0.000388f, 0.001697f, 0.000408f, -0.001038f, 0.000429f,
0.001165f, -0.000161f, -0.000052f, 0.001408f, 0.001006f, -0.000828f, -0.000674f, 0.001299f, 0.001376f, -0.000147f,
-0.000022f, 0.000476f, -0.000793f, -0.00094f, 0.001324f, 0.001516f, -0.001194f, -0.001221f, 0.001676f, 0.001567f,
-0.000891f, -0.000145f, 0.001996f, 0.000316f, -0.001989f, 0.000676f, 0.003562f, 0.00029f, -0.003049f, -0.000086f,
0.002157f, -0.000987f, -0.001719f, 0.001751f, 0.001208f, -0.002053f, -0.000032f, 0.003323f, 0.000623f, -0.002529f,
0.000162f, 0.00274f, 0.000607f, -0.001183f, 0.000067f, 0.000803f, -0.000173f, -0.000488f, 0.000235f, 0.000341f,
-0.000015f, 0.000162f, 0.000073f, -0.000315f, 0.000443f, 0.001265f, 0.000378f, -0.000707f, -0.000451f, 0.00051f,
0.001499f, 0.001233f, -0.000926f, -0.001571f, 0.000956f, 0.001452f, -0.001552f, -0.001375f, 0.002295f, 0.001572f,
-0.002453f, -0.000857f, 0.003784f, 0.001723f, -0.003002f, -0.00073f, 0.00317f, 0.000478f, -0.002297f, 0.000592f,
0.001895f, -0.00104f, -0.000827f, 0.001753f, 0.000056f, -0.001905f, 0.000969f, 0.002408f, -0.000912f, -0.001711f,
0.001807f, 0.001855f, -0.002128f, -0.001716f, 0.002533f, 0.001642f, -0.002823f, -0.001721f, 0.002665f, 0.001515f,
-0.002555f, -0.001636f, 0.001716f, 0.001231f, -0.001047f, -0.000879f, 0.000794f, 0.001194f, -0.000397f, -0.001367f,
0.000512f, 0.001921f, 0.000122f, -0.001159f, 0.000313f, 0.001314f, 0.000373f, -0.000479f, -0.000518f, -0.00033f,
0.000429f, 0.001109f, 0.000091f, -0.001022f, 0.000358f, 0.001715f, -0.000245f, -0.002233f, -0.000113f, 0.002654f,
0.000978f, -0.002166f, -0.001004f, 0.001838f, 0.000211f, -0.002488f, 0.000243f, 0.003321f, 0.000116f, -0.003022f,
0.000067f, 0.003085f, 0.000552f, -0.002454f,
    };
    

    

//*****************************************************************************   

//R4.00 ASSMAN
const float TIR1[1024] = {
0.000443f, 0.003931f, 0.017652f, 0.054502f, 0.131139f, 0.2615f, 0.446352f, 0.664279f, 0.869952f, 1.0f,
0.986325f, 0.782801f, 0.403794f, -0.053834f, -0.440869f, -0.63231f, -0.594848f, -0.39125f, -0.12324f, 0.128761f,
0.31676f, 0.405579f, 0.378205f, 0.264663f, 0.138772f, 0.067021f, 0.060885f, 0.083517f, 0.095385f, 0.078695f,
0.028051f, -0.050013f, -0.126341f, -0.165286f, -0.155431f, -0.111827f, -0.057111f, -0.01455f, -0.006952f, -0.039709f,
-0.085657f, -0.105584f, -0.087567f, -0.053853f, -0.030324f, -0.024005f, -0.031267f, -0.051746f, -0.084821f, -0.120952f,
-0.146772f, -0.156445f, -0.152212f, -0.136295f, -0.108111f, -0.070461f, -0.035351f, -0.019252f, -0.029809f, -0.05883f,
-0.090315f, -0.112729f, -0.121532f, -0.11556f, -0.098657f, -0.083226f, -0.0835f, -0.102222f, -0.128229f, -0.148035f,
-0.155115f, -0.148487f, -0.13006f, -0.106165f, -0.086783f, -0.080793f, -0.09251f, -0.119682f, -0.151968f, -0.174401f,
-0.176251f, -0.157383f, -0.127497f, -0.100712f, -0.088205f, -0.091808f, -0.103747f, -0.112817f, -0.110233f, -0.091974f,
-0.060769f, -0.02725f, -0.005098f, -0.001676f, -0.013775f, -0.032817f, -0.052098f, -0.067964f, -0.077493f, -0.079712f,
-0.079152f, -0.084118f, -0.098686f, -0.117889f, -0.133169f, -0.140848f, -0.142455f, -0.139032f, -0.129482f, -0.11459f,
-0.099422f, -0.089631f, -0.085883f, -0.08353f, -0.078398f, -0.071642f, -0.067539f, -0.067606f, -0.069556f, -0.071818f,
-0.075294f, -0.079306f, -0.079655f, -0.073533f, -0.063923f, -0.056291f, -0.052652f, -0.051657f, -0.052886f, -0.056973f,
-0.061316f, -0.059438f, -0.0469f, -0.026571f, -0.006545f, 0.006549f, 0.011315f, 0.009869f, 0.004607f, -0.002645f,
-0.01017f, -0.017565f, -0.027542f, -0.044209f, -0.067968f, -0.092891f, -0.110149f, -0.113462f, -0.10128f, -0.076047f,
-0.043385f, -0.01089f, 0.014422f, 0.028118f, 0.028423f, 0.015899f, -0.006047f, -0.03112f, -0.052019f, -0.063337f,
-0.063236f, -0.053226f, -0.037104f, -0.019565f, -0.004323f, 0.007352f, 0.01639f, 0.02417f, 0.030777f, 0.034517f,
0.0328f, 0.023639f, 0.007102f, -0.013671f, -0.032659f, -0.042982f, -0.040027f, -0.023951f, -0.000064f, 0.023322f,
0.038353f, 0.04034f, 0.028811f, 0.007489f, -0.016664f, -0.035866f, -0.044644f, -0.041801f, -0.030267f, -0.015378f,
-0.002645f, 0.004392f, 0.005699f, 0.004751f, 0.006404f, 0.013557f, 0.024796f, 0.034907f, 0.038199f, 0.03233f,
0.019743f, 0.006046f, -0.002725f, -0.002339f, 0.008023f, 0.025155f, 0.04308f, 0.05578f, 0.059511f, 0.05356f,
0.040172f, 0.024418f, 0.013224f, 0.012616f, 0.02441f, 0.044869f, 0.066431f, 0.081254f, 0.084477f, 0.076027f,
0.060482f, 0.044825f, 0.034999f, 0.033144f, 0.037038f, 0.04193f, 0.043425f, 0.039567f, 0.031314f, 0.0218f,
0.014966f, 0.01411f, 0.020669f, 0.033377f, 0.048321f, 0.060434f, 0.065765f, 0.063111f, 0.054364f, 0.043708f,
0.035809f, 0.033509f, 0.036647f, 0.042999f, 0.050078f, 0.056096f, 0.060216f, 0.062653f, 0.064311f, 0.065885f,
0.067236f, 0.06759f, 0.066205f, 0.062921f, 0.058316f, 0.053431f, 0.049206f, 0.046084f, 0.044127f, 0.043415f,
0.044195f, 0.046696f, 0.050639f, 0.054728f, 0.056911f, 0.055739f, 0.051556f, 0.046091f, 0.041031f, 0.037282f,
0.035267f, 0.035263f, 0.037309f, 0.041164f, 0.046456f, 0.052655f, 0.05883f, 0.063607f, 0.065567f, 0.063934f,
0.059182f, 0.053167f, 0.048505f, 0.047394f, 0.050581f, 0.057038f, 0.06444f, 0.07025f, 0.072921f, 0.07248f,
0.070142f, 0.067343f, 0.064962f, 0.063149f, 0.061637f, 0.060072f, 0.058144f, 0.055689f, 0.05291f, 0.050481f,
0.049269f, 0.049782f, 0.051761f, 0.054081f, 0.055069f, 0.053253f, 0.048159f, 0.040676f, 0.032845f, 0.027245f,
0.026077f, 0.030178f, 0.038502f, 0.048558f, 0.057551f, 0.063434f, 0.065377f, 0.063647f, 0.059182f, 0.053169f,
0.046798f, 0.041092f, 0.036757f, 0.034175f, 0.033517f, 0.034689f, 0.037194f, 0.040253f, 0.043207f, 0.04578f,
0.047928f, 0.049501f, 0.050115f, 0.04935f, 0.047001f, 0.043108f, 0.037888f, 0.031843f, 0.025901f, 0.021218f,
0.018636f, 0.018335f, 0.019962f, 0.022974f, 0.02677f, 0.030565f, 0.03333f, 0.034084f, 0.032421f, 0.028849f,
0.024543f, 0.020659f, 0.017822f, 0.016132f, 0.015339f, 0.014907f, 0.014226f, 0.013104f, 0.012032f, 0.01186f,
0.013228f, 0.016187f, 0.020175f, 0.024232f, 0.027316f, 0.028662f, 0.028068f, 0.02593f, 0.022993f, 0.02003f,
0.017662f, 0.016384f, 0.016523f, 0.017942f, 0.019837f, 0.021064f, 0.02077f, 0.018757f, 0.015449f, 0.011631f,
0.008096f, 0.005354f, 0.003544f, 0.002535f, 0.002021f, 0.001633f, 0.00108f, 0.000336f, -0.000249f, -0.000102f,
0.001156f, 0.003323f, 0.005577f, 0.006867f, 0.006424f, 0.004069f, 0.000236f, -0.004134f, -0.007797f, -0.009571f,
-0.008796f, -0.005626f, -0.000981f, 0.003739f, 0.007021f, 0.007733f, 0.005625f, 0.001427f, -0.003581f, -0.008215f,
-0.01185f, -0.014472f, -0.016471f, -0.018358f, -0.020396f, -0.022289f, -0.023276f, -0.022661f, -0.020406f, -0.017233f,
-0.014113f, -0.011768f, -0.010669f, -0.011161f, -0.01328f, -0.016559f, -0.020205f, -0.023491f, -0.025922f, -0.02718f,
-0.027201f, -0.026343f, -0.025204f, -0.024229f, -0.023594f, -0.02337f, -0.023584f, -0.02414f, -0.024805f, -0.025297f,
-0.025348f, -0.024719f, -0.023328f, -0.021431f, -0.019632f, -0.0186f, -0.018743f, -0.020054f, -0.022127f, -0.024223f,
-0.025571f, -0.025812f, -0.025172f, -0.024185f, -0.023343f, -0.022972f, -0.023229f, -0.024049f, -0.02509f, -0.025898f,
-0.026291f, -0.026525f, -0.027023f, -0.028019f, -0.029498f, -0.031283f, -0.032983f, -0.033942f, -0.033539f, -0.031685f,
-0.028981f, -0.026344f, -0.024525f, -0.023875f, -0.024339f, -0.025503f, -0.026722f, -0.027401f, -0.027278f, -0.026485f,
-0.025381f, -0.024328f, -0.023549f, -0.023096f, -0.022881f, -0.022739f, -0.022473f, -0.021938f, -0.02121f, -0.020682f,
-0.020897f, -0.022261f, -0.024808f, -0.028121f, -0.031414f, -0.033797f, -0.034601f, -0.033641f, -0.031292f, -0.028364f,
-0.025746f, -0.024043f, -0.023442f, -0.023835f, -0.024976f, -0.026503f, -0.027953f, -0.028872f, -0.028963f, -0.028131f,
-0.026478f, -0.024319f, -0.022176f, -0.020565f, -0.019728f, -0.019599f, -0.019976f, -0.020679f, -0.021577f, -0.022542f,
-0.023445f, -0.024163f, -0.024551f, -0.024429f, -0.023665f, -0.022287f, -0.020485f, -0.018521f, -0.016676f, -0.015274f,
-0.014664f, -0.015083f, -0.016461f, -0.018385f, -0.020277f, -0.02164f, -0.022228f, -0.022105f, -0.021615f, -0.021209f,
-0.021202f, -0.021605f, -0.022128f, -0.022303f, -0.021721f, -0.020291f, -0.018353f, -0.016524f, -0.015365f, -0.015115f,
-0.015608f, -0.016342f, -0.016716f, -0.016347f, -0.015265f, -0.013833f, -0.012515f, -0.011699f, -0.011598f, -0.012148f,
-0.013f, -0.013672f, -0.013804f, -0.013333f, -0.01248f, -0.011574f, -0.010854f, -0.010366f, -0.009958f, -0.009386f,
-0.00849f, -0.007354f, -0.006268f, -0.005551f, -0.005383f, -0.00578f, -0.006623f, -0.007682f, -0.008663f, -0.009319f,
-0.009534f, -0.009345f, -0.008914f, -0.00843f, -0.008001f, -0.007642f, -0.007369f, -0.00725f, -0.007373f, -0.007754f,
-0.008304f, -0.008857f, -0.009217f, -0.009198f, -0.008677f, -0.007661f, -0.006307f, -0.004875f, -0.003642f, -0.002819f,
-0.002502f, -0.002665f, -0.003156f, -0.003724f, -0.004143f, -0.004331f, -0.004346f, -0.004287f, -0.004248f, -0.004347f,
-0.00472f, -0.005439f, -0.006439f, -0.007537f, -0.00852f, -0.009227f, -0.009544f, -0.009351f, -0.008541f, -0.007152f,
-0.005481f, -0.004009f, -0.003135f, -0.002976f, -0.003366f, -0.003986f, -0.004472f, -0.004543f, -0.004112f, -0.003322f,
-0.002457f, -0.001777f, -0.001411f, -0.001333f, -0.001415f, -0.001502f, -0.001491f, -0.001356f, -0.001133f, -0.000906f,
-0.00077f, -0.000782f, -0.000927f, -0.001125f, -0.001281f, -0.001355f, -0.001369f, -0.001359f, -0.001317f, -0.001176f,
-0.00086f, -0.00037f, 0.000184f, 0.000642f, 0.000871f, 0.000811f, 0.00049f, 0.000037f, -0.000369f, -0.000612f,
-0.00067f, -0.000544f, -0.000213f, 0.000307f, 0.000912f, 0.00146f, 0.001848f, 0.002011f, 0.001891f, 0.001496f,
0.001013f, 0.000788f, 0.001143f, 0.002165f, 0.003632f, 0.00514f, 0.006313f, 0.00695f, 0.007045f, 0.006731f,
0.006192f, 0.005583f, 0.004957f, 0.004282f, 0.003543f, 0.00284f, 0.002338f, 0.002141f, 0.00224f, 0.002552f,
0.002953f, 0.00328f, 0.003392f, 0.003253f, 0.002934f, 0.002523f, 0.002112f, 0.001861f, 0.002016f, 0.002775f,
0.004105f, 0.005698f, 0.007072f, 0.007718f, 0.007285f, 0.005815f, 0.003845f, 0.002175f, 0.001441f, 0.001856f,
0.003238f, 0.00517f, 0.007126f, 0.008571f, 0.009144f, 0.008837f, 0.007988f, 0.00707f, 0.006447f, 0.006282f,
0.00653f, 0.006949f, 0.007223f, 0.007216f, 0.007102f, 0.007215f, 0.00776f, 0.00869f, 0.009791f, 0.010777f,
0.011298f, 0.011022f, 0.009858f, 0.008101f, 0.006291f, 0.004935f, 0.00435f, 0.004615f, 0.005558f, 0.006817f,
0.008007f, 0.008854f, 0.009189f, 0.008933f, 0.008161f, 0.007154f, 0.006228f, 0.005541f, 0.005108f, 0.004977f,
0.005267f, 0.00603f, 0.007131f, 0.008287f, 0.009212f, 0.009716f, 0.009706f, 0.009177f, 0.008255f, 0.007192f,
0.006254f, 0.005613f, 0.005365f, 0.005534f, 0.006008f, 0.006542f, 0.006893f, 0.006933f, 0.006633f, 0.006055f,
0.00538f, 0.004851f, 0.004611f, 0.004628f, 0.004793f, 0.005029f, 0.005257f, 0.005325f, 0.005069f, 0.004498f,
0.003848f, 0.003421f, 0.003411f, 0.003882f, 0.004797f, 0.005928f, 0.00682f, 0.007003f, 0.006307f, 0.00502f,
0.003765f, 0.003158f, 0.00345f, 0.004338f, 0.005118f, 0.00514f, 0.004262f, 0.002929f, 0.001847f, 0.001556f,
0.002171f, 0.0034f, 0.00472f, 0.005578f, 0.005587f, 0.004704f, 0.003256f, 0.001789f, 0.000805f, 0.000553f,
0.00094f, 0.00159f, 0.002019f, 0.001878f, 0.001172f, 0.000305f, -0.000099f, 0.000486f, 0.002212f, 0.004719f,
0.007207f, 0.008751f, 0.008777f, 0.007372f, 0.005196f, 0.0031f, 0.001747f, 0.001416f, 0.001997f, 0.003102f,
0.004235f, 0.00495f, 0.004953f, 0.004169f, 0.002817f, 0.001392f, 0.00047f, 0.000434f, 0.001341f, 0.002952f,
0.004846f, 0.006554f, 0.00773f, 0.008267f, 0.008298f, 0.008046f, 0.007634f, 0.007017f, 0.006069f, 0.004714f,
0.002971f, 0.000964f, -0.001045f, -0.002613f, -0.003225f, -0.00255f, -0.000663f, 0.001996f, 0.004807f, 0.007125f,
0.008382f, 0.008222f, 0.006666f, 0.004178f, 0.001542f, -0.000432f, -0.001214f, -0.000758f, 0.000512f, 0.001911f,
0.002816f, 0.002902f, 0.00219f, 0.000986f, -0.00024f, -0.001024f, -0.001127f, -0.00067f, -0.000032f, 0.00045f,
0.000686f, 0.000753f, 0.000716f, 0.000559f, 0.000244f, -0.000244f, -0.000916f, -0.001755f, -0.002634f, -0.003285f,
-0.003414f, -0.002878f, -0.001764f, -0.000365f, 0.00088f, 0.001439f, 0.000841f, -0.001032f, -0.003775f, -0.006619f,
-0.008753f, -0.009573f, -0.008803f, -0.006593f, -0.00353f, -0.000465f, 0.001824f, 0.002918f, 0.002821f, 0.001845f,
0.000454f, -0.000888f, -0.001853f, -0.00232f, -0.002341f, -0.002028f, -0.001443f, -0.000593f, 0.0005f, 0.001734f,
0.002897f, 0.00369f, 0.003811f, 0.003093f, 0.001634f, -0.000132f, -0.001529f, -0.001903f, -0.000975f, 0.000953f,
0.003133f, 0.004731f, 0.005171f, 0.004334f, 0.002592f, 0.000655f, -0.000745f, -0.001213f, -0.000816f, 0.000107f,
0.001201f, 0.002179f, 0.002795f, 0.00289f, 0.002518f, 0.001931f, 0.001419f, 0.001132f, 0.000953f, 0.000546f,
-0.000399f, -0.001888f, -0.003545f, -0.004777f, -0.005071f, -0.004293f, -0.002772f, -0.00107f, 0.000348f, 0.001278f,
0.001762f, 0.002008f, 0.002269f, 0.002674f, 0.003088f, 0.003178f, 0.002637f, 0.00136f, -0.000517f, -0.002643f,
-0.004514f, -0.005634f, -0.005706f, -0.004745f, -0.003052f, -0.001086f, 0.000666f, 0.001841f, 0.00234f, 0.00232f,
0.002016f, 0.00157f, 0.000986f, 0.000189f, -0.00089f, -0.002219f, -0.003587f, -0.004636f, -0.004981f, -0.004391f,
-0.002924f, -0.000953f, 0.000963f, 0.002282f, 0.002668f, 0.002073f, 0.000701f, -0.00112f, -0.00306f, -0.004809f,
-0.006055f, -0.006533f, -0.00617f, -0.005182f, -0.004006f, -0.003093f, -0.002706f, -0.002825f, -0.003209f, -0.003552f,
-0.003652f, -0.003507f, -0.003302f, -0.003286f, -0.003617f, -0.004244f, -0.004915f, -0.005325f, -0.005304f, -0.004886f,
-0.00426f, -0.003656f, -0.00327f, -0.003193f,
};


//R4.00 TRAIN
const float TIR2[1024] = {
-0.010859f, -0.011482f, -0.012135f, -0.012821f, -0.013543f, -0.014306f, -0.015111f, -0.015953f, -0.016829f, -0.017734f,
-0.01866f, -0.019604f, -0.020561f, -0.02154f, -0.022546f, -0.023572f, -0.024621f, -0.025686f, -0.026774f, -0.027855f,
-0.029055f, -0.030425f, -0.031492f, -0.032351f, -0.03379f, -0.036015f, -0.038673f, -0.041361f, -0.043816f, -0.045953f,
-0.047806f, -0.049445f, -0.050947f, -0.052374f, -0.053742f, -0.055039f, -0.056247f, -0.057336f, -0.058172f, -0.058448f,
-0.057945f, -0.057072f, -0.057233f, -0.060764f, -0.070361f, -0.088388f, -0.118706f, -0.172427f, -0.26703f, -0.403797f,
-0.539908f, -0.598069f, -0.513305f, -0.269115f, 0.09551f, 0.494842f, 0.824416f, 1.0f, 0.978366f, 0.7709f,
0.450147f, 0.111304f, -0.173201f, -0.358874f, -0.431949f, -0.414759f, -0.347135f, -0.264602f, -0.191217f, -0.135111f,
-0.0821f, -0.004938f, 0.114813f, 0.273909f, 0.436808f, 0.542687f, 0.550129f, 0.463433f, 0.314276f, 0.146707f,
0.009207f, -0.063679f, -0.063852f, -0.010821f, 0.058314f, 0.111688f, 0.13519f, 0.125271f, 0.08385f, 0.022105f,
-0.035175f, -0.055213f, -0.018387f, 0.066759f, 0.171526f, 0.263506f, 0.319188f, 0.330382f, 0.302321f, 0.248581f,
0.187245f, 0.137473f, 0.113731f, 0.115888f, 0.126028f, 0.121254f, 0.09078f, 0.040921f, -0.013468f, -0.058899f,
-0.08416f, -0.078121f, -0.035459f, 0.035699f, 0.115174f, 0.179423f, 0.211456f, 0.206978f, 0.173285f, 0.123158f,
0.070372f, 0.0284f, 0.006895f, 0.005905f, 0.015414f, 0.022086f, 0.017169f, 0.000872f, -0.018922f, -0.032585f,
-0.03327f, -0.018405f, 0.008686f, 0.0398f, 0.066433f, 0.083218f, 0.08864f, 0.082913f, 0.065496f, 0.036653f,
0.000434f, -0.03653f, -0.068538f, -0.092252f, -0.105834f, -0.107585f, -0.096653f, -0.075307f, -0.049382f, -0.025218f,
-0.005527f, 0.010088f, 0.021349f, 0.027284f, 0.027839f, 0.022802f, 0.011243f, -0.008434f, -0.038931f, -0.081137f,
-0.130261f, -0.176326f, -0.207746f, -0.215692f, -0.197205f, -0.155839f, -0.100841f, -0.044716f, 0.000487f, 0.026942f,
0.033228f, 0.022715f, 0.00025f, -0.029289f, -0.061261f, -0.091244f, -0.115053f, -0.130037f, -0.136106f, -0.134876f,
-0.128086f, -0.116285f, -0.099543f, -0.079683f, -0.060416f, -0.045666f, -0.03843f, -0.040029f, -0.049621f, -0.064553f,
-0.081223f, -0.096095f, -0.106957f, -0.113406f, -0.115917f, -0.114891f, -0.110752f, -0.104394f, -0.096965f, -0.089214f,
-0.081221f, -0.073002f, -0.065819f, -0.062553f, -0.066077f, -0.077125f, -0.093647f, -0.111792f, -0.127224f, -0.135743f,
-0.134033f, -0.121244f, -0.099768f, -0.074157f, -0.049495f, -0.030139f, -0.019027f, -0.017639f, -0.025956f, -0.042221f,
-0.063237f, -0.085398f, -0.10577f, -0.122236f, -0.132861f, -0.135963f, -0.130775f, -0.117602f, -0.097935f, -0.074598f,
-0.051435f, -0.03301f, -0.023795f, -0.026297f, -0.039498f, -0.058951f, -0.078562f, -0.093067f, -0.099605f, -0.098026f,
-0.090557f, -0.080751f, -0.071959f, -0.066157f, -0.063578f, -0.063098f, -0.062961f, -0.061579f, -0.05822f, -0.05315f,
-0.047513f, -0.043011f, -0.041021f, -0.041748f, -0.044056f, -0.046066f, -0.046333f, -0.044712f, -0.042235f, -0.040378f,
-0.040154f, -0.041585f, -0.043792f, -0.045271f, -0.044398f, -0.040336f, -0.033578f, -0.025566f, -0.017833f, -0.011575f,
-0.007715f, -0.006767f, -0.008362f, -0.011194f, -0.013595f, -0.014225f, -0.012584f, -0.009263f, -0.005729f, -0.00365f,
-0.004073f, -0.006902f, -0.011027f, -0.014974f, -0.017517f, -0.017915f, -0.015898f, -0.011774f, -0.006509f, -0.001465f,
0.001972f, 0.002831f, 0.001159f, -0.001798f, -0.004187f, -0.004447f, -0.001956f, 0.002817f, 0.008599f, 0.013798f,
0.01705f, 0.017756f, 0.016229f, 0.013392f, 0.010276f, 0.007523f, 0.00525f, 0.003329f, 0.001686f, 0.000449f,
0.0f, 0.000928f, 0.003814f, 0.00884f, 0.01555f, 0.022901f, 0.029493f, 0.034003f, 0.035619f, 0.034191f,
0.030231f, 0.024837f, 0.019449f, 0.015568f, 0.014235f, 0.015563f, 0.01896f, 0.023637f, 0.028686f, 0.033094f,
0.036059f, 0.037318f, 0.037251f, 0.036719f, 0.03666f, 0.037679f, 0.03986f, 0.042891f, 0.046344f, 0.049774f,
0.052733f, 0.054867f, 0.055972f, 0.055912f, 0.054479f, 0.05145f, 0.046923f, 0.041491f, 0.036086f, 0.031698f,
0.029103f, 0.028666f, 0.030386f, 0.033895f, 0.038428f, 0.043111f, 0.047338f, 0.050764f, 0.053149f, 0.054397f,
0.054553f, 0.053594f, 0.051455f, 0.04827f, 0.044345f, 0.040014f, 0.035671f, 0.031778f, 0.028749f, 0.026872f,
0.026309f, 0.027138f, 0.029352f, 0.03278f, 0.036992f, 0.04127f, 0.044888f, 0.04756f, 0.049495f, 0.050972f,
0.051984f, 0.052291f, 0.051693f, 0.050205f, 0.04803f, 0.045466f, 0.042823f, 0.040436f, 0.038669f, 0.037788f,
0.037829f, 0.038579f, 0.039658f, 0.040681f, 0.041374f, 0.041624f, 0.041589f, 0.041756f, 0.042671f, 0.044565f,
0.047183f, 0.049854f, 0.051754f, 0.052272f, 0.051205f, 0.048748f, 0.04541f, 0.041835f, 0.038539f, 0.035867f,
0.034114f, 0.033539f, 0.034201f, 0.035777f, 0.037535f, 0.038596f, 0.038315f, 0.036627f, 0.034106f, 0.031658f,
0.030037f, 0.029627f, 0.030522f, 0.032609f, 0.035539f, 0.038766f, 0.041677f, 0.043695f, 0.044448f, 0.043932f,
0.042454f, 0.040473f, 0.038448f, 0.036694f, 0.035343f, 0.034379f, 0.033703f, 0.033204f, 0.032779f, 0.032398f,
0.032165f, 0.032234f, 0.032711f, 0.033649f, 0.034972f, 0.036413f, 0.0376f, 0.038185f, 0.037985f, 0.037115f,
0.035948f, 0.034927f, 0.034375f, 0.034368f, 0.034692f, 0.034931f, 0.034671f, 0.033669f, 0.031969f, 0.029927f,
0.028091f, 0.026973f, 0.0269f, 0.027901f, 0.02963f, 0.031426f, 0.032605f, 0.032809f, 0.032178f, 0.031208f,
0.030424f, 0.030143f, 0.0304f, 0.031027f, 0.031827f, 0.032666f, 0.033401f, 0.033854f, 0.033921f, 0.033649f,
0.03316f, 0.032519f, 0.031696f, 0.030657f, 0.02946f, 0.028232f, 0.027071f, 0.026085f, 0.025501f, 0.025567f,
0.026383f, 0.027846f, 0.029646f, 0.031232f, 0.031923f, 0.031217f, 0.029056f, 0.025867f, 0.022436f, 0.01966f,
0.018208f, 0.018304f, 0.01969f, 0.021748f, 0.023766f, 0.025179f, 0.025695f, 0.025355f, 0.024495f, 0.023558f,
0.022869f, 0.022522f, 0.02241f, 0.022314f, 0.022011f, 0.021384f, 0.020489f, 0.019541f, 0.01882f, 0.018524f,
0.018694f, 0.019231f, 0.019907f, 0.02042f, 0.020519f, 0.020075f, 0.019119f, 0.017848f, 0.016543f, 0.015412f,
0.014494f, 0.013697f, 0.012884f, 0.011954f, 0.010922f, 0.009891f, 0.008995f, 0.008456f, 0.008571f, 0.009514f,
0.011108f, 0.012741f, 0.013579f, 0.013029f, 0.011053f, 0.008079f, 0.004735f, 0.00166f, -0.000647f, -0.001985f,
-0.002491f, -0.002488f, -0.002226f, -0.001753f, -0.001028f, -0.000079f, 0.001005f, 0.002092f, 0.002902f, 0.003035f,
0.002222f, 0.000467f, -0.00203f, -0.004921f, -0.007678f, -0.009745f, -0.010772f, -0.010692f, -0.009692f, -0.008191f,
-0.006741f, -0.005824f, -0.005664f, -0.006141f, -0.006886f, -0.007553f, -0.008016f, -0.008365f, -0.008805f, -0.009558f,
-0.010735f, -0.012217f, -0.013697f, -0.014826f, -0.015373f, -0.015352f, -0.015084f, -0.015065f, -0.015697f, -0.017073f,
-0.01897f, -0.020969f, -0.022586f, -0.023425f, -0.023296f, -0.022271f, -0.020654f, -0.01888f, -0.01733f, -0.016255f,
-0.015784f, -0.015916f, -0.016551f, -0.017565f, -0.018878f, -0.020421f, -0.022042f, -0.023505f, -0.024598f, -0.025212f,
-0.025359f, -0.025168f, -0.024831f, -0.024513f, -0.024348f, -0.024432f, -0.024757f, -0.025223f, -0.025713f, -0.026144f,
-0.026509f, -0.026854f, -0.0272f, -0.027526f, -0.027802f, -0.027978f, -0.027983f, -0.027772f, -0.027401f, -0.027042f,
-0.026893f, -0.0271f, -0.027747f, -0.028848f, -0.030318f, -0.031949f, -0.03343f, -0.034448f, -0.034769f, -0.034294f,
-0.033095f, -0.031371f, -0.029392f, -0.027491f, -0.026013f, -0.0252f, -0.025082f, -0.025508f, -0.026298f, -0.027285f,
-0.028285f, -0.029163f, -0.029879f, -0.030483f, -0.031044f, -0.031521f, -0.03173f, -0.031462f, -0.03061f, -0.029171f,
-0.027239f, -0.025111f, -0.023272f, -0.022134f, -0.021886f, -0.022467f, -0.023537f, -0.024619f, -0.025316f, -0.025403f,
-0.024935f, -0.02425f, -0.023751f, -0.023682f, -0.024063f, -0.024729f, -0.025442f, -0.025971f, -0.026198f, -0.026143f,
-0.025864f, -0.025366f, -0.024628f, -0.023694f, -0.022728f, -0.021926f, -0.021394f, -0.02113f, -0.02103f, -0.020941f,
-0.020855f, -0.021003f, -0.021553f, -0.022331f, -0.023017f, -0.023361f, -0.023169f, -0.022428f, -0.021373f, -0.020311f,
-0.01948f, -0.019054f, -0.019138f, -0.019801f, -0.021043f, -0.022612f, -0.023988f, -0.024675f, -0.024558f, -0.023933f,
-0.023172f, -0.022502f, -0.02208f, -0.022002f, -0.022164f, -0.022171f, -0.021501f, -0.019922f, -0.017774f, -0.015762f,
-0.014468f, -0.014175f, -0.014988f, -0.016817f, -0.01921f, -0.021479f, -0.023081f, -0.023833f, -0.023858f, -0.023402f,
-0.022651f, -0.021725f, -0.020724f, -0.019651f, -0.018397f, -0.01689f, -0.015191f, -0.013482f, -0.012098f, -0.011446f,
-0.011797f, -0.013102f, -0.014945f, -0.01669f, -0.017771f, -0.017926f, -0.017296f, -0.01635f, -0.015607f, -0.015345f,
-0.015474f, -0.015673f, -0.015639f, -0.015197f, -0.014269f, -0.012895f, -0.011304f, -0.009905f, -0.009172f, -0.009446f,
-0.0107f, -0.01251f, -0.01427f, -0.015431f, -0.015653f, -0.014871f, -0.013335f, -0.011601f, -0.010339f, -0.010017f,
-0.010711f, -0.01216f, -0.01391f, -0.01547f, -0.016461f, -0.016672f, -0.016043f, -0.014732f, -0.013149f, -0.011777f,
-0.01095f, -0.010792f, -0.011252f, -0.012143f, -0.013211f, -0.014201f, -0.014933f, -0.01537f, -0.015603f, -0.015773f,
-0.016013f, -0.01638f, -0.016774f, -0.01692f, -0.016471f, -0.015166f, -0.013023f, -0.010468f, -0.008201f, -0.006897f,
-0.006915f, -0.008122f, -0.009956f, -0.011751f, -0.013003f, -0.013443f, -0.013045f, -0.012062f, -0.010979f, -0.010283f,
-0.010228f, -0.010735f, -0.01142f, -0.011753f, -0.011296f, -0.009908f, -0.007823f, -0.005586f, -0.003864f, -0.003209f,
-0.003833f, -0.005484f, -0.007545f, -0.009291f, -0.01014f, -0.009811f, -0.008409f, -0.006374f, -0.00427f, -0.002587f,
-0.001641f, -0.001485f, -0.001905f, -0.002534f, -0.003035f, -0.003252f, -0.003242f, -0.003178f, -0.003257f, -0.003596f,
-0.004131f, -0.004648f, -0.004885f, -0.004652f, -0.00394f, -0.002916f, -0.001792f, -0.000752f, 0.000011f, 0.000316f,
0.000103f, -0.000514f, -0.00131f, -0.002025f, -0.002407f, -0.002298f, -0.001768f, -0.001106f, -0.000644f, -0.0006f,
-0.001044f, -0.001944f, -0.003172f, -0.004472f, -0.005512f, -0.006027f, -0.005933f, -0.005333f, -0.004427f, -0.003403f,
-0.002362f, -0.001296f, -0.00016f, 0.001041f, 0.002206f, 0.00314f, 0.003573f, 0.003259f, 0.002134f, 0.000388f,
-0.001604f, -0.003428f, -0.004751f, -0.00535f, -0.005091f, -0.00395f, -0.002091f, 0.000131f, 0.002246f, 0.003826f,
0.00465f, 0.004751f, 0.004329f, 0.003606f, 0.002738f, 0.001864f, 0.001153f, 0.000753f, 0.000709f, 0.00097f,
0.001449f, 0.00204f, 0.002648f, 0.003241f, 0.003844f, 0.004491f, 0.005125f, 0.005546f, 0.005538f, 0.005038f,
0.004152f, 0.003084f, 0.002071f, 0.001332f, 0.001032f, 0.001213f, 0.001785f, 0.002613f, 0.00354f, 0.004413f,
0.005132f, 0.005682f, 0.00614f, 0.00663f, 0.007196f, 0.007748f, 0.008111f, 0.008091f, 0.007562f, 0.006552f,
0.005255f, 0.003985f, 0.003067f, 0.002726f, 0.003051f, 0.004002f, 0.00543f, 0.007093f, 0.008712f, 0.010022f,
0.010825f, 0.011083f, 0.010967f, 0.010754f, 0.010681f, 0.01084f, 0.011119f, 0.011249f, 0.010971f, 0.010184f,
0.008958f, 0.007522f, 0.006212f, 0.005348f, 0.005111f, 0.005503f, 0.006411f, 0.007659f, 0.009068f, 0.010474f,
0.011718f, 0.012655f, 0.01321f, 0.013364f, 0.013123f, 0.012513f, 0.011581f, 0.010422f, 0.009222f, 0.008232f,
0.007659f, 0.007614f, 0.008096f, 0.00899f, 0.010097f, 0.011187f, 0.012083f, 0.012684f, 0.012944f, 0.012897f,
0.01265f, 0.012348f, 0.01214f, 0.012144f, 0.012401f, 0.012867f, 0.013382f, 0.013688f, 0.013575f, 0.012991f,
0.012049f, 0.010996f, 0.01014f, 0.009725f, 0.009851f, 0.010433f, 0.011227f, 0.011956f, 0.012432f, 0.012608f,
0.012553f, 0.012399f, 0.012269f, 0.01227f, 0.012468f, 0.012807f, 0.013092f, 0.013108f, 0.012738f, 0.012003f,
0.011084f, 0.010262f, 0.009804f, 0.009857f, 0.010395f, 0.011239f, 0.012094f, 0.012584f, 0.009725f, 0.009851f,
0.010433f, 0.011227f, 0.011956f, 0.012432f,
};

//R4.00 TWEEDLE
const float TIR3[1024] = {
0.000268f, -0.006528f, -0.013403f, -0.016702f, -0.015893f, -0.014212f, -0.015276f, -0.016037f, -0.007364f, 0.016961f,
0.051263f, 0.081054f, 0.095829f, 0.097061f, 0.096284f, 0.108655f, 0.142637f, 0.252884f, 0.427694f, 0.623354f,
0.812277f, 0.955808f, 1.0f, 0.899673f, 0.648894f, 0.289452f, -0.10501f, -0.45314f, -0.691508f, -0.787766f,
-0.746785f, -0.608078f, -0.427793f, -0.257476f, -0.127693f, -0.045253f, 0.001778f, 0.031721f, 0.057664f, 0.081209f,
0.095117f, 0.091787f, 0.068599f, 0.029306f, -0.019102f, -0.066544f, -0.102743f, -0.122273f, -0.127631f, -0.12714f,
-0.128709f, -0.136423f, -0.149859f, -0.166404f, -0.181921f, -0.192473f, -0.195659f, -0.191341f, -0.180181f, -0.16193f,
-0.136795f, -0.105933f, -0.072399f, -0.039506f, -0.010183f, 0.012368f, 0.024996f, 0.024791f, 0.011069f, -0.014658f,
-0.049064f, -0.087341f, -0.123419f, -0.15193f, -0.169322f, -0.175331f, -0.172136f, -0.163158f, -0.151864f, -0.141288f,
-0.132756f, -0.125598f, -0.118608f, -0.111135f, -0.103801f, -0.097981f, -0.09491f, -0.095658f, -0.100487f, -0.108544f,
-0.117614f, -0.12474f, -0.128134f, -0.127539f, -0.124472f, -0.12083f, -0.118721f, -0.118979f, -0.121105f, -0.123053f,
-0.122279f, -0.11764f, -0.109655f, -0.100043f, -0.090915f, -0.083889f, -0.079966f, -0.079064f, -0.079843f, -0.080772f,
-0.081097f, -0.081221f, -0.081616f, -0.082819f, -0.084881f, -0.087649f, -0.090065f, -0.090589f, -0.088531f, -0.08407f,
-0.078327f, -0.071661f, -0.065382f, -0.05999f, -0.056379f, -0.053827f, -0.051619f, -0.04941f, -0.047715f, -0.046476f,
-0.045304f, -0.044317f, -0.043794f, -0.04351f, -0.042525f, -0.040538f, -0.038421f, -0.036587f, -0.035102f, -0.034129f,
-0.034007f, -0.034574f, -0.034688f, -0.033103f, -0.029874f, -0.025555f, -0.020857f, -0.016334f, -0.013228f, -0.011788f,
-0.011572f, -0.011454f, -0.010801f, -0.009829f, -0.008587f, -0.00702f, -0.004948f, -0.002411f, 0.001571f, 0.007857f,
0.016633f, 0.026817f, 0.036989f, 0.045703f, 0.051666f, 0.053526f, 0.051196f, 0.04536f, 0.037906f, 0.030482f,
0.024722f, 0.021823f, 0.022363f, 0.025583f, 0.03019f, 0.034649f, 0.038214f, 0.040335f, 0.041179f, 0.041217f,
0.040886f, 0.040114f, 0.038677f, 0.036475f, 0.033998f, 0.032124f, 0.031491f, 0.033151f, 0.037574f, 0.044558f,
0.052925f, 0.060946f, 0.066822f, 0.069699f, 0.069761f, 0.067894f, 0.066111f, 0.066444f, 0.070108f, 0.077152f,
0.086565f, 0.096837f, 0.106349f, 0.113802f, 0.118804f, 0.121773f, 0.123649f, 0.125139f, 0.12633f, 0.126942f,
0.126547f, 0.125078f, 0.122934f, 0.12058f, 0.118982f, 0.118851f, 0.120448f, 0.122913f, 0.125229f, 0.126108f,
0.124504f, 0.120154f, 0.113628f, 0.106717f, 0.101236f, 0.098365f, 0.098459f, 0.100654f, 0.103456f, 0.104871f,
0.103665f, 0.09961f, 0.093656f, 0.08744f, 0.082527f, 0.079685f, 0.078838f, 0.079234f, 0.079888f, 0.08029f,
0.080364f, 0.080619f, 0.081536f, 0.083612f, 0.086935f, 0.091375f, 0.096334f, 0.100721f, 0.103787f, 0.104733f,
0.10401f, 0.102208f, 0.100359f, 0.099183f, 0.098968f, 0.099586f, 0.100379f, 0.101012f, 0.101092f, 0.100423f,
0.099168f, 0.097346f, 0.094909f, 0.092113f, 0.088824f, 0.085128f, 0.080904f, 0.076512f, 0.072032f, 0.067757f,
0.063898f, 0.060817f, 0.05847f, 0.056513f, 0.054855f, 0.053066f, 0.051172f, 0.048825f, 0.046012f, 0.042929f,
0.039968f, 0.037426f, 0.035446f, 0.034129f, 0.033597f, 0.033759f, 0.034407f, 0.035329f, 0.036f, 0.036363f,
0.035725f, 0.034616f, 0.033037f, 0.03144f, 0.030248f, 0.029776f, 0.029847f, 0.030111f, 0.030212f, 0.029605f,
0.028166f, 0.026052f, 0.023852f, 0.021842f, 0.020241f, 0.019237f, 0.018636f, 0.018148f, 0.017273f, 0.016313f,
0.014973f, 0.013503f, 0.012194f, 0.011146f, 0.010295f, 0.009533f, 0.008502f, 0.006926f, 0.004744f, 0.002287f,
-0.000299f, -0.002262f, -0.003326f, -0.003217f, -0.002246f, -0.000861f, 0.00039f, 0.000793f, 0.000262f, -0.001288f,
-0.003663f, -0.006244f, -0.008659f, -0.010412f, -0.011502f, -0.011779f, -0.011445f, -0.010683f, -0.00968f, -0.008616f,
-0.007781f, -0.007224f, -0.007032f, -0.00728f, -0.007879f, -0.008723f, -0.01004f, -0.011664f, -0.013373f, -0.015135f,
-0.016543f, -0.017554f, -0.01791f, -0.017696f, -0.017037f, -0.01618f, -0.01549f, -0.015266f, -0.01553f, -0.016545f,
-0.018204f, -0.020339f, -0.022598f, -0.024807f, -0.026571f, -0.027891f, -0.028808f, -0.02947f, -0.030052f, -0.030678f,
-0.031072f, -0.031442f, -0.031594f, -0.031574f, -0.031362f, -0.0312f, -0.0312f, -0.031557f, -0.032276f, -0.033181f,
-0.034195f, -0.034965f, -0.035332f, -0.035303f, -0.034822f, -0.034046f, -0.033082f, -0.032314f, -0.031767f, -0.031688f,
-0.031761f, -0.03187f, -0.031808f, -0.031467f, -0.030806f, -0.029898f, -0.028815f, -0.027735f, -0.026916f, -0.02618f,
-0.025491f, -0.024955f, -0.024401f, -0.024136f, -0.023978f, -0.024095f, -0.024606f, -0.025642f, -0.027023f, -0.028363f,
-0.029536f, -0.030154f, -0.030373f, -0.03f, -0.029321f, -0.028814f, -0.028712f, -0.029181f, -0.030246f, -0.03172f,
-0.033254f, -0.034676f, -0.03572f, -0.036219f, -0.036337f, -0.036305f, -0.035971f, -0.035484f, -0.034903f, -0.034218f,
-0.033415f, -0.032444f, -0.031626f, -0.031013f, -0.030932f, -0.031177f, -0.031737f, -0.032635f, -0.033525f, -0.034359f,
-0.0347f, -0.03484f, -0.034504f, -0.033983f, -0.033312f, -0.032686f, -0.032238f, -0.032154f, -0.032154f, -0.032379f,
-0.03269f, -0.0329f, -0.033073f, -0.033049f, -0.032761f, -0.032462f, -0.032199f, -0.031931f, -0.031865f, -0.032028f,
-0.032276f, -0.032458f, -0.032483f, -0.032262f, -0.031844f, -0.031361f, -0.030856f, -0.030486f, -0.030377f, -0.030479f,
-0.0306f, -0.030642f, -0.030704f, -0.03066f, -0.030677f, -0.0307f, -0.030783f, -0.030926f, -0.031068f, -0.031023f,
-0.030767f, -0.030154f, -0.029506f, -0.028781f, -0.028171f, -0.027838f, -0.027861f, -0.028075f, -0.028196f, -0.028409f,
-0.028403f, -0.02822f, -0.027934f, -0.027592f, -0.027326f, -0.027175f, -0.02704f, -0.026989f, -0.026779f, -0.026571f,
-0.026231f, -0.026051f, -0.025995f, -0.026046f, -0.026359f, -0.026756f, -0.026976f, -0.027069f, -0.026711f, -0.026001f,
-0.025014f, -0.023911f, -0.022922f, -0.022304f, -0.022029f, -0.022095f, -0.022499f, -0.023024f, -0.023434f, -0.023706f,
-0.023696f, -0.023427f, -0.023003f, -0.022332f, -0.021736f, -0.021151f, -0.02077f, -0.020532f, -0.020448f, -0.020457f,
-0.020526f, -0.020518f, -0.020527f, -0.020298f, -0.0201f, -0.019667f, -0.019131f, -0.018476f, -0.017862f, -0.017152f,
-0.016694f, -0.016283f, -0.016171f, -0.016299f, -0.016568f, -0.016946f, -0.017236f, -0.017419f, -0.017352f, -0.017069f,
-0.016529f, -0.015992f, -0.015374f, -0.01493f, -0.01458f, -0.01418f, -0.013833f, -0.013475f, -0.013122f, -0.012759f,
-0.012524f, -0.012548f, -0.01259f, -0.012708f, -0.012688f, -0.012608f, -0.012246f, -0.011843f, -0.01138f, -0.010933f,
-0.010709f, -0.010587f, -0.010496f, -0.010505f, -0.01037f, -0.010179f, -0.009703f, -0.009217f, -0.008701f, -0.00824f,
-0.007799f, -0.007452f, -0.007164f, -0.006882f, -0.006752f, -0.006643f, -0.006611f, -0.006733f, -0.006855f, -0.006986f,
-0.006879f, -0.006706f, -0.006399f, -0.005972f, -0.005501f, -0.004994f, -0.004552f, -0.004237f, -0.003949f, -0.003834f,
-0.003772f, -0.003864f, -0.003919f, -0.003911f, -0.003737f, -0.003475f, -0.003155f, -0.002647f, -0.002192f, -0.001807f,
-0.00158f, -0.001397f, -0.001489f, -0.001521f, -0.00171f, -0.001779f, -0.001751f, -0.00152f, -0.001216f, -0.000877f,
-0.00048f, -0.00012f, 0.000072f, 0.000183f, 0.000224f, 0.000187f, 0.000087f, 0.000162f, 0.000259f, 0.000506f,
0.000894f, 0.001359f, 0.001836f, 0.002248f, 0.002554f, 0.002572f, 0.002582f, 0.002371f, 0.002264f, 0.002278f,
0.002382f, 0.002675f, 0.002993f, 0.00332f, 0.00358f, 0.003767f, 0.00387f, 0.003923f, 0.004105f, 0.004144f,
0.004342f, 0.004436f, 0.004598f, 0.004588f, 0.00457f, 0.004553f, 0.004577f, 0.004704f, 0.004787f, 0.005125f,
0.005425f, 0.005851f, 0.006096f, 0.006414f, 0.006568f, 0.006774f, 0.006739f, 0.006651f, 0.006476f, 0.006378f,
0.006267f, 0.006308f, 0.006313f, 0.00649f, 0.006699f, 0.006942f, 0.007158f, 0.007359f, 0.007444f, 0.007462f,
0.007355f, 0.007315f, 0.007292f, 0.007309f, 0.007574f, 0.008f, 0.008457f, 0.008986f, 0.009289f, 0.009519f,
0.009395f, 0.009273f, 0.00905f, 0.008751f, 0.008479f, 0.008268f, 0.008245f, 0.008268f, 0.008436f, 0.008557f,
0.008812f, 0.009036f, 0.009269f, 0.009427f, 0.009617f, 0.009634f, 0.009643f, 0.009552f, 0.009458f, 0.009471f,
0.00957f, 0.009877f, 0.010182f, 0.010472f, 0.01073f, 0.010817f, 0.01063f, 0.010179f, 0.009733f, 0.009287f,
0.009023f, 0.009026f, 0.009355f, 0.009846f, 0.010405f, 0.010823f, 0.011058f, 0.011111f, 0.010951f, 0.010762f,
0.010619f, 0.010535f, 0.010598f, 0.010649f, 0.010731f, 0.010784f, 0.010888f, 0.010928f, 0.011104f, 0.011278f,
0.011459f, 0.011567f, 0.011596f, 0.011429f, 0.011079f, 0.010672f, 0.010226f, 0.009935f, 0.009925f, 0.010083f,
0.010496f, 0.010955f, 0.01148f, 0.011763f, 0.0119f, 0.011834f, 0.011601f, 0.011309f, 0.010924f, 0.010643f,
0.010424f, 0.010281f, 0.010298f, 0.010432f, 0.010734f, 0.010854f, 0.011045f, 0.011106f, 0.010986f, 0.010818f,
0.010523f, 0.010312f, 0.010087f, 0.009928f, 0.009911f, 0.010019f, 0.010128f, 0.010381f, 0.010551f, 0.010698f,
0.010647f, 0.010564f, 0.010467f, 0.010402f, 0.010352f, 0.010313f, 0.010344f, 0.010288f, 0.010224f, 0.010127f,
0.009848f, 0.009743f, 0.009518f, 0.009488f, 0.009522f, 0.009605f, 0.009805f, 0.010095f, 0.010197f, 0.010159f,
0.009936f, 0.009572f, 0.009203f, 0.008959f, 0.008869f, 0.008994f, 0.00904f, 0.00911f, 0.009017f, 0.00874f,
0.008584f, 0.008453f, 0.008457f, 0.008582f, 0.008751f, 0.008797f, 0.00879f, 0.008611f, 0.008423f, 0.008151f,
0.007986f, 0.007922f, 0.008065f, 0.008238f, 0.008338f, 0.008327f, 0.008269f, 0.008003f, 0.007874f, 0.007831f,
0.008014f, 0.008253f, 0.00861f, 0.00872f, 0.008555f, 0.008128f, 0.00748f, 0.006953f, 0.006537f, 0.006441f,
0.006566f, 0.006869f, 0.007228f, 0.007445f, 0.007585f, 0.00739f, 0.007141f, 0.006772f, 0.00652f, 0.006464f,
0.006647f, 0.006876f, 0.007307f, 0.007627f, 0.007701f, 0.007617f, 0.00734f, 0.006932f, 0.00657f, 0.006152f,
0.005859f, 0.005594f, 0.005301f, 0.005027f, 0.004881f, 0.004888f, 0.004994f, 0.005369f, 0.005818f, 0.006418f,
0.006947f, 0.007336f, 0.007338f, 0.007114f, 0.006507f, 0.005737f, 0.004933f, 0.004383f, 0.004075f, 0.004228f,
0.004461f, 0.004807f, 0.004971f, 0.005031f, 0.004871f, 0.004629f, 0.004291f, 0.004142f, 0.004168f, 0.00422f,
0.004441f, 0.004663f, 0.00479f, 0.004907f, 0.004693f, 0.004509f, 0.004168f, 0.003875f, 0.003539f, 0.003324f,
0.003141f, 0.003103f, 0.003056f, 0.003265f, 0.003452f, 0.003784f, 0.003953f, 0.004047f, 0.003802f, 0.003317f,
0.002604f, 0.00202f, 0.001672f, 0.001592f, 0.001988f, 0.002575f, 0.003401f, 0.004091f, 0.004527f, 0.004544f,
0.004192f, 0.003605f, 0.002776f, 0.002097f, 0.001644f, 0.001389f, 0.001472f, 0.001691f, 0.002049f, 0.002414f,
0.002748f, 0.003062f, 0.003206f, 0.003231f, 0.003109f, 0.002782f, 0.002382f, 0.001892f, 0.001565f, 0.001503f,
0.001721f, 0.002061f, 0.002574f, 0.002832f, 0.002963f, 0.002729f, 0.002309f, 0.001845f, 0.00142f, 0.00123f,
0.000246f, 0.000199f, 0.000239f, 0.000222f, 0.000281f, 0.000279f, 0.000277f, 0.000262f, 0.00026f, 0.000232f,
0.000208f, 0.000198f, 0.000134f, 0.000068f, -0.000021f, -0.00008f, -0.000132f, -0.000199f, -0.000212f, -0.000255f,
-0.000201f, -0.000263f, -0.000245f, -0.000297f, -0.000245f, -0.000295f, -0.000371f, -0.000354f, -0.00041f, -0.000372f,
-0.000328f, -0.000277f, -0.000299f, -0.000232f, -0.000231f, -0.000267f, -0.000311f, -0.000294f, -0.000387f, -0.000422f,
-0.00052f, -0.000628f, -0.000682f, -0.000794f, -0.000873f, -0.000885f, -0.000863f, -0.000855f, -0.000796f, -0.000709f,
-0.000655f, -0.000593f, -0.000577f, -0.000582f, -0.000616f, -0.00065f, -0.000638f, -0.00065f, -0.000624f, -0.000702f,
-0.000715f, -0.000783f, -0.000903f, -0.000955f, -0.001042f, -0.001085f, -0.001121f, -0.001103f, -0.001061f, -0.001034f,
-0.000994f, -0.000908f, -0.000861f, -0.000781f,
};


//R4.00 Div 13
const float TIR4[1024] = {
-0.003082f, -0.003296f, -0.002869f, -0.001251f, 0.001617f, 0.005432f, 0.009399f, 0.012665f, 0.014587f, 0.014801f,
0.013214f, 0.009796f, 0.004944f, -0.00058f, -0.005493f, -0.008606f, -0.009277f, -0.00766f, -0.004517f, -0.000702f,
0.00351f, 0.008026f, 0.012817f, 0.017303f, 0.020569f, 0.022156f, 0.022522f, 0.022552f, 0.022369f, 0.020691f,
0.016724f, 0.014069f, 0.024353f, 0.065674f, 0.154175f, 0.291199f, 0.453705f, 0.594208f, 0.653687f, 0.582794f,
0.363739f, 0.02301f, -0.370789f, -0.725525f, -0.953583f, -1.0f, -0.860107f, -0.580261f, -0.242065f, 0.063507f,
0.263885f, 0.324707f, 0.2565f, 0.106232f, -0.06192f, -0.189819f, -0.244232f, -0.224823f, -0.158997f, -0.087006f,
-0.043945f, -0.046173f, -0.087585f, -0.145691f, -0.193329f, -0.210632f, -0.192261f, -0.147339f, -0.093384f, -0.047943f,
-0.021393f, -0.014832f, -0.021881f, -0.033325f, -0.041321f, -0.041809f, -0.034576f, -0.021759f, -0.006042f, 0.010376f,
0.026184f, 0.040588f, 0.052765f, 0.061554f, 0.06546f, 0.063141f, 0.053955f, 0.03891f, 0.021149f, 0.005585f,
-0.002319f, 0.001678f, 0.018768f, 0.046112f, 0.077393f, 0.104889f, 0.122345f, 0.127106f, 0.120972f, 0.109192f,
0.098022f, 0.091858f, 0.091614f, 0.094482f, 0.09549f, 0.09021f, 0.076874f, 0.057678f, 0.038025f, 0.024658f,
0.022919f, 0.034485f, 0.056458f, 0.082458f, 0.105042f, 0.1185f, 0.12088f, 0.114319f, 0.103668f, 0.094147f,
0.088989f, 0.088623f, 0.09079f, 0.092255f, 0.090546f, 0.085175f, 0.077606f, 0.070374f, 0.065704f, 0.064392f,
0.065643f, 0.067688f, 0.068909f, 0.068634f, 0.067688f, 0.067657f, 0.070099f, 0.075562f, 0.083221f, 0.091125f,
0.097137f, 0.099548f, 0.098114f, 0.093719f, 0.088257f, 0.083588f, 0.080902f, 0.080261f, 0.080872f, 0.081421f,
0.080902f, 0.078796f, 0.075439f, 0.071625f, 0.068146f, 0.065369f, 0.063202f, 0.061096f, 0.058502f, 0.055176f,
0.051361f, 0.047699f, 0.044678f, 0.042389f, 0.040314f, 0.037445f, 0.032928f, 0.026459f, 0.018524f, 0.010193f,
0.002533f, -0.003632f, -0.008148f, -0.01123f, -0.013184f, -0.013947f, -0.013123f, -0.010284f, -0.005524f, 0.000305f,
0.005402f, 0.007629f, 0.005096f, -0.003174f, -0.016754f, -0.033875f, -0.051788f, -0.067444f, -0.078278f, -0.082916f,
-0.081573f, -0.075928f, -0.068604f, -0.062286f, -0.058868f, -0.059082f, -0.062317f, -0.067261f, -0.072479f, -0.077179f,
-0.081177f, -0.084686f, -0.08786f, -0.090454f, -0.091705f, -0.090668f, -0.086823f, -0.080536f, -0.073181f, -0.066895f,
-0.063873f, -0.065491f, -0.071472f, -0.079956f, -0.08783f, -0.09201f, -0.090546f, -0.083282f, -0.072052f, -0.059875f,
-0.049988f, -0.044647f, -0.044434f, -0.048309f, -0.05423f, -0.06015f, -0.064789f, -0.068054f, -0.070709f, -0.0737f,
-0.077484f, -0.081573f, -0.084839f, -0.08609f, -0.084717f, -0.081268f, -0.077362f, -0.075165f, -0.076385f, -0.081665f,
-0.089935f, -0.098816f, -0.105377f, -0.107391f, -0.104187f, -0.097046f, -0.088806f, -0.082733f, -0.081207f, -0.084869f,
-0.092224f, -0.100403f, -0.106293f, -0.107849f, -0.104858f, -0.098877f, -0.092194f, -0.086914f, -0.083893f, -0.082642f,
-0.081726f, -0.07959f, -0.075256f, -0.068848f, -0.061432f, -0.054779f, -0.050476f, -0.049438f, -0.051422f, -0.055084f,
-0.058411f, -0.05957f, -0.057587f, -0.052734f, -0.046173f, -0.039551f, -0.03418f, -0.030579f, -0.028656f, -0.02774f,
-0.027191f, -0.02652f, -0.025604f, -0.024536f, -0.023407f, -0.022247f, -0.020782f, -0.018799f, -0.015961f, -0.012177f,
-0.007599f, -0.002655f, 0.002014f, 0.005798f, 0.00824f, 0.009216f, 0.009033f, 0.00824f, 0.007538f, 0.007568f,
0.008575f, 0.01059f, 0.013214f, 0.016113f, 0.018829f, 0.021118f, 0.022675f, 0.023376f, 0.023254f, 0.022552f,
0.021759f, 0.021515f, 0.022217f, 0.024109f, 0.026947f, 0.03006f, 0.032715f, 0.034241f, 0.034393f, 0.033447f,
0.032104f, 0.031342f, 0.03183f, 0.033936f, 0.037415f, 0.041565f, 0.045563f, 0.048767f, 0.050873f, 0.052032f,
0.052765f, 0.053589f, 0.05481f, 0.056396f, 0.057983f, 0.059235f, 0.059875f, 0.060059f, 0.060333f, 0.06131f,
0.063538f, 0.067078f, 0.071503f, 0.07605f, 0.079712f, 0.081696f, 0.081635f, 0.079834f, 0.076996f, 0.074097f,
0.072113f, 0.071564f, 0.072601f, 0.07486f, 0.077789f, 0.080719f, 0.083191f, 0.0849f, 0.085754f, 0.085846f,
0.085297f, 0.08432f, 0.083038f, 0.081604f, 0.080109f, 0.078613f, 0.077179f, 0.075897f, 0.075012f, 0.074646f,
0.07486f, 0.075592f, 0.076691f, 0.07782f, 0.078613f, 0.078766f, 0.078064f, 0.076477f, 0.074127f, 0.071259f,
0.068298f, 0.065674f, 0.06369f, 0.062531f, 0.062103f, 0.062103f, 0.062195f, 0.062134f, 0.061798f, 0.06134f,
0.060883f, 0.060547f, 0.060333f, 0.060059f, 0.059479f, 0.05838f, 0.056671f, 0.054504f, 0.052216f, 0.050232f,
0.04892f, 0.048401f, 0.048676f, 0.049408f, 0.050201f, 0.050629f, 0.050293f, 0.049103f, 0.047211f, 0.045013f,
0.042938f, 0.041321f, 0.040375f, 0.040039f, 0.040009f, 0.040009f, 0.039764f, 0.039154f, 0.038208f, 0.036987f,
0.035645f, 0.034119f, 0.032349f, 0.030243f, 0.02774f, 0.024902f, 0.021942f, 0.019135f, 0.016907f, 0.015472f,
0.014923f, 0.014984f, 0.015228f, 0.015076f, 0.014038f, 0.011871f, 0.008698f, 0.004944f, 0.001251f, -0.001892f,
-0.004059f, -0.005219f, -0.005615f, -0.005585f, -0.005524f, -0.005676f, -0.006104f, -0.006744f, -0.007538f, -0.008392f,
-0.009338f, -0.010498f, -0.011993f, -0.013885f, -0.016052f, -0.018341f, -0.020416f, -0.022034f, -0.023071f, -0.023529f,
-0.02359f, -0.023529f, -0.023651f, -0.024139f, -0.025024f, -0.026276f, -0.027649f, -0.028992f, -0.03009f, -0.030853f,
-0.031189f, -0.03125f, -0.031158f, -0.031189f, -0.031525f, -0.032318f, -0.033539f, -0.035065f, -0.036652f, -0.038025f,
-0.03894f, -0.039276f, -0.039154f, -0.038757f, -0.038391f, -0.0383f, -0.038666f, -0.039429f, -0.040436f, -0.041473f,
-0.042267f, -0.042755f, -0.042999f, -0.043121f, -0.043274f, -0.043518f, -0.043793f, -0.044037f, -0.044067f, -0.043915f,
-0.043579f, -0.043274f, -0.043182f, -0.043427f, -0.044037f, -0.044891f, -0.045746f, -0.046387f, -0.046631f, -0.046448f,
-0.04599f, -0.04541f, -0.044983f, -0.044861f, -0.045013f, -0.045349f, -0.045685f, -0.045837f, -0.045807f, -0.045654f,
-0.045624f, -0.045807f, -0.046234f, -0.046844f, -0.047363f, -0.047577f, -0.047241f, -0.046326f, -0.044983f, -0.043488f,
-0.042206f, -0.041443f, -0.041351f, -0.04184f, -0.042694f, -0.04361f, -0.044189f, -0.044312f, -0.043884f, -0.042999f,
-0.041901f, -0.040802f, -0.039917f, -0.039368f, -0.039185f, -0.039276f, -0.03952f, -0.039795f, -0.039917f, -0.039825f,
-0.039459f, -0.038879f, -0.038147f, -0.037292f, -0.036377f, -0.035431f, -0.034515f, -0.033691f, -0.033051f, -0.032623f,
-0.03244f, -0.032501f, -0.032745f, -0.032959f, -0.033112f, -0.03299f, -0.032562f, -0.031891f, -0.031006f, -0.03009f,
-0.029297f, -0.028656f, -0.028168f, -0.02774f, -0.027252f, -0.026581f, -0.025787f, -0.024963f, -0.024261f, -0.023804f,
-0.023651f, -0.023621f, -0.023621f, -0.023438f, -0.022949f, -0.022186f, -0.021271f, -0.020416f, -0.019775f, -0.019379f,
-0.019165f, -0.019012f, -0.018707f, -0.018127f, -0.017273f, -0.016235f, -0.015167f, -0.014252f, -0.01358f, -0.013123f,
-0.012878f, -0.012665f, -0.012421f, -0.012085f, -0.011658f, -0.01123f, -0.010803f, -0.010406f, -0.01001f, -0.009583f,
-0.009094f, -0.008484f, -0.007751f, -0.006927f, -0.006104f, -0.005341f, -0.00473f, -0.004303f, -0.004059f, -0.003998f,
-0.003967f, -0.003845f, -0.00354f, -0.002991f, -0.002136f, -0.001099f, -0.000061f, 0.000854f, 0.001526f, 0.001862f,
0.001923f, 0.001831f, 0.00177f, 0.001862f, 0.002197f, 0.002777f, 0.00351f, 0.004242f, 0.004883f, 0.00531f,
0.005524f, 0.005615f, 0.005707f, 0.00592f, 0.006348f, 0.007019f, 0.007843f, 0.008789f, 0.009735f, 0.010559f,
0.0112f, 0.011597f, 0.01178f, 0.011749f, 0.011627f, 0.011536f, 0.011597f, 0.011902f, 0.012512f, 0.013245f,
0.014038f, 0.014679f, 0.015076f, 0.015228f, 0.015259f, 0.015228f, 0.015289f, 0.015533f, 0.015961f, 0.016479f,
0.017059f, 0.017517f, 0.017883f, 0.018066f, 0.018158f, 0.01825f, 0.018341f, 0.018555f, 0.018921f, 0.019348f,
0.019806f, 0.020233f, 0.020569f, 0.020752f, 0.020752f, 0.02066f, 0.020538f, 0.020447f, 0.020447f, 0.02063f,
0.020935f, 0.021393f, 0.021881f, 0.022369f, 0.022736f, 0.022949f, 0.02298f, 0.022858f, 0.022644f, 0.02243f,
0.022339f, 0.022461f, 0.022797f, 0.023315f, 0.023895f, 0.024414f, 0.024658f, 0.024628f, 0.024323f, 0.023865f,
0.023407f, 0.023071f, 0.022949f, 0.02298f, 0.023163f, 0.023376f, 0.02359f, 0.023712f, 0.023773f, 0.023834f,
0.023865f, 0.023956f, 0.024048f, 0.024139f, 0.024139f, 0.024109f, 0.023987f, 0.023834f, 0.023682f, 0.023621f,
0.023621f, 0.023682f, 0.023712f, 0.023621f, 0.023376f, 0.022919f, 0.0224f, 0.021942f, 0.021729f, 0.021851f,
0.022308f, 0.022949f, 0.023529f, 0.023834f, 0.023743f, 0.023224f, 0.02243f, 0.021637f, 0.021027f, 0.020721f,
0.020752f, 0.020966f, 0.02124f, 0.021423f, 0.021423f, 0.02124f, 0.021027f, 0.020813f, 0.02063f, 0.020508f,
0.020355f, 0.02005f, 0.019501f, 0.018829f, 0.018066f, 0.017517f, 0.017242f, 0.017395f, 0.017853f, 0.018433f,
0.018829f, 0.018921f, 0.018555f, 0.017822f, 0.016846f, 0.0159f, 0.015137f, 0.014679f, 0.014618f, 0.014801f,
0.015137f, 0.015442f, 0.015625f, 0.015594f, 0.01535f, 0.014893f, 0.014343f, 0.013672f, 0.013031f, 0.012451f,
0.011963f, 0.011627f, 0.011475f, 0.011475f, 0.011566f, 0.011688f, 0.011719f, 0.011566f, 0.01123f, 0.010742f,
0.010193f, 0.009705f, 0.009369f, 0.009247f, 0.009247f, 0.009308f, 0.009277f, 0.009064f, 0.008636f, 0.008057f,
0.007446f, 0.006958f, 0.006683f, 0.006714f, 0.006989f, 0.007294f, 0.007416f, 0.007233f, 0.006622f, 0.005676f,
0.0047f, 0.003876f, 0.003448f, 0.003448f, 0.003754f, 0.00412f, 0.004303f, 0.004211f, 0.003876f, 0.003418f,
0.003021f, 0.002777f, 0.002655f, 0.002563f, 0.002441f, 0.002167f, 0.00174f, 0.001251f, 0.000793f, 0.000458f,
0.000305f, 0.000275f, 0.000305f, 0.000275f, 0.000153f, -0.000061f, -0.000275f, -0.000305f, -0.000153f, 0.000122f,
0.000366f, 0.000305f, -0.000183f, -0.001129f, -0.00235f, -0.003448f, -0.00415f, -0.004242f, -0.003784f, -0.00296f,
-0.002106f, -0.001617f, -0.001678f, -0.002289f, -0.003265f, -0.004333f, -0.005096f, -0.00531f, -0.004944f, -0.00415f,
-0.003235f, -0.002594f, -0.002411f, -0.002808f, -0.003693f, -0.004761f, -0.005798f, -0.006592f, -0.007111f, -0.007385f,
-0.007538f, -0.00766f, -0.007751f, -0.007782f, -0.007629f, -0.007202f, -0.0065f, -0.005676f, -0.004944f, -0.004578f,
-0.004761f, -0.005554f, -0.006836f, -0.00824f, -0.009491f, -0.010223f, -0.010284f, -0.009796f, -0.008972f, -0.008148f,
-0.00766f, -0.007629f, -0.008026f, -0.008698f, -0.009369f, -0.009827f, -0.009979f, -0.009796f, -0.00943f, -0.009033f,
-0.008789f, -0.008728f, -0.008911f, -0.009247f, -0.009705f, -0.010162f, -0.010529f, -0.010773f, -0.010864f, -0.010773f,
-0.010559f, -0.010223f, -0.009827f, -0.009521f, -0.009399f, -0.009583f, -0.010101f, -0.010895f, -0.01178f, -0.012451f,
-0.012665f, -0.012329f, -0.011444f, -0.010254f, -0.009064f, -0.008179f, -0.007843f, -0.008118f, -0.008881f, -0.009918f,
-0.010986f, -0.01178f, -0.012146f, -0.012054f, -0.011597f, -0.010956f, -0.010315f, -0.009766f, -0.009399f, -0.009186f,
-0.009186f, -0.009338f, -0.009674f, -0.010162f, -0.010712f, -0.011169f, -0.011383f, -0.0112f, -0.010651f, -0.009827f,
-0.009033f, -0.008484f, -0.008453f, -0.008911f, -0.009766f, -0.010773f, -0.011627f, -0.012146f, -0.012329f, -0.012146f,
-0.011749f, -0.01123f, -0.010773f, -0.010559f, -0.010559f, -0.010742f, -0.010956f, -0.011078f, -0.011108f, -0.010986f,
-0.010834f, -0.010651f, -0.010468f, -0.010284f, -0.010132f, -0.009949f, -0.009766f, -0.009644f, -0.009552f, -0.009521f,
-0.009521f, -0.009491f, -0.009338f, -0.009125f, -0.00882f, -0.008514f, -0.008301f, -0.008209f, -0.00827f, -0.008423f,
-0.008575f, -0.008606f, -0.008423f, -0.008026f, -0.007538f, -0.00705f, -0.006775f, -0.006714f, -0.006927f, -0.007233f,
-0.007507f, -0.007629f, -0.007446f, -0.00708f, -0.006592f, -0.006165f, -0.005859f, -0.005768f, -0.005859f, -0.006012f,
-0.006165f, -0.006226f, -0.006165f, -0.005981f,
};

//R5.00 DlxCl
const float TIR5[1024] = {
0.0f, 0.0f, 0.0f, 0.0f, -0.012795f, -0.053942f, -0.110119f, -0.158075f, -0.191941f, -0.218046f,
-0.243484f, -0.264504f, -0.261616f, -0.205163f, -0.069721f, 0.149333f, 0.425543f, 0.703582f, 0.914702f, 1.0f,
0.932081f, 0.725934f, 0.434217f, 0.129056f, -0.121828f, -0.275066f, -0.320515f, -0.277323f, -0.180864f, -0.067336f,
0.037459f, 0.121813f, 0.185026f, 0.231103f, 0.263214f, 0.281395f, 0.283667f, 0.268875f, 0.239198f, 0.200878f,
0.162823f, 0.133806f, 0.119525f, 0.120689f, 0.132948f, 0.148665f, 0.159669f, 0.159904f, 0.147022f, 0.122564f,
0.091081f, 0.058668f, 0.031454f, 0.014362f, 0.010331f, 0.020024f, 0.041887f, 0.072432f, 0.10679f, 0.13952f,
0.165568f, 0.181178f, 0.184533f, 0.175935f, 0.15761f, 0.13317f, 0.106823f, 0.082528f, 0.063285f, 0.050731f,
0.045072f, 0.045334f, 0.049799f, 0.056535f, 0.06387f, 0.070692f, 0.076528f, 0.081383f, 0.085461f, 0.088896f,
0.091597f, 0.093273f, 0.093557f, 0.092149f, 0.088994f, 0.084398f, 0.079039f, 0.073817f, 0.069587f, 0.066869f,
0.065659f, 0.065475f, 0.065606f, 0.065421f, 0.064677f, 0.063634f, 0.062966f, 0.063472f, 0.065623f, 0.069246f,
0.073486f, 0.077072f, 0.078841f, 0.078192f, 0.075278f, 0.070862f, 0.065909f, 0.061185f, 0.057065f, 0.053523f,
0.050338f, 0.04733f, 0.044483f, 0.041946f, 0.039943f, 0.038631f, 0.037998f, 0.037803f, 0.037574f, 0.036749f,
0.034818f, 0.031508f, 0.0269f, 0.021401f, 0.01565f, 0.010305f, 0.005848f, 0.002549f, 0.000536f, -0.000113f,
0.000665f, 0.002841f, 0.006156f, 0.010013f, 0.013567f, 0.015988f, 0.016731f, 0.015728f, 0.013394f, 0.010452f,
0.007628f, 0.005346f, 0.003593f, 0.002029f, 0.000269f, -0.00188f, -0.00433f, -0.006783f, -0.008944f, -0.010764f,
-0.012532f, -0.014729f, -0.017719f, -0.021532f, -0.025776f, -0.029719f, -0.032524f, -0.033543f, -0.032506f, -0.029598f,
-0.025463f, -0.021068f, -0.017422f, -0.015271f, -0.014943f, -0.016341f, -0.019073f, -0.022638f, -0.026558f, -0.03042f,
-0.033833f, -0.036426f, -0.037941f, -0.038338f, -0.037884f, -0.037108f, -0.036589f, -0.036745f, -0.037703f, -0.039319f,
-0.041339f, -0.043551f, -0.045865f, -0.048273f, -0.050768f, -0.053279f, -0.05569f, -0.057925f, -0.060031f, -0.062142f,
-0.064377f, -0.066758f, -0.069196f, -0.071537f, -0.073645f, -0.075492f, -0.077184f, -0.078877f, -0.080711f, -0.082692f,
-0.08465f, -0.08632f, -0.087493f, -0.088119f, -0.088336f, -0.088424f, -0.08867f, -0.089225f, -0.090053f, -0.090969f,
-0.091757f, -0.092327f, -0.092795f, -0.09341f, -0.094401f, -0.095832f, -0.09755f, -0.099229f, -0.100524f, -0.101219f,
-0.101281f, -0.100853f, -0.1002f, -0.09962f, -0.099379f, -0.099683f, -0.100651f, -0.102286f, -0.104508f, -0.107184f,
-0.11015f, -0.113206f, -0.11611f, -0.118564f, -0.120243f, -0.120886f, -0.12037f, -0.11877f, -0.116372f, -0.113609f,
-0.110952f, -0.108752f, -0.107125f, -0.105958f, -0.104986f, -0.103928f, -0.102677f, -0.101352f, -0.100208f, -0.099486f,
-0.099265f, -0.099377f, -0.099471f, -0.099143f, -0.098101f, -0.096303f, -0.093987f, -0.091625f, -0.0898f, -0.089029f,
-0.089551f, -0.091211f, -0.093524f, -0.095892f, -0.097826f, -0.099062f, -0.09957f, -0.099528f, -0.099237f, -0.098993f,
-0.099024f, -0.09944f, -0.100223f, -0.10124f, -0.102292f, -0.103157f, -0.103634f, -0.103577f, -0.102919f, -0.101683f,
-0.099997f, -0.098043f, -0.096001f, -0.094006f, -0.092115f, -0.090317f, -0.088567f, -0.086811f, -0.08499f, -0.083058f,
-0.081002f, -0.078865f, -0.076753f, -0.074824f, -0.073241f, -0.07213f, -0.071545f, -0.071426f, -0.071594f, -0.071774f,
-0.071693f, -0.071152f, -0.07006f, -0.068464f, -0.066516f, -0.064379f, -0.062194f, -0.060074f, -0.058091f, -0.056288f,
-0.054686f, -0.053289f, -0.052099f, -0.05109f, -0.050211f, -0.049393f, -0.048558f, -0.047636f, -0.046588f, -0.045407f,
-0.044116f, -0.042758f, -0.041377f, -0.039995f, -0.03862f, -0.037254f, -0.035889f, -0.034529f, -0.033183f, -0.031857f,
-0.030549f, -0.029258f, -0.027979f, -0.026702f, -0.025415f, -0.024114f, -0.022834f, -0.021602f, -0.020423f, -0.0193f,
-0.018221f, -0.01715f, -0.016059f, -0.014948f, -0.013835f, -0.012733f, -0.011649f, -0.010582f, -0.009525f, -0.008461f,
-0.007363f, -0.006212f, -0.005002f, -0.003736f, -0.002441f, -0.001168f, 0.000061f, 0.001242f, 0.002391f, 0.003534f,
0.004689f, 0.00586f, 0.007036f, 0.008196f, 0.009337f, 0.01047f, 0.011611f, 0.012773f, 0.013967f, 0.015204f,
0.016477f, 0.017746f, 0.018962f, 0.020097f, 0.021147f, 0.022127f, 0.023079f, 0.024022f, 0.024948f, 0.025866f,
0.026779f, 0.027664f, 0.028513f, 0.029336f, 0.030158f, 0.031014f, 0.031914f, 0.032842f, 0.033759f, 0.034624f,
0.035421f, 0.036167f, 0.036895f, 0.037637f, 0.038427f, 0.039276f, 0.04017f, 0.041078f, 0.041966f, 0.042815f,
0.043637f, 0.044458f, 0.045299f, 0.04616f, 0.047018f, 0.047826f, 0.048556f, 0.049207f, 0.049779f, 0.050294f,
0.050781f, 0.051254f, 0.051716f, 0.052164f, 0.052576f, 0.052919f, 0.05317f, 0.05332f, 0.053379f, 0.053372f,
0.053316f, 0.053224f, 0.053099f, 0.05293f, 0.052706f, 0.052421f, 0.052089f, 0.051728f, 0.051358f, 0.051014f,
0.050739f, 0.050543f, 0.050405f, 0.050296f, 0.05019f, 0.050078f, 0.049961f, 0.049842f, 0.049742f, 0.04968f,
0.049655f, 0.049659f, 0.049673f, 0.049683f, 0.049684f, 0.049686f, 0.049702f, 0.049737f, 0.049793f, 0.049874f,
0.049972f, 0.050068f, 0.050137f, 0.050159f, 0.050142f, 0.050107f, 0.050084f, 0.050102f, 0.05017f, 0.050281f,
0.050416f, 0.050549f, 0.050655f, 0.050713f, 0.050718f, 0.050689f, 0.050643f, 0.050594f, 0.050553f, 0.050525f,
0.050499f, 0.05045f, 0.050379f, 0.050307f, 0.050245f, 0.050195f, 0.050149f, 0.050089f, 0.050003f, 0.04988f,
0.049724f, 0.049548f, 0.049364f, 0.049183f, 0.049014f, 0.048852f, 0.048687f, 0.048512f, 0.048309f, 0.048061f,
0.047779f, 0.047484f, 0.047194f, 0.046917f, 0.046656f, 0.0464f, 0.046133f, 0.045847f, 0.045551f, 0.045254f,
0.044957f, 0.044661f, 0.044352f, 0.044011f, 0.043623f, 0.043182f, 0.042707f, 0.042218f, 0.041737f, 0.04129f,
0.040893f, 0.040538f, 0.040195f, 0.039826f, 0.039402f, 0.03891f, 0.038361f, 0.037794f, 0.037238f, 0.036699f,
0.036174f, 0.035654f, 0.035131f, 0.034602f, 0.034071f, 0.033537f, 0.033005f, 0.032491f, 0.031991f, 0.031487f,
0.030964f, 0.030405f, 0.029805f, 0.029191f, 0.028589f, 0.028008f, 0.027455f, 0.026939f, 0.026446f, 0.025964f,
0.025479f, 0.024981f, 0.024472f, 0.023962f, 0.023458f, 0.022967f, 0.022492f, 0.022024f, 0.021555f, 0.021075f,
0.020576f, 0.020067f, 0.019573f, 0.01911f, 0.01868f, 0.01828f, 0.017901f, 0.017526f, 0.017134f, 0.016714f,
0.016276f, 0.015835f, 0.015397f, 0.014974f, 0.014582f, 0.014218f, 0.013871f, 0.013522f, 0.013151f, 0.01276f,
0.012361f, 0.01196f, 0.011575f, 0.011222f, 0.010896f, 0.010581f, 0.010258f, 0.009914f, 0.009547f, 0.009161f,
0.008765f, 0.008387f, 0.008036f, 0.00771f, 0.00741f, 0.007116f, 0.006803f, 0.006476f, 0.006131f, 0.005766f,
0.005396f, 0.005044f, 0.004724f, 0.00443f, 0.004148f, 0.003869f, 0.003575f, 0.003265f, 0.002953f, 0.002648f,
0.00235f, 0.002058f, 0.001768f, 0.001483f, 0.001207f, 0.000935f, 0.000673f, 0.00043f, 0.0002f, -0.000032f,
-0.00028f, -0.000552f, -0.000846f, -0.001146f, -0.00144f, -0.001719f, -0.001969f, -0.002185f, -0.002377f, -0.00257f,
-0.002769f, -0.002969f, -0.003172f, -0.003375f, -0.003573f, -0.003764f, -0.003944f, -0.004122f, -0.004311f, -0.004517f,
-0.004733f, -0.004958f, -0.00518f, -0.005375f, -0.005534f, -0.005669f, -0.005792f, -0.005914f, -0.006049f, -0.006201f,
-0.006375f, -0.006559f, -0.006732f, -0.006884f, -0.00701f, -0.007122f, -0.007222f, -0.00732f, -0.007429f, -0.00755f,
-0.007679f, -0.007805f, -0.007912f, -0.007994f, -0.008057f, -0.008115f, -0.008186f, -0.008283f, -0.008403f, -0.008537f,
-0.008668f, -0.008778f, -0.008862f, -0.008922f, -0.008963f, -0.008997f, -0.009035f, -0.009088f, -0.009156f, -0.009232f,
-0.009306f, -0.009363f, -0.009401f, -0.009424f, -0.00944f, -0.009467f, -0.009517f, -0.00959f, -0.009666f, -0.009722f,
-0.009746f, -0.009754f, -0.009767f, -0.009798f, -0.00985f, -0.009916f, -0.009991f, -0.010056f, -0.01009f, -0.01009f,
-0.010072f, -0.010065f, -0.010088f, -0.010144f, -0.010221f, -0.010298f, -0.010357f, -0.010384f, -0.010377f, -0.010345f,
-0.010302f, -0.010262f, -0.010246f, -0.010271f, -0.010329f, -0.010402f, -0.010476f, -0.01054f, -0.010583f, -0.010609f,
-0.010622f, -0.010623f, -0.010616f, -0.010601f, -0.010576f, -0.010544f, -0.010524f, -0.010522f, -0.010528f, -0.010542f,
-0.01056f, -0.010574f, -0.010579f, -0.010572f, -0.010552f, -0.010519f, -0.010486f, -0.010461f, -0.010447f, -0.010443f,
-0.010447f, -0.010442f, -0.010426f, -0.010408f, -0.010389f, -0.010375f, -0.010367f, -0.010351f, -0.010328f, -0.010296f,
-0.010251f, -0.010198f, -0.010148f, -0.010102f, -0.010069f, -0.010053f, -0.010048f, -0.010049f, -0.010047f, -0.010023f,
-0.009969f, -0.009894f, -0.009806f, -0.009713f, -0.009627f, -0.009562f, -0.009522f, -0.009501f, -0.009488f, -0.009476f,
-0.009446f, -0.009397f, -0.00934f, -0.009275f, -0.009207f, -0.009155f, -0.009122f, -0.009097f, -0.009061f, -0.009008f,
-0.008937f, -0.008849f, -0.008755f, -0.008668f, -0.00859f, -0.008521f, -0.008466f, -0.008411f, -0.00834f, -0.008252f,
-0.008152f, -0.008056f, -0.007981f, -0.007936f, -0.007914f, -0.007897f, -0.007873f, -0.007834f, -0.007774f, -0.007694f,
-0.007601f, -0.007504f, -0.007415f, -0.00734f, -0.007276f, -0.007212f, -0.007145f, -0.007076f, -0.007f, -0.00692f,
-0.006854f, -0.006801f, -0.006753f, -0.006703f, -0.006647f, -0.006579f, -0.006495f, -0.006403f, -0.006319f, -0.006252f,
-0.006195f, -0.006139f, -0.006073f, -0.005998f, -0.005919f, -0.005842f, -0.005775f, -0.00572f, -0.005672f, -0.005625f,
-0.005571f, -0.005493f, -0.00539f, -0.005275f, -0.005165f, -0.005066f, -0.004989f, -0.004934f, -0.004892f, -0.00485f,
-0.004803f, -0.00475f, -0.004688f, -0.004614f, -0.004531f, -0.004442f, -0.004347f, -0.00425f, -0.00416f, -0.004079f,
-0.004008f, -0.003943f, -0.003882f, -0.003827f, -0.003776f, -0.003725f, -0.003662f, -0.003585f, -0.003513f, -0.00345f,
-0.003387f, -0.003325f, -0.003254f, -0.003171f, -0.003085f, -0.002995f, -0.002894f, -0.002784f, -0.002685f, -0.002605f,
-0.002539f, -0.002491f, -0.002456f, -0.002434f, -0.002419f, -0.002399f, -0.00236f, -0.002287f, -0.00218f, -0.002063f,
-0.00196f, -0.001877f, -0.001816f, -0.001773f, -0.001734f, -0.001681f, -0.001603f, -0.001506f, -0.001405f, -0.001315f,
-0.001247f, -0.001206f, -0.001186f, -0.001177f, -0.001164f, -0.001133f, -0.001079f, -0.001002f, -0.00091f, -0.000823f,
-0.000754f, -0.0007f, -0.000655f, -0.00061f, -0.000553f, -0.000484f, -0.00042f, -0.000373f, -0.000338f, -0.00031f,
-0.000285f, -0.000253f, -0.000204f, -0.000141f, -0.000065f, 0.000015f, 0.00009f, 0.000148f, 0.000179f, 0.000186f,
0.000185f, 0.000191f, 0.00021f, 0.000242f, 0.000284f, 0.00033f, 0.000381f, 0.000441f, 0.000504f, 0.000567f,
0.000627f, 0.000679f, 0.000723f, 0.000753f, 0.000766f, 0.00077f, 0.000775f, 0.000788f, 0.000814f, 0.000852f,
0.000895f, 0.000932f, 0.000956f, 0.000973f, 0.000997f, 0.001028f, 0.001055f, 0.001073f, 0.001083f, 0.001093f,
0.001115f, 0.00115f, 0.001195f, 0.001238f, 0.001273f, 0.001301f, 0.001314f, 0.001314f, 0.001316f, 0.00133f,
0.001355f, 0.001387f, 0.001421f, 0.001452f, 0.00147f, 0.001478f, 0.001483f, 0.001482f, 0.001479f, 0.00148f,
0.001482f, 0.001489f, 0.001501f, 0.001511f, 0.001519f, 0.001534f, 0.001559f, 0.001593f, 0.001629f, 0.001661f,
0.001683f, 0.001693f, 0.00169f, 0.00167f, 0.001639f, 0.00161f, 0.001587f, 0.00157f, 0.001563f, 0.001562f,
0.001575f, 0.001601f, 0.001633f, 0.001666f, 0.00169f, 0.001697f, 0.001688f, 0.001663f, 0.001624f, 0.001577f,
0.001539f, 0.00152f, 0.001516f, 0.001525f, 0.001546f, 0.001569f, 0.001587f, 0.001589f, 0.00157f, 0.001536f,
0.001499f, 0.001477f, 0.001478f, 0.001494f, 0.001501f, 0.001491f, 0.001464f, 0.001419f, 0.001371f, 0.001335f,
0.001314f, 0.001309f, 0.001315f, 0.001327f, 0.001338f, 0.001336f, 0.001315f, 0.001278f, 0.001237f, 0.001203f,
0.001181f, 0.001165f, 0.001155f, 0.001149f,
};

//R4.00 Matches
const float TIR6[1024]= {
0.003052f, 0.008575f, 0.011566f, 0.014252f, 0.01593f, 0.016602f, 0.016632f, 0.016541f, 0.016663f, 0.01709f,
0.017975f, 0.019073f, 0.020172f, 0.021088f, 0.021881f, 0.022522f, 0.022766f, 0.022308f, 0.021332f, 0.020081f,
0.018677f, 0.017029f, 0.01532f, 0.013977f, 0.013092f, 0.013f, 0.013336f, 0.014343f, 0.016113f, 0.018372f,
0.020752f, 0.023041f, 0.025024f, 0.026642f, 0.027679f, 0.028107f, 0.028168f, 0.027924f, 0.027466f, 0.026764f,
0.026001f, 0.025177f, 0.024078f, 0.02301f, 0.022217f, 0.02182f, 0.020966f, 0.019531f, 0.017639f, 0.016388f,
0.016357f, 0.018066f, 0.021698f, 0.026794f, 0.032349f, 0.037048f, 0.040924f, 0.04425f, 0.046143f, 0.045227f,
0.040924f, 0.035522f, 0.031036f, 0.028229f, 0.026489f, 0.026093f, 0.027252f, 0.029388f, 0.031738f, 0.034515f,
0.038544f, 0.043793f, 0.048187f, 0.050323f, 0.052155f, 0.056122f, 0.060852f, 0.059387f, 0.043152f, 0.011414f,
-0.018311f, -0.010681f, 0.072144f, 0.246216f, 0.491058f, 0.749878f, 0.944214f, 0.999268f, 0.869659f, 0.561707f,
0.139038f, -0.302368f, -0.66568f, -0.875824f, -0.902863f, -0.765228f, -0.522736f, -0.255066f, -0.032532f, 0.103058f,
0.143066f, 0.105774f, 0.029633f, -0.042419f, -0.081482f, -0.083344f, -0.065277f, -0.049164f, -0.05014f, -0.071655f,
-0.108856f, -0.149078f, -0.177185f, -0.184753f, -0.175354f, -0.160278f, -0.148529f, -0.143921f, -0.144806f, -0.148499f,
-0.151306f, -0.150055f, -0.14447f, -0.138092f, -0.134888f, -0.135101f, -0.136658f, -0.136841f, -0.13446f, -0.128448f,
-0.117706f, -0.102997f, -0.086975f, -0.074097f, -0.067352f, -0.068939f, -0.078766f, -0.094727f, -0.11145f, -0.122986f,
-0.12561f, -0.118958f, -0.10611f, -0.090912f, -0.077545f, -0.068787f, -0.064941f, -0.063446f, -0.06131f, -0.05719f,
-0.052277f, -0.049377f, -0.051361f, -0.060333f, -0.076874f, -0.098846f, -0.121277f, -0.138092f, -0.145721f, -0.143494f,
-0.134094f, -0.121582f, -0.110229f, -0.103027f, -0.100189f, -0.099213f, -0.096619f, -0.09021f, -0.080841f, -0.070557f,
-0.062286f, -0.058136f, -0.05899f, -0.063904f, -0.070007f, -0.074524f, -0.076477f, -0.076813f, -0.077087f, -0.078552f,
-0.08194f, -0.087006f, -0.091888f, -0.093658f, -0.09082f, -0.083496f, -0.073425f, -0.061646f, -0.050018f, -0.04007f,
-0.033386f, -0.028778f, -0.024658f, -0.020569f, -0.017059f, -0.014008f, -0.010773f, -0.007874f, -0.006073f, -0.005035f,
-0.003021f, 0.00061f, 0.004608f, 0.008606f, 0.012421f, 0.0159f, 0.017731f, 0.018127f, 0.018494f, 0.020508f,
0.023804f, 0.027161f, 0.029755f, 0.030762f, 0.0289f, 0.023865f, 0.017029f, 0.010559f, 0.005707f, 0.002014f,
-0.000458f, -0.001831f, -0.001953f, -0.000854f, 0.002808f, 0.010712f, 0.022919f, 0.03772f, 0.052521f, 0.06488f,
0.07251f, 0.073364f, 0.066956f, 0.05484f, 0.039948f, 0.025421f, 0.013977f, 0.007721f, 0.00769f, 0.012573f,
0.020203f, 0.027954f, 0.034393f, 0.038666f, 0.041016f, 0.042084f, 0.04248f, 0.042023f, 0.040222f, 0.036987f,
0.032837f, 0.029236f, 0.027527f, 0.029175f, 0.035187f, 0.045227f, 0.057312f, 0.068298f, 0.075134f, 0.076355f,
0.072327f, 0.064941f, 0.057556f, 0.053711f, 0.055756f, 0.06366f, 0.075775f, 0.089447f, 0.101807f, 0.110687f,
0.115448f, 0.11676f, 0.116272f, 0.115295f, 0.114014f, 0.112f, 0.108521f, 0.103638f, 0.097839f, 0.092194f,
0.088165f, 0.087158f, 0.0896f, 0.094025f, 0.098511f, 0.1008f, 0.098907f, 0.092468f, 0.082581f, 0.072174f,
0.064514f, 0.061737f, 0.06424f, 0.070648f, 0.078125f, 0.083252f, 0.08371f, 0.079163f, 0.070892f, 0.06189f,
0.054657f, 0.050598f, 0.0495f, 0.050079f, 0.050781f, 0.050446f, 0.049103f, 0.047668f, 0.047028f, 0.048187f,
0.051208f, 0.056122f, 0.061737f, 0.066589f, 0.069f, 0.068207f, 0.064575f, 0.05954f, 0.05481f, 0.05191f,
0.0513f, 0.052795f, 0.055176f, 0.057739f, 0.059875f, 0.061249f, 0.062042f, 0.062164f, 0.06189f, 0.061218f,
0.060272f, 0.05896f, 0.057312f, 0.055603f, 0.054138f, 0.053192f, 0.053223f, 0.054474f, 0.056763f, 0.059448f,
0.062134f, 0.064362f, 0.065582f, 0.065491f, 0.063843f, 0.061127f, 0.057922f, 0.054779f, 0.052002f, 0.049866f,
0.048462f, 0.047821f, 0.047668f, 0.047638f, 0.047058f, 0.045624f, 0.042786f, 0.038971f, 0.034668f, 0.030731f,
0.027771f, 0.026276f, 0.026031f, 0.026428f, 0.026611f, 0.025696f, 0.023224f, 0.019531f, 0.015472f, 0.011871f,
0.009247f, 0.008148f, 0.008362f, 0.00946f, 0.010345f, 0.011169f, 0.011536f, 0.011475f, 0.011322f, 0.011322f,
0.011627f, 0.011902f, 0.011688f, 0.010559f, 0.008423f, 0.005737f, 0.003204f, 0.001556f, 0.001556f, 0.00354f,
0.006866f, 0.010864f, 0.014191f, 0.016022f, 0.015839f, 0.013733f, 0.010071f, 0.00589f, 0.001984f, -0.000793f,
-0.00238f, -0.002533f, -0.001648f, -0.000122f, 0.00177f, 0.00354f, 0.004852f, 0.005646f, 0.005737f, 0.005219f,
0.00412f, 0.002594f, 0.000458f, -0.002136f, -0.004944f, -0.00769f, -0.009796f, -0.0112f, -0.011597f, -0.010895f,
-0.009399f, -0.007507f, -0.005798f, -0.004639f, -0.004425f, -0.00531f, -0.007202f, -0.009888f, -0.012726f, -0.015472f,
-0.017578f, -0.018921f, -0.019592f, -0.019867f, -0.02005f, -0.020233f, -0.020203f, -0.019989f, -0.01947f, -0.018707f,
-0.017731f, -0.016785f, -0.016357f, -0.016632f, -0.017609f, -0.019073f, -0.020752f, -0.022034f, -0.022858f, -0.022888f,
-0.022156f, -0.020874f, -0.019348f, -0.018066f, -0.017395f, -0.017487f, -0.018097f, -0.018921f, -0.019623f, -0.019928f,
-0.019714f, -0.018951f, -0.017914f, -0.016815f, -0.016022f, -0.015289f, -0.014618f, -0.014008f, -0.013275f, -0.012848f,
-0.012726f, -0.012878f, -0.013763f, -0.01532f, -0.017395f, -0.01944f, -0.020935f, -0.021576f, -0.02124f, -0.02002f,
-0.01825f, -0.016754f, -0.015991f, -0.016449f, -0.017975f, -0.020294f, -0.022919f, -0.025177f, -0.026917f, -0.027802f,
-0.028015f, -0.027771f, -0.027191f, -0.026398f, -0.025482f, -0.024414f, -0.023163f, -0.021698f, -0.020538f, -0.019745f,
-0.019775f, -0.020599f, -0.021912f, -0.023743f, -0.025604f, -0.02713f, -0.027985f, -0.028229f, -0.02774f, -0.026947f,
-0.02597f, -0.025116f, -0.024536f, -0.024414f, -0.024536f, -0.024902f, -0.02533f, -0.025513f, -0.025574f, -0.025238f,
-0.024689f, -0.024017f, -0.02356f, -0.023285f, -0.023499f, -0.024078f, -0.024933f, -0.025635f, -0.026123f, -0.026062f,
-0.025665f, -0.025024f, -0.024231f, -0.023651f, -0.023468f, -0.023529f, -0.023865f, -0.024017f, -0.024292f, -0.024384f,
-0.024506f, -0.024597f, -0.024811f, -0.024994f, -0.025269f, -0.025085f, -0.024628f, -0.023712f, -0.022705f, -0.021667f,
-0.020935f, -0.020752f, -0.021088f, -0.021759f, -0.022369f, -0.022888f, -0.023102f, -0.022827f, -0.022308f, -0.021698f,
-0.021179f, -0.020844f, -0.02063f, -0.020599f, -0.020508f, -0.020447f, -0.020203f, -0.020172f, -0.020355f, -0.020752f,
-0.021484f, -0.022369f, -0.023102f, -0.023376f, -0.023071f, -0.022064f, -0.020599f, -0.018921f, -0.017578f, -0.016663f,
-0.016449f, -0.016815f, -0.01767f, -0.018616f, -0.019409f, -0.019836f, -0.019714f, -0.019165f, -0.018372f, -0.017334f,
-0.016479f, -0.015961f, -0.015686f, -0.015839f, -0.016174f, -0.016754f, -0.017212f, -0.017578f, -0.017792f, -0.01767f,
-0.017426f, -0.016785f, -0.016022f, -0.015106f, -0.014191f, -0.013275f, -0.012634f, -0.012177f, -0.012207f, -0.012604f,
-0.013245f, -0.013977f, -0.014648f, -0.015015f, -0.015076f, -0.014771f, -0.014221f, -0.013733f, -0.013245f, -0.013f,
-0.012848f, -0.012573f, -0.012299f, -0.01181f, -0.01123f, -0.010651f, -0.010315f, -0.010315f, -0.010529f, -0.010864f,
-0.011017f, -0.011108f, -0.010803f, -0.010345f, -0.009796f, -0.00943f, -0.009369f, -0.00943f, -0.009644f, -0.009857f,
-0.009918f, -0.009705f, -0.009277f, -0.008728f, -0.008209f, -0.007751f, -0.007416f, -0.00705f, -0.006775f, -0.00647f,
-0.006317f, -0.006104f, -0.006134f, -0.006348f, -0.006653f, -0.00705f, -0.007202f, -0.007324f, -0.007172f, -0.006866f,
-0.00647f, -0.005951f, -0.005615f, -0.005249f, -0.005066f, -0.005005f, -0.005096f, -0.005188f, -0.005371f, -0.005463f,
-0.005463f, -0.00531f, -0.005005f, -0.004486f, -0.003937f, -0.003479f, -0.003143f, -0.00293f, -0.003082f, -0.003265f,
-0.003723f, -0.003998f, -0.004242f, -0.004242f, -0.00412f, -0.003937f, -0.003723f, -0.003479f, -0.00354f, -0.003662f,
-0.003815f, -0.004059f, -0.004211f, -0.00412f, -0.003906f, -0.003418f, -0.002838f, -0.002045f, -0.001434f, -0.000885f,
-0.000702f, -0.000824f, -0.00119f, -0.001709f, -0.002136f, -0.002289f, -0.002289f, -0.002045f, -0.00174f, -0.001343f,
-0.001221f, -0.001068f, -0.001129f, -0.00116f, -0.00116f, -0.001129f, -0.001007f, -0.000885f, -0.000641f, -0.000519f,
-0.000519f, -0.000488f, -0.000519f, -0.000458f, -0.000519f, -0.000397f, -0.000305f, -0.000031f, 0.000061f, 0.000427f,
0.000519f, 0.000732f, 0.000671f, 0.000641f, 0.000458f, 0.000305f, 0.000061f, 0.000092f, 0.000031f, 0.000214f,
0.000458f, 0.000763f, 0.001007f, 0.001282f, 0.001373f, 0.001373f, 0.001221f, 0.001099f, 0.000977f, 0.000916f,
0.001129f, 0.001526f, 0.002045f, 0.002625f, 0.002869f, 0.003113f, 0.002869f, 0.002686f, 0.002258f, 0.001831f,
0.001495f, 0.001282f, 0.00119f, 0.00119f, 0.001434f, 0.001617f, 0.001953f, 0.002258f, 0.002502f, 0.002716f,
0.002838f, 0.002808f, 0.002747f, 0.002655f, 0.002533f, 0.002594f, 0.002747f, 0.003143f, 0.003571f, 0.003998f,
0.004211f, 0.004272f, 0.003815f, 0.003174f, 0.002411f, 0.00177f, 0.001556f, 0.00174f, 0.002472f, 0.003418f,
0.004333f, 0.005005f, 0.00528f, 0.005157f, 0.004669f, 0.00415f, 0.003723f, 0.00354f, 0.003571f, 0.003784f,
0.004089f, 0.004333f, 0.004608f, 0.004761f, 0.005035f, 0.00531f, 0.005585f, 0.005798f, 0.005798f, 0.005646f,
0.005066f, 0.004456f, 0.003784f, 0.003357f, 0.003387f, 0.003693f, 0.004272f, 0.005066f, 0.005737f, 0.006195f,
0.006317f, 0.006134f, 0.005707f, 0.005249f, 0.004669f, 0.004395f, 0.004242f, 0.004395f, 0.0047f, 0.005127f,
0.005676f, 0.006073f, 0.006409f, 0.006439f, 0.006226f, 0.00589f, 0.00531f, 0.004913f, 0.004517f, 0.004333f,
0.004364f, 0.004639f, 0.004913f, 0.00531f, 0.005585f, 0.005676f, 0.005646f, 0.005463f, 0.005188f, 0.005096f,
0.005035f, 0.005127f, 0.005341f, 0.005493f, 0.005646f, 0.005737f, 0.005554f, 0.005432f, 0.005157f, 0.005066f,
0.005035f, 0.005219f, 0.005402f, 0.00589f, 0.006012f, 0.006012f, 0.005707f, 0.005219f, 0.004761f, 0.004486f,
0.004486f, 0.004761f, 0.005035f, 0.005188f, 0.005127f, 0.004913f, 0.0047f, 0.004608f, 0.004761f, 0.005188f,
0.005615f, 0.00592f, 0.005951f, 0.005676f, 0.005096f, 0.004578f, 0.004181f, 0.003937f, 0.003998f, 0.004333f,
0.004486f, 0.004639f, 0.004608f, 0.004425f, 0.004395f, 0.004669f, 0.005188f, 0.00592f, 0.006622f, 0.006989f,
0.006836f, 0.006165f, 0.005096f, 0.004181f, 0.003448f, 0.003265f, 0.00354f, 0.004089f, 0.004791f, 0.005341f,
0.005493f, 0.005249f, 0.004883f, 0.004303f, 0.003998f, 0.004089f, 0.004425f, 0.005157f, 0.00589f, 0.006592f,
0.007019f, 0.00705f, 0.006775f, 0.006287f, 0.005737f, 0.005005f, 0.004456f, 0.003845f, 0.003235f, 0.002686f,
0.002289f, 0.002258f, 0.002594f, 0.003326f, 0.004456f, 0.005676f, 0.006805f, 0.007568f, 0.007721f, 0.007202f,
0.006226f, 0.004883f, 0.00351f, 0.002655f, 0.002258f, 0.002625f, 0.003143f, 0.003967f, 0.004456f, 0.004761f,
0.004578f, 0.004181f, 0.003632f, 0.003357f, 0.003296f, 0.003418f, 0.003754f, 0.004181f, 0.004425f, 0.004639f,
0.004456f, 0.004364f, 0.003967f, 0.003601f, 0.003235f, 0.002899f, 0.002716f, 0.002655f, 0.002747f, 0.003143f,
0.00354f, 0.004059f, 0.004333f, 0.004395f, 0.003937f, 0.003052f, 0.002014f, 0.001007f, 0.000397f, 0.000366f,
0.001038f, 0.002197f, 0.003601f, 0.004852f, 0.005707f, 0.00589f, 0.005493f, 0.004639f, 0.003479f, 0.002563f,
0.001892f, 0.001556f, 0.001648f, 0.002014f, 0.002502f, 0.003082f, 0.003601f, 0.004028f, 0.004303f, 0.004364f,
0.00412f, 0.003662f, 0.003021f, 0.002411f, 0.001923f, 0.001953f, 0.002502f, 0.003143f, 0.004059f, 0.004639f,
0.004883f, 0.004517f, 0.003784f, 0.002991f, 0.002319f, 0.002106f, 0.000488f, 0.000458f, 0.000458f, 0.000458f,
0.000458f, 0.000458f, 0.000458f, 0.000458f,
};

//R4.00 Dr Zzzzs
const float TIR7[1024] = {
-0.010681f, 0.072144f, 0.246216f, 0.491058f, 0.749878f, 0.944214f, 0.999268f, 0.869659f, 0.561707f, 0.139038f,
-0.302368f, -0.66568f, -0.875824f, -0.902863f, -0.765228f, -0.522736f, -0.255066f, -0.032532f, 0.103058f, 0.143066f,
0.105774f, 0.029633f, -0.042419f, -0.081482f, -0.083344f, -0.065277f, -0.049164f, -0.05014f, -0.071655f, -0.108856f,
-0.149078f, -0.177185f, -0.184753f, -0.175354f, -0.160278f, -0.148529f, -0.143921f, -0.144806f, -0.148499f, -0.151306f,
-0.150055f, -0.14447f, -0.138092f, -0.134888f, -0.135101f, -0.136658f, -0.136841f, -0.13446f, -0.128448f, -0.117706f,
-0.102997f, -0.086975f, -0.074097f, -0.067352f, -0.068939f, -0.078766f, -0.094727f, -0.11145f, -0.122986f, -0.12561f,
-0.118958f, -0.10611f, -0.090912f, -0.077545f, -0.068787f, -0.064941f, -0.063446f, -0.06131f, -0.05719f, -0.052277f,
-0.049377f, -0.051361f, -0.060333f, -0.076874f, -0.098846f, -0.121277f, -0.138092f, -0.145721f, -0.143494f, -0.134094f,
-0.121582f, -0.110229f, -0.103027f, -0.100189f, -0.099213f, -0.096619f, -0.09021f, -0.080841f, -0.070557f, -0.062286f,
-0.058136f, -0.05899f, -0.063904f, -0.070007f, -0.074524f, -0.076477f, -0.076813f, -0.077087f, -0.078552f, -0.08194f,
-0.087006f, -0.091888f, -0.093658f, -0.09082f, -0.083496f, -0.073425f, -0.061646f, -0.050018f, -0.04007f, -0.033386f,
-0.028778f, -0.024658f, -0.020569f, -0.017059f, -0.014008f, -0.010773f, -0.007874f, -0.006073f, -0.005035f, -0.003021f,
0.00061f, 0.004608f, 0.008606f, 0.012421f, 0.0159f, 0.017731f, 0.018127f, 0.018494f, 0.020508f, 0.023804f,
0.027161f, 0.029755f, 0.030762f, 0.0289f, 0.023865f, 0.017029f, 0.010559f, 0.005707f, 0.002014f, -0.000458f,
-0.001831f, -0.001953f, -0.000854f, 0.002808f, 0.010712f, 0.022919f, 0.03772f, 0.052521f, 0.06488f, 0.07251f,
0.073364f, 0.066956f, 0.05484f, 0.039948f, 0.025421f, 0.013977f, 0.007721f, 0.00769f, 0.012573f, 0.020203f,
0.027954f, 0.034393f, 0.038666f, 0.041016f, 0.042084f, 0.04248f, 0.042023f, 0.040222f, 0.036987f, 0.032837f,
0.029236f, 0.027527f, 0.029175f, 0.035187f, 0.045227f, 0.057312f, 0.068298f, 0.075134f, 0.076355f, 0.072327f,
0.064941f, 0.057556f, 0.053711f, 0.055756f, 0.06366f, 0.075775f, 0.089447f, 0.101807f, 0.110687f, 0.115448f,
0.11676f, 0.116272f, 0.115295f, 0.114014f, 0.112f, 0.108521f, 0.103638f, 0.097839f, 0.092194f, 0.088165f,
0.087158f, 0.0896f, 0.094025f, 0.098511f, 0.1008f, 0.098907f, 0.092468f, 0.082581f, 0.072174f, 0.064514f,
0.061737f, 0.06424f, 0.070648f, 0.078125f, 0.083252f, 0.08371f, 0.079163f, 0.070892f, 0.06189f, 0.054657f,
0.050598f, 0.0495f, 0.050079f, 0.050781f, 0.050446f, 0.049103f, 0.047668f, 0.047028f, 0.048187f, 0.051208f,
0.056122f, 0.061737f, 0.066589f, 0.069f, 0.068207f, 0.064575f, 0.05954f, 0.05481f, 0.05191f, 0.0513f,
0.052795f, 0.055176f, 0.057739f, 0.059875f, 0.061249f, 0.062042f, 0.062164f, 0.06189f, 0.061218f, 0.060272f,
0.05896f, 0.057312f, 0.055603f, 0.054138f, 0.053192f, 0.053223f, 0.054474f, 0.056763f, 0.059448f, 0.062134f,
0.064362f, 0.065582f, 0.065491f, 0.063843f, 0.061127f, 0.057922f, 0.054779f, 0.052002f, 0.049866f, 0.048462f,
0.047821f, 0.047668f, 0.047638f, 0.047058f, 0.045624f, 0.042786f, 0.038971f, 0.034668f, 0.030731f, 0.027771f,
0.026276f, 0.026031f, 0.026428f, 0.026611f, 0.025696f, 0.023224f, 0.019531f, 0.015472f, 0.011871f, 0.009247f,
0.008148f, 0.008362f, 0.00946f, 0.010345f, 0.011169f, 0.011536f, 0.011475f, 0.011322f, 0.011322f, 0.011627f,
0.011902f, 0.011688f, 0.010559f, 0.008423f, 0.005737f, 0.003204f, 0.001556f, 0.001556f, 0.00354f, 0.006866f,
0.010864f, 0.014191f, 0.016022f, 0.015839f, 0.013733f, 0.010071f, 0.00589f, 0.001984f, -0.000793f, -0.00238f,
-0.002533f, -0.001648f, -0.000122f, 0.00177f, 0.00354f, 0.004852f, 0.005646f, 0.005737f, 0.005219f, 0.00412f,
0.002594f, 0.000458f, -0.002136f, -0.004944f, -0.00769f, -0.009796f, -0.0112f, -0.011597f, -0.010895f, -0.009399f,
-0.007507f, -0.005798f, -0.004639f, -0.004425f, -0.00531f, -0.007202f, -0.009888f, -0.012726f, -0.015472f, -0.017578f,
-0.018921f, -0.019592f, -0.019867f, -0.02005f, -0.020233f, -0.020203f, -0.019989f, -0.01947f, -0.018707f, -0.017731f,
-0.016785f, -0.016357f, -0.016632f, -0.017609f, -0.019073f, -0.020752f, -0.022034f, -0.022858f, -0.022888f, -0.022156f,
-0.020874f, -0.019348f, -0.018066f, -0.017395f, -0.017487f, -0.018097f, -0.018921f, -0.019623f, -0.019928f, -0.019714f,
-0.018951f, -0.017914f, -0.016815f, -0.016022f, -0.015289f, -0.014618f, -0.014008f, -0.013275f, -0.012848f, -0.012726f,
-0.012878f, -0.013763f, -0.01532f, -0.017395f, -0.01944f, -0.020935f, -0.021576f, -0.02124f, -0.02002f, -0.01825f,
-0.016754f, -0.015991f, -0.016449f, -0.017975f, -0.020294f, -0.022919f, -0.025177f, -0.026917f, -0.027802f, -0.028015f,
-0.027771f, -0.027191f, -0.026398f, -0.025482f, -0.024414f, -0.023163f, -0.021698f, -0.020538f, -0.019745f, -0.019775f,
-0.020599f, -0.021912f, -0.023743f, -0.025604f, -0.02713f, -0.027985f, -0.028229f, -0.02774f, -0.026947f, -0.02597f,
-0.025116f, -0.024536f, -0.024414f, -0.024536f, -0.024902f, -0.02533f, -0.025513f, -0.025574f, -0.025238f, -0.024689f,
-0.024017f, -0.02356f, -0.023285f, -0.023499f, -0.024078f, -0.024933f, -0.025635f, -0.026123f, -0.026062f, -0.025665f,
-0.025024f, -0.024231f, -0.023651f, -0.023468f, -0.023529f, -0.023865f, -0.024017f, -0.024292f, -0.024384f, -0.024506f,
-0.024597f, -0.024811f, -0.024994f, -0.025269f, -0.025085f, -0.024628f, -0.023712f, -0.022705f, -0.021667f, -0.020935f,
-0.020752f, -0.021088f, -0.021759f, -0.022369f, -0.022888f, -0.023102f, -0.022827f, -0.022308f, -0.021698f, -0.021179f,
-0.020844f, -0.02063f, -0.020599f, -0.020508f, -0.020447f, -0.020203f, -0.020172f, -0.020355f, -0.020752f, -0.021484f,
-0.022369f, -0.023102f, -0.023376f, -0.023071f, -0.022064f, -0.020599f, -0.018921f, -0.017578f, -0.016663f, -0.016449f,
-0.016815f, -0.01767f, -0.018616f, -0.019409f, -0.019836f, -0.019714f, -0.019165f, -0.018372f, -0.017334f, -0.016479f,
-0.015961f, -0.015686f, -0.015839f, -0.016174f, -0.016754f, -0.017212f, -0.017578f, -0.017792f, -0.01767f, -0.017426f,
-0.016785f, -0.016022f, -0.015106f, -0.014191f, -0.013275f, -0.012634f, -0.012177f, -0.012207f, -0.012604f, -0.013245f,
-0.013977f, -0.014648f, -0.015015f, -0.015076f, -0.014771f, -0.014221f, -0.013733f, -0.013245f, -0.013f, -0.012848f,
-0.012573f, -0.012299f, -0.01181f, -0.01123f, -0.010651f, -0.010315f, -0.010315f, -0.010529f, -0.010864f, -0.011017f,
-0.011108f, -0.010803f, -0.010345f, -0.009796f, -0.00943f, -0.009369f, -0.00943f, -0.009644f, -0.009857f, -0.009918f,
-0.009705f, -0.009277f, -0.008728f, -0.008209f, -0.007751f, -0.007416f, -0.00705f, -0.006775f, -0.00647f, -0.006317f,
-0.006104f, -0.006134f, -0.006348f, -0.006653f, -0.00705f, -0.007202f, -0.007324f, -0.007172f, -0.006866f, -0.00647f,
-0.005951f, -0.005615f, -0.005249f, -0.005066f, -0.005005f, -0.005096f, -0.005188f, -0.005371f, -0.005463f, -0.005463f,
-0.00531f, -0.005005f, -0.004486f, -0.003937f, -0.003479f, -0.003143f, -0.00293f, -0.003082f, -0.003265f, -0.003723f,
-0.003998f, -0.004242f, -0.004242f, -0.00412f, -0.003937f, -0.003723f, -0.003479f, -0.00354f, -0.003662f, -0.003815f,
-0.004059f, -0.004211f, -0.00412f, -0.003906f, -0.003418f, -0.002838f, -0.002045f, -0.001434f, -0.000885f, -0.000702f,
-0.000824f, -0.00119f, -0.001709f, -0.002136f, -0.002289f, -0.002289f, -0.002045f, -0.00174f, -0.001343f, -0.001221f,
-0.001068f, -0.001129f, -0.00116f, -0.00116f, -0.001129f, -0.001007f, -0.000885f, -0.000641f, -0.000519f, -0.000519f,
-0.000488f, -0.000519f, -0.000458f, -0.000519f, -0.000397f, -0.000305f, -0.000031f, 0.000061f, 0.000427f, 0.000519f,
0.000732f, 0.000671f, 0.000641f, 0.000458f, 0.000305f, 0.000061f, 0.000092f, 0.000031f, 0.000214f, 0.000458f,
0.000763f, 0.001007f, 0.001282f, 0.001373f, 0.001373f, 0.001221f, 0.001099f, 0.000977f, 0.000916f, 0.001129f,
0.001526f, 0.002045f, 0.002625f, 0.002869f, 0.003113f, 0.002869f, 0.002686f, 0.002258f, 0.001831f, 0.001495f,
0.001282f, 0.00119f, 0.00119f, 0.001434f, 0.001617f, 0.001953f, 0.002258f, 0.002502f, 0.002716f, 0.002838f,
0.002808f, 0.002747f, 0.002655f, 0.002533f, 0.002594f, 0.002747f, 0.003143f, 0.003571f, 0.003998f, 0.004211f,
0.004272f, 0.003815f, 0.003174f, 0.002411f, 0.00177f, 0.001556f, 0.00174f, 0.002472f, 0.003418f, 0.004333f,
0.005005f, 0.00528f, 0.005157f, 0.004669f, 0.00415f, 0.003723f, 0.00354f, 0.003571f, 0.003784f, 0.004089f,
0.004333f, 0.004608f, 0.004761f, 0.005035f, 0.00531f, 0.005585f, 0.005798f, 0.005798f, 0.005646f, 0.005066f,
0.004456f, 0.003784f, 0.003357f, 0.003387f, 0.003693f, 0.004272f, 0.005066f, 0.005737f, 0.006195f, 0.006317f,
0.006134f, 0.005707f, 0.005249f, 0.004669f, 0.004395f, 0.004242f, 0.004395f, 0.0047f, 0.005127f, 0.005676f,
0.006073f, 0.006409f, 0.006439f, 0.006226f, 0.00589f, 0.00531f, 0.004913f, 0.004517f, 0.004333f, 0.004364f,
0.004639f, 0.004913f, 0.00531f, 0.005585f, 0.005676f, 0.005646f, 0.005463f, 0.005188f, 0.005096f, 0.005035f,
0.005127f, 0.005341f, 0.005493f, 0.005646f, 0.005737f, 0.005554f, 0.005432f, 0.005157f, 0.005066f, 0.005035f,
0.005219f, 0.005402f, 0.00589f, 0.006012f, 0.006012f, 0.005707f, 0.005219f, 0.004761f, 0.004486f, 0.004486f,
0.004761f, 0.005035f, 0.005188f, 0.005127f, 0.004913f, 0.0047f, 0.004608f, 0.004761f, 0.005188f, 0.005615f,
0.00592f, 0.005951f, 0.005676f, 0.005096f, 0.004578f, 0.004181f, 0.003937f, 0.003998f, 0.004333f, 0.004486f,
0.004639f, 0.004608f, 0.004425f, 0.004395f, 0.004669f, 0.005188f, 0.00592f, 0.006622f, 0.006989f, 0.006836f,
0.006165f, 0.005096f, 0.004181f, 0.003448f, 0.003265f, 0.00354f, 0.004089f, 0.004791f, 0.005341f, 0.005493f,
0.005249f, 0.004883f, 0.004303f, 0.003998f, 0.004089f, 0.004425f, 0.005157f, 0.00589f, 0.006592f, 0.007019f,
0.00705f, 0.006775f, 0.006287f, 0.005737f, 0.005005f, 0.004456f, 0.003845f, 0.003235f, 0.002686f, 0.002289f,
0.002258f, 0.002594f, 0.003326f, 0.004456f, 0.005676f, 0.006805f, 0.007568f, 0.007721f, 0.007202f, 0.006226f,
0.004883f, 0.00351f, 0.002655f, 0.002258f, 0.002625f, 0.003143f, 0.003967f, 0.004456f, 0.004761f, 0.004578f,
0.004181f, 0.003632f, 0.003357f, 0.003296f, 0.003418f, 0.003754f, 0.004181f, 0.004425f, 0.004639f, 0.004456f,
0.004364f, 0.003967f, 0.003601f, 0.003235f, 0.002899f, 0.002716f, 0.002655f, 0.002747f, 0.003143f, 0.00354f,
0.004059f, 0.004333f, 0.004395f, 0.003937f, 0.003052f, 0.002014f, 0.001007f, 0.000397f, 0.000366f, 0.001038f,
0.002197f, 0.003601f, 0.004852f, 0.005707f, 0.00589f, 0.005493f, 0.004639f, 0.003479f, 0.002563f, 0.001892f,
0.001556f, 0.001648f, 0.002014f, 0.002502f, 0.003082f, 0.003601f, 0.004028f, 0.004303f, 0.004364f, 0.00412f,
0.003662f, 0.003021f, 0.002411f, 0.001923f, 0.001953f, 0.002502f, 0.003143f, 0.004059f, 0.004639f, 0.004883f,
0.004517f, 0.003784f, 0.002991f, 0.002319f, 0.002106f, 0.000488f, 0.000458f, 0.000458f, 0.000458f, 0.000458f,
0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f,
0.000458f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f,
0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000397f, 0.000397f,
0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f,
0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f,
0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f,
0.000366f, 0.000366f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f,
0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f,
0.000305f, 0.000305f, 0.000305f, 0.000305f,
};


//R4.00 DumbO
const float TIR8[1024] = {
-0.010681f, 0.072144f, 0.246216f, 0.491058f, 0.749878f, 0.944214f, 0.999268f, 0.869659f, 0.561707f, 0.139038f,
-0.302368f, -0.66568f, -0.875824f, -0.902863f, -0.765228f, -0.522736f, -0.255066f, -0.032532f, 0.103058f, 0.143066f,
0.105774f, 0.029633f, -0.042419f, -0.081482f, -0.083344f, -0.065277f, -0.049164f, -0.05014f, -0.071655f, -0.108856f,
-0.149078f, -0.177185f, -0.184753f, -0.175354f, -0.160278f, -0.148529f, -0.143921f, -0.144806f, -0.148499f, -0.151306f,
-0.150055f, -0.14447f, -0.138092f, -0.134888f, -0.135101f, -0.136658f, -0.136841f, -0.13446f, -0.128448f, -0.117706f,
-0.102997f, -0.086975f, -0.074097f, -0.067352f, -0.068939f, -0.078766f, -0.094727f, -0.11145f, -0.122986f, -0.12561f,
-0.118958f, -0.10611f, -0.090912f, -0.077545f, -0.068787f, -0.064941f, -0.063446f, -0.06131f, -0.05719f, -0.052277f,
-0.049377f, -0.051361f, -0.060333f, -0.076874f, -0.098846f, -0.121277f, -0.138092f, -0.145721f, -0.143494f, -0.134094f,
-0.121582f, -0.110229f, -0.103027f, -0.100189f, -0.099213f, -0.096619f, -0.09021f, -0.080841f, -0.070557f, -0.062286f,
-0.058136f, -0.05899f, -0.063904f, -0.070007f, -0.074524f, -0.076477f, -0.076813f, -0.077087f, -0.078552f, -0.08194f,
-0.087006f, -0.091888f, -0.093658f, -0.09082f, -0.083496f, -0.073425f, -0.061646f, -0.050018f, -0.04007f, -0.033386f,
-0.028778f, -0.024658f, -0.020569f, -0.017059f, -0.014008f, -0.010773f, -0.007874f, -0.006073f, -0.005035f, -0.003021f,
0.00061f, 0.004608f, 0.008606f, 0.012421f, 0.0159f, 0.017731f, 0.018127f, 0.018494f, 0.020508f, 0.023804f,
0.027161f, 0.029755f, 0.030762f, 0.0289f, 0.023865f, 0.017029f, 0.010559f, 0.005707f, 0.002014f, -0.000458f,
-0.001831f, -0.001953f, -0.000854f, 0.002808f, 0.010712f, 0.022919f, 0.03772f, 0.052521f, 0.06488f, 0.07251f,
0.073364f, 0.066956f, 0.05484f, 0.039948f, 0.025421f, 0.013977f, 0.007721f, 0.00769f, 0.012573f, 0.020203f,
0.027954f, 0.034393f, 0.038666f, 0.041016f, 0.042084f, 0.04248f, 0.042023f, 0.040222f, 0.036987f, 0.032837f,
0.029236f, 0.027527f, 0.029175f, 0.035187f, 0.045227f, 0.057312f, 0.068298f, 0.075134f, 0.076355f, 0.072327f,
0.064941f, 0.057556f, 0.053711f, 0.055756f, 0.06366f, 0.075775f, 0.089447f, 0.101807f, 0.110687f, 0.115448f,
0.11676f, 0.116272f, 0.115295f, 0.114014f, 0.112f, 0.108521f, 0.103638f, 0.097839f, 0.092194f, 0.088165f,
0.087158f, 0.0896f, 0.094025f, 0.098511f, 0.1008f, 0.098907f, 0.092468f, 0.082581f, 0.072174f, 0.064514f,
0.061737f, 0.06424f, 0.070648f, 0.078125f, 0.083252f, 0.08371f, 0.079163f, 0.070892f, 0.06189f, 0.054657f,
0.050598f, 0.0495f, 0.050079f, 0.050781f, 0.050446f, 0.049103f, 0.047668f, 0.047028f, 0.048187f, 0.051208f,
0.056122f, 0.061737f, 0.066589f, 0.069f, 0.068207f, 0.064575f, 0.05954f, 0.05481f, 0.05191f, 0.0513f,
0.052795f, 0.055176f, 0.057739f, 0.059875f, 0.061249f, 0.062042f, 0.062164f, 0.06189f, 0.061218f, 0.060272f,
0.05896f, 0.057312f, 0.055603f, 0.054138f, 0.053192f, 0.053223f, 0.054474f, 0.056763f, 0.059448f, 0.062134f,
0.064362f, 0.065582f, 0.065491f, 0.063843f, 0.061127f, 0.057922f, 0.054779f, 0.052002f, 0.049866f, 0.048462f,
0.047821f, 0.047668f, 0.047638f, 0.047058f, 0.045624f, 0.042786f, 0.038971f, 0.034668f, 0.030731f, 0.027771f,
0.026276f, 0.026031f, 0.026428f, 0.026611f, 0.025696f, 0.023224f, 0.019531f, 0.015472f, 0.011871f, 0.009247f,
0.008148f, 0.008362f, 0.00946f, 0.010345f, 0.011169f, 0.011536f, 0.011475f, 0.011322f, 0.011322f, 0.011627f,
0.011902f, 0.011688f, 0.010559f, 0.008423f, 0.005737f, 0.003204f, 0.001556f, 0.001556f, 0.00354f, 0.006866f,
0.010864f, 0.014191f, 0.016022f, 0.015839f, 0.013733f, 0.010071f, 0.00589f, 0.001984f, -0.000793f, -0.00238f,
-0.002533f, -0.001648f, -0.000122f, 0.00177f, 0.00354f, 0.004852f, 0.005646f, 0.005737f, 0.005219f, 0.00412f,
0.002594f, 0.000458f, -0.002136f, -0.004944f, -0.00769f, -0.009796f, -0.0112f, -0.011597f, -0.010895f, -0.009399f,
-0.007507f, -0.005798f, -0.004639f, -0.004425f, -0.00531f, -0.007202f, -0.009888f, -0.012726f, -0.015472f, -0.017578f,
-0.018921f, -0.019592f, -0.019867f, -0.02005f, -0.020233f, -0.020203f, -0.019989f, -0.01947f, -0.018707f, -0.017731f,
-0.016785f, -0.016357f, -0.016632f, -0.017609f, -0.019073f, -0.020752f, -0.022034f, -0.022858f, -0.022888f, -0.022156f,
-0.020874f, -0.019348f, -0.018066f, -0.017395f, -0.017487f, -0.018097f, -0.018921f, -0.019623f, -0.019928f, -0.019714f,
-0.018951f, -0.017914f, -0.016815f, -0.016022f, -0.015289f, -0.014618f, -0.014008f, -0.013275f, -0.012848f, -0.012726f,
-0.012878f, -0.013763f, -0.01532f, -0.017395f, -0.01944f, -0.020935f, -0.021576f, -0.02124f, -0.02002f, -0.01825f,
-0.016754f, -0.015991f, -0.016449f, -0.017975f, -0.020294f, -0.022919f, -0.025177f, -0.026917f, -0.027802f, -0.028015f,
-0.027771f, -0.027191f, -0.026398f, -0.025482f, -0.024414f, -0.023163f, -0.021698f, -0.020538f, -0.019745f, -0.019775f,
-0.020599f, -0.021912f, -0.023743f, -0.025604f, -0.02713f, -0.027985f, -0.028229f, -0.02774f, -0.026947f, -0.02597f,
-0.025116f, -0.024536f, -0.024414f, -0.024536f, -0.024902f, -0.02533f, -0.025513f, -0.025574f, -0.025238f, -0.024689f,
-0.024017f, -0.02356f, -0.023285f, -0.023499f, -0.024078f, -0.024933f, -0.025635f, -0.026123f, -0.026062f, -0.025665f,
-0.025024f, -0.024231f, -0.023651f, -0.023468f, -0.023529f, -0.023865f, -0.024017f, -0.024292f, -0.024384f, -0.024506f,
-0.024597f, -0.024811f, -0.024994f, -0.025269f, -0.025085f, -0.024628f, -0.023712f, -0.022705f, -0.021667f, -0.020935f,
-0.020752f, -0.021088f, -0.021759f, -0.022369f, -0.022888f, -0.023102f, -0.022827f, -0.022308f, -0.021698f, -0.021179f,
-0.020844f, -0.02063f, -0.020599f, -0.020508f, -0.020447f, -0.020203f, -0.020172f, -0.020355f, -0.020752f, -0.021484f,
-0.022369f, -0.023102f, -0.023376f, -0.023071f, -0.022064f, -0.020599f, -0.018921f, -0.017578f, -0.016663f, -0.016449f,
-0.016815f, -0.01767f, -0.018616f, -0.019409f, -0.019836f, -0.019714f, -0.019165f, -0.018372f, -0.017334f, -0.016479f,
-0.015961f, -0.015686f, -0.015839f, -0.016174f, -0.016754f, -0.017212f, -0.017578f, -0.017792f, -0.01767f, -0.017426f,
-0.016785f, -0.016022f, -0.015106f, -0.014191f, -0.013275f, -0.012634f, -0.012177f, -0.012207f, -0.012604f, -0.013245f,
-0.013977f, -0.014648f, -0.015015f, -0.015076f, -0.014771f, -0.014221f, -0.013733f, -0.013245f, -0.013f, -0.012848f,
-0.012573f, -0.012299f, -0.01181f, -0.01123f, -0.010651f, -0.010315f, -0.010315f, -0.010529f, -0.010864f, -0.011017f,
-0.011108f, -0.010803f, -0.010345f, -0.009796f, -0.00943f, -0.009369f, -0.00943f, -0.009644f, -0.009857f, -0.009918f,
-0.009705f, -0.009277f, -0.008728f, -0.008209f, -0.007751f, -0.007416f, -0.00705f, -0.006775f, -0.00647f, -0.006317f,
-0.006104f, -0.006134f, -0.006348f, -0.006653f, -0.00705f, -0.007202f, -0.007324f, -0.007172f, -0.006866f, -0.00647f,
-0.005951f, -0.005615f, -0.005249f, -0.005066f, -0.005005f, -0.005096f, -0.005188f, -0.005371f, -0.005463f, -0.005463f,
-0.00531f, -0.005005f, -0.004486f, -0.003937f, -0.003479f, -0.003143f, -0.00293f, -0.003082f, -0.003265f, -0.003723f,
-0.003998f, -0.004242f, -0.004242f, -0.00412f, -0.003937f, -0.003723f, -0.003479f, -0.00354f, -0.003662f, -0.003815f,
-0.004059f, -0.004211f, -0.00412f, -0.003906f, -0.003418f, -0.002838f, -0.002045f, -0.001434f, -0.000885f, -0.000702f,
-0.000824f, -0.00119f, -0.001709f, -0.002136f, -0.002289f, -0.002289f, -0.002045f, -0.00174f, -0.001343f, -0.001221f,
-0.001068f, -0.001129f, -0.00116f, -0.00116f, -0.001129f, -0.001007f, -0.000885f, -0.000641f, -0.000519f, -0.000519f,
-0.000488f, -0.000519f, -0.000458f, -0.000519f, -0.000397f, -0.000305f, -0.000031f, 0.000061f, 0.000427f, 0.000519f,
0.000732f, 0.000671f, 0.000641f, 0.000458f, 0.000305f, 0.000061f, 0.000092f, 0.000031f, 0.000214f, 0.000458f,
0.000763f, 0.001007f, 0.001282f, 0.001373f, 0.001373f, 0.001221f, 0.001099f, 0.000977f, 0.000916f, 0.001129f,
0.001526f, 0.002045f, 0.002625f, 0.002869f, 0.003113f, 0.002869f, 0.002686f, 0.002258f, 0.001831f, 0.001495f,
0.001282f, 0.00119f, 0.00119f, 0.001434f, 0.001617f, 0.001953f, 0.002258f, 0.002502f, 0.002716f, 0.002838f,
0.002808f, 0.002747f, 0.002655f, 0.002533f, 0.002594f, 0.002747f, 0.003143f, 0.003571f, 0.003998f, 0.004211f,
0.004272f, 0.003815f, 0.003174f, 0.002411f, 0.00177f, 0.001556f, 0.00174f, 0.002472f, 0.003418f, 0.004333f,
0.005005f, 0.00528f, 0.005157f, 0.004669f, 0.00415f, 0.003723f, 0.00354f, 0.003571f, 0.003784f, 0.004089f,
0.004333f, 0.004608f, 0.004761f, 0.005035f, 0.00531f, 0.005585f, 0.005798f, 0.005798f, 0.005646f, 0.005066f,
0.004456f, 0.003784f, 0.003357f, 0.003387f, 0.003693f, 0.004272f, 0.005066f, 0.005737f, 0.006195f, 0.006317f,
0.006134f, 0.005707f, 0.005249f, 0.004669f, 0.004395f, 0.004242f, 0.004395f, 0.0047f, 0.005127f, 0.005676f,
0.006073f, 0.006409f, 0.006439f, 0.006226f, 0.00589f, 0.00531f, 0.004913f, 0.004517f, 0.004333f, 0.004364f,
0.004639f, 0.004913f, 0.00531f, 0.005585f, 0.005676f, 0.005646f, 0.005463f, 0.005188f, 0.005096f, 0.005035f,
0.005127f, 0.005341f, 0.005493f, 0.005646f, 0.005737f, 0.005554f, 0.005432f, 0.005157f, 0.005066f, 0.005035f,
0.005219f, 0.005402f, 0.00589f, 0.006012f, 0.006012f, 0.005707f, 0.005219f, 0.004761f, 0.004486f, 0.004486f,
0.004761f, 0.005035f, 0.005188f, 0.005127f, 0.004913f, 0.0047f, 0.004608f, 0.004761f, 0.005188f, 0.005615f,
0.00592f, 0.005951f, 0.005676f, 0.005096f, 0.004578f, 0.004181f, 0.003937f, 0.003998f, 0.004333f, 0.004486f,
0.004639f, 0.004608f, 0.004425f, 0.004395f, 0.004669f, 0.005188f, 0.00592f, 0.006622f, 0.006989f, 0.006836f,
0.006165f, 0.005096f, 0.004181f, 0.003448f, 0.003265f, 0.00354f, 0.004089f, 0.004791f, 0.005341f, 0.005493f,
0.005249f, 0.004883f, 0.004303f, 0.003998f, 0.004089f, 0.004425f, 0.005157f, 0.00589f, 0.006592f, 0.007019f,
0.00705f, 0.006775f, 0.006287f, 0.005737f, 0.005005f, 0.004456f, 0.003845f, 0.003235f, 0.002686f, 0.002289f,
0.002258f, 0.002594f, 0.003326f, 0.004456f, 0.005676f, 0.006805f, 0.007568f, 0.007721f, 0.007202f, 0.006226f,
0.004883f, 0.00351f, 0.002655f, 0.002258f, 0.002625f, 0.003143f, 0.003967f, 0.004456f, 0.004761f, 0.004578f,
0.004181f, 0.003632f, 0.003357f, 0.003296f, 0.003418f, 0.003754f, 0.004181f, 0.004425f, 0.004639f, 0.004456f,
0.004364f, 0.003967f, 0.003601f, 0.003235f, 0.002899f, 0.002716f, 0.002655f, 0.002747f, 0.003143f, 0.00354f,
0.004059f, 0.004333f, 0.004395f, 0.003937f, 0.003052f, 0.002014f, 0.001007f, 0.000397f, 0.000366f, 0.001038f,
0.002197f, 0.003601f, 0.004852f, 0.005707f, 0.00589f, 0.005493f, 0.004639f, 0.003479f, 0.002563f, 0.001892f,
0.001556f, 0.001648f, 0.002014f, 0.002502f, 0.003082f, 0.003601f, 0.004028f, 0.004303f, 0.004364f, 0.00412f,
0.003662f, 0.003021f, 0.002411f, 0.001923f, 0.001953f, 0.002502f, 0.003143f, 0.004059f, 0.004639f, 0.004883f,
0.004517f, 0.003784f, 0.002991f, 0.002319f, 0.002106f, 0.000488f, 0.000458f, 0.000458f, 0.000458f, 0.000458f,
0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f, 0.000458f,
0.000458f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f,
0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000427f, 0.000397f, 0.000397f,
0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000397f,
0.000397f, 0.000397f, 0.000397f, 0.000397f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f,
0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f, 0.000366f,
0.000366f, 0.000366f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f,
0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f, 0.000336f,
0.000305f, 0.000305f, 0.000305f, 0.000305f,
};

//R4.00 AC30c
const float TIR9[1024] = {
0.003052f, 0.008575f, 0.011566f, 0.014252f, 0.01593f, 0.016602f, 0.016632f, 0.016541f, 0.016663f, 0.01709f,
0.017975f, 0.019073f, 0.020172f, 0.021088f, 0.021881f, 0.022522f, 0.022766f, 0.022308f, 0.021332f, 0.020081f,
0.018677f, 0.017029f, 0.01532f, 0.013977f, 0.013092f, 0.013f, 0.013336f, 0.014343f, 0.016113f, 0.018372f,
0.020752f, 0.023041f, 0.025024f, 0.026642f, 0.027679f, 0.028107f, 0.028168f, 0.027924f, 0.027466f, 0.026764f,
0.026001f, 0.025177f, 0.024078f, 0.02301f, 0.022217f, 0.02182f, 0.020966f, 0.019531f, 0.017639f, 0.016388f,
0.016357f, 0.018066f, 0.021698f, 0.026794f, 0.032349f, 0.037048f, 0.040924f, 0.04425f, 0.046143f, 0.045227f,
0.040924f, 0.035522f, 0.031036f, 0.028229f, 0.026489f, 0.026093f, 0.027252f, 0.029388f, 0.031738f, 0.034515f,
0.038544f, 0.043793f, 0.048187f, 0.050323f, 0.052155f, 0.056122f, 0.060852f, 0.059387f, 0.043152f, 0.011414f,
-0.018311f, -0.010681f, 0.072144f, 0.246216f, 0.491058f, 0.749878f, 0.944214f, 0.999268f, 0.869659f, 0.561707f,
0.139038f, -0.302368f, -0.66568f, -0.875824f, -0.902863f, -0.765228f, -0.522736f, -0.255066f, -0.032532f, 0.103058f,
0.143066f, 0.105774f, 0.029633f, -0.042419f, -0.081482f, -0.083344f, -0.065277f, -0.049164f, -0.05014f, -0.071655f,
-0.108856f, -0.149078f, -0.177185f, -0.184753f, -0.175354f, -0.160278f, -0.148529f, -0.143921f, -0.144806f, -0.148499f,
-0.151306f, -0.150055f, -0.14447f, -0.138092f, -0.134888f, -0.135101f, -0.136658f, -0.136841f, -0.13446f, -0.128448f,
-0.117706f, -0.102997f, -0.086975f, -0.074097f, -0.067352f, -0.068939f, -0.078766f, -0.094727f, -0.11145f, -0.122986f,
-0.12561f, -0.118958f, -0.10611f, -0.090912f, -0.077545f, -0.068787f, -0.064941f, -0.063446f, -0.06131f, -0.05719f,
-0.052277f, -0.049377f, -0.051361f, -0.060333f, -0.076874f, -0.098846f, -0.121277f, -0.138092f, -0.145721f, -0.143494f,
-0.134094f, -0.121582f, -0.110229f, -0.103027f, -0.100189f, -0.099213f, -0.096619f, -0.09021f, -0.080841f, -0.070557f,
-0.062286f, -0.058136f, -0.05899f, -0.063904f, -0.070007f, -0.074524f, -0.076477f, -0.076813f, -0.077087f, -0.078552f,
-0.08194f, -0.087006f, -0.091888f, -0.093658f, -0.09082f, -0.083496f, -0.073425f, -0.061646f, -0.050018f, -0.04007f,
-0.033386f, -0.028778f, -0.024658f, -0.020569f, -0.017059f, -0.014008f, -0.010773f, -0.007874f, -0.006073f, -0.005035f,
-0.003021f, 0.00061f, 0.004608f, 0.008606f, 0.012421f, 0.0159f, 0.017731f, 0.018127f, 0.018494f, 0.020508f,
0.023804f, 0.027161f, 0.029755f, 0.030762f, 0.0289f, 0.023865f, 0.017029f, 0.010559f, 0.005707f, 0.002014f,
-0.000458f, -0.001831f, -0.001953f, -0.000854f, 0.002808f, 0.010712f, 0.022919f, 0.03772f, 0.052521f, 0.06488f,
0.07251f, 0.073364f, 0.066956f, 0.05484f, 0.039948f, 0.025421f, 0.013977f, 0.007721f, 0.00769f, 0.012573f,
0.020203f, 0.027954f, 0.034393f, 0.038666f, 0.041016f, 0.042084f, 0.04248f, 0.042023f, 0.040222f, 0.036987f,
0.032837f, 0.029236f, 0.027527f, 0.029175f, 0.035187f, 0.045227f, 0.057312f, 0.068298f, 0.075134f, 0.076355f,
0.072327f, 0.064941f, 0.057556f, 0.053711f, 0.055756f, 0.06366f, 0.075775f, 0.089447f, 0.101807f, 0.110687f,
0.115448f, 0.11676f, 0.116272f, 0.115295f, 0.114014f, 0.112f, 0.108521f, 0.103638f, 0.097839f, 0.092194f,
0.088165f, 0.087158f, 0.0896f, 0.094025f, 0.098511f, 0.1008f, 0.098907f, 0.092468f, 0.082581f, 0.072174f,
0.064514f, 0.061737f, 0.06424f, 0.070648f, 0.078125f, 0.083252f, 0.08371f, 0.079163f, 0.070892f, 0.06189f,
0.054657f, 0.050598f, 0.0495f, 0.050079f, 0.050781f, 0.050446f, 0.049103f, 0.047668f, 0.047028f, 0.048187f,
0.051208f, 0.056122f, 0.061737f, 0.066589f, 0.069f, 0.068207f, 0.064575f, 0.05954f, 0.05481f, 0.05191f,
0.0513f, 0.052795f, 0.055176f, 0.057739f, 0.059875f, 0.061249f, 0.062042f, 0.062164f, 0.06189f, 0.061218f,
0.060272f, 0.05896f, 0.057312f, 0.055603f, 0.054138f, 0.053192f, 0.053223f, 0.054474f, 0.056763f, 0.059448f,
0.062134f, 0.064362f, 0.065582f, 0.065491f, 0.063843f, 0.061127f, 0.057922f, 0.054779f, 0.052002f, 0.049866f,
0.048462f, 0.047821f, 0.047668f, 0.047638f, 0.047058f, 0.045624f, 0.042786f, 0.038971f, 0.034668f, 0.030731f,
0.027771f, 0.026276f, 0.026031f, 0.026428f, 0.026611f, 0.025696f, 0.023224f, 0.019531f, 0.015472f, 0.011871f,
0.009247f, 0.008148f, 0.008362f, 0.00946f, 0.010345f, 0.011169f, 0.011536f, 0.011475f, 0.011322f, 0.011322f,
0.011627f, 0.011902f, 0.011688f, 0.010559f, 0.008423f, 0.005737f, 0.003204f, 0.001556f, 0.001556f, 0.00354f,
0.006866f, 0.010864f, 0.014191f, 0.016022f, 0.015839f, 0.013733f, 0.010071f, 0.00589f, 0.001984f, -0.000793f,
-0.00238f, -0.002533f, -0.001648f, -0.000122f, 0.00177f, 0.00354f, 0.004852f, 0.005646f, 0.005737f, 0.005219f,
0.00412f, 0.002594f, 0.000458f, -0.002136f, -0.004944f, -0.00769f, -0.009796f, -0.0112f, -0.011597f, -0.010895f,
-0.009399f, -0.007507f, -0.005798f, -0.004639f, -0.004425f, -0.00531f, -0.007202f, -0.009888f, -0.012726f, -0.015472f,
-0.017578f, -0.018921f, -0.019592f, -0.019867f, -0.02005f, -0.020233f, -0.020203f, -0.019989f, -0.01947f, -0.018707f,
-0.017731f, -0.016785f, -0.016357f, -0.016632f, -0.017609f, -0.019073f, -0.020752f, -0.022034f, -0.022858f, -0.022888f,
-0.022156f, -0.020874f, -0.019348f, -0.018066f, -0.017395f, -0.017487f, -0.018097f, -0.018921f, -0.019623f, -0.019928f,
-0.019714f, -0.018951f, -0.017914f, -0.016815f, -0.016022f, -0.015289f, -0.014618f, -0.014008f, -0.013275f, -0.012848f,
-0.012726f, -0.012878f, -0.013763f, -0.01532f, -0.017395f, -0.01944f, -0.020935f, -0.021576f, -0.02124f, -0.02002f,
-0.01825f, -0.016754f, -0.015991f, -0.016449f, -0.017975f, -0.020294f, -0.022919f, -0.025177f, -0.026917f, -0.027802f,
-0.028015f, -0.027771f, -0.027191f, -0.026398f, -0.025482f, -0.024414f, -0.023163f, -0.021698f, -0.020538f, -0.019745f,
-0.019775f, -0.020599f, -0.021912f, -0.023743f, -0.025604f, -0.02713f, -0.027985f, -0.028229f, -0.02774f, -0.026947f,
-0.02597f, -0.025116f, -0.024536f, -0.024414f, -0.024536f, -0.024902f, -0.02533f, -0.025513f, -0.025574f, -0.025238f,
-0.024689f, -0.024017f, -0.02356f, -0.023285f, -0.023499f, -0.024078f, -0.024933f, -0.025635f, -0.026123f, -0.026062f,
-0.025665f, -0.025024f, -0.024231f, -0.023651f, -0.023468f, -0.023529f, -0.023865f, -0.024017f, -0.024292f, -0.024384f,
-0.024506f, -0.024597f, -0.024811f, -0.024994f, -0.025269f, -0.025085f, -0.024628f, -0.023712f, -0.022705f, -0.021667f,
-0.020935f, -0.020752f, -0.021088f, -0.021759f, -0.022369f, -0.022888f, -0.023102f, -0.022827f, -0.022308f, -0.021698f,
-0.021179f, -0.020844f, -0.02063f, -0.020599f, -0.020508f, -0.020447f, -0.020203f, -0.020172f, -0.020355f, -0.020752f,
-0.021484f, -0.022369f, -0.023102f, -0.023376f, -0.023071f, -0.022064f, -0.020599f, -0.018921f, -0.017578f, -0.016663f,
-0.016449f, -0.016815f, -0.01767f, -0.018616f, -0.019409f, -0.019836f, -0.019714f, -0.019165f, -0.018372f, -0.017334f,
-0.016479f, -0.015961f, -0.015686f, -0.015839f, -0.016174f, -0.016754f, -0.017212f, -0.017578f, -0.017792f, -0.01767f,
-0.017426f, -0.016785f, -0.016022f, -0.015106f, -0.014191f, -0.013275f, -0.012634f, -0.012177f, -0.012207f, -0.012604f,
-0.013245f, -0.013977f, -0.014648f, -0.015015f, -0.015076f, -0.014771f, -0.014221f, -0.013733f, -0.013245f, -0.013f,
-0.012848f, -0.012573f, -0.012299f, -0.01181f, -0.01123f, -0.010651f, -0.010315f, -0.010315f, -0.010529f, -0.010864f,
-0.011017f, -0.011108f, -0.010803f, -0.010345f, -0.009796f, -0.00943f, -0.009369f, -0.00943f, -0.009644f, -0.009857f,
-0.009918f, -0.009705f, -0.009277f, -0.008728f, -0.008209f, -0.007751f, -0.007416f, -0.00705f, -0.006775f, -0.00647f,
-0.006317f, -0.006104f, -0.006134f, -0.006348f, -0.006653f, -0.00705f, -0.007202f, -0.007324f, -0.007172f, -0.006866f,
-0.00647f, -0.005951f, -0.005615f, -0.005249f, -0.005066f, -0.005005f, -0.005096f, -0.005188f, -0.005371f, -0.005463f,
-0.005463f, -0.00531f, -0.005005f, -0.004486f, -0.003937f, -0.003479f, -0.003143f, -0.00293f, -0.003082f, -0.003265f,
-0.003723f, -0.003998f, -0.004242f, -0.004242f, -0.00412f, -0.003937f, -0.003723f, -0.003479f, -0.00354f, -0.003662f,
-0.003815f, -0.004059f, -0.004211f, -0.00412f, -0.003906f, -0.003418f, -0.002838f, -0.002045f, -0.001434f, -0.000885f,
-0.000702f, -0.000824f, -0.00119f, -0.001709f, -0.002136f, -0.002289f, -0.002289f, -0.002045f, -0.00174f, -0.001343f,
-0.001221f, -0.001068f, -0.001129f, -0.00116f, -0.00116f, -0.001129f, -0.001007f, -0.000885f, -0.000641f, -0.000519f,
-0.000519f, -0.000488f, -0.000519f, -0.000458f, -0.000519f, -0.000397f, -0.000305f, -0.000031f, 0.000061f, 0.000427f,
0.000519f, 0.000732f, 0.000671f, 0.000641f, 0.000458f, 0.000305f, 0.000061f, 0.000092f, 0.000031f, 0.000214f,
0.000458f, 0.000763f, 0.001007f, 0.001282f, 0.001373f, 0.001373f, 0.001221f, 0.001099f, 0.000977f, 0.000916f,
0.001129f, 0.001526f, 0.002045f, 0.002625f, 0.002869f, 0.003113f, 0.002869f, 0.002686f, 0.002258f, 0.001831f,
0.001495f, 0.001282f, 0.00119f, 0.00119f, 0.001434f, 0.001617f, 0.001953f, 0.002258f, 0.002502f, 0.002716f,
0.002838f, 0.002808f, 0.002747f, 0.002655f, 0.002533f, 0.002594f, 0.002747f, 0.003143f, 0.003571f, 0.003998f,
0.004211f, 0.004272f, 0.003815f, 0.003174f, 0.002411f, 0.00177f, 0.001556f, 0.00174f, 0.002472f, 0.003418f,
0.004333f, 0.005005f, 0.00528f, 0.005157f, 0.004669f, 0.00415f, 0.003723f, 0.00354f, 0.003571f, 0.003784f,
0.004089f, 0.004333f, 0.004608f, 0.004761f, 0.005035f, 0.00531f, 0.005585f, 0.005798f, 0.005798f, 0.005646f,
0.005066f, 0.004456f, 0.003784f, 0.003357f, 0.003387f, 0.003693f, 0.004272f, 0.005066f, 0.005737f, 0.006195f,
0.006317f, 0.006134f, 0.005707f, 0.005249f, 0.004669f, 0.004395f, 0.004242f, 0.004395f, 0.0047f, 0.005127f,
0.005676f, 0.006073f, 0.006409f, 0.006439f, 0.006226f, 0.00589f, 0.00531f, 0.004913f, 0.004517f, 0.004333f,
0.004364f, 0.004639f, 0.004913f, 0.00531f, 0.005585f, 0.005676f, 0.005646f, 0.005463f, 0.005188f, 0.005096f,
0.005035f, 0.005127f, 0.005341f, 0.005493f, 0.005646f, 0.005737f, 0.005554f, 0.005432f, 0.005157f, 0.005066f,
0.005035f, 0.005219f, 0.005402f, 0.00589f, 0.006012f, 0.006012f, 0.005707f, 0.005219f, 0.004761f, 0.004486f,
0.004486f, 0.004761f, 0.005035f, 0.005188f, 0.005127f, 0.004913f, 0.0047f, 0.004608f, 0.004761f, 0.005188f,
0.005615f, 0.00592f, 0.005951f, 0.005676f, 0.005096f, 0.004578f, 0.004181f, 0.003937f, 0.003998f, 0.004333f,
0.004486f, 0.004639f, 0.004608f, 0.004425f, 0.004395f, 0.004669f, 0.005188f, 0.00592f, 0.006622f, 0.006989f,
0.006836f, 0.006165f, 0.005096f, 0.004181f, 0.003448f, 0.003265f, 0.00354f, 0.004089f, 0.004791f, 0.005341f,
0.005493f, 0.005249f, 0.004883f, 0.004303f, 0.003998f, 0.004089f, 0.004425f, 0.005157f, 0.00589f, 0.006592f,
0.007019f, 0.00705f, 0.006775f, 0.006287f, 0.005737f, 0.005005f, 0.004456f, 0.003845f, 0.003235f, 0.002686f,
0.002289f, 0.002258f, 0.002594f, 0.003326f, 0.004456f, 0.005676f, 0.006805f, 0.007568f, 0.007721f, 0.007202f,
0.006226f, 0.004883f, 0.00351f, 0.002655f, 0.002258f, 0.002625f, 0.003143f, 0.003967f, 0.004456f, 0.004761f,
0.004578f, 0.004181f, 0.003632f, 0.003357f, 0.003296f, 0.003418f, 0.003754f, 0.004181f, 0.004425f, 0.004639f,
0.004456f, 0.004364f, 0.003967f, 0.003601f, 0.003235f, 0.002899f, 0.002716f, 0.002655f, 0.002747f, 0.003143f,
0.00354f, 0.004059f, 0.004333f, 0.004395f, 0.003937f, 0.003052f, 0.002014f, 0.001007f, 0.000397f, 0.000366f,
0.001038f, 0.002197f, 0.003601f, 0.004852f, 0.005707f, 0.00589f, 0.005493f, 0.004639f, 0.003479f, 0.002563f,
0.001892f, 0.001556f, 0.001648f, 0.002014f, 0.002502f, 0.003082f, 0.003601f, 0.004028f, 0.004303f, 0.004364f,
0.00412f, 0.003662f, 0.003021f, 0.002411f, 0.001923f, 0.001953f, 0.002502f, 0.003143f, 0.004059f, 0.004639f,
0.004883f, 0.004517f, 0.003784f, 0.002991f, 0.002319f, 0.002106f, 0.000488f, 0.000458f, 0.000458f, 0.000458f,
0.000458f, 0.000458f, 0.000458f, 0.000458f,
};

//R4.00 SupaLead
const float TIR10[1024] = {
0.0f, 0.058547f, 0.059725f, 0.069959f, 0.107538f, 0.196488f, 0.386192f, 0.673216f, 0.935665f, 0.997102f,
0.746812f, 0.229384f, -0.361077f, -0.810127f, -1.0f, -0.933505f, -0.706725f, -0.407001f, -0.11848f, 0.081238f,
0.152098f, 0.106708f, 0.035694f, -0.004039f, -0.006842f, -0.010548f, -0.037331f, -0.063245f, -0.087497f, -0.106093f,
-0.132761f, -0.149973f, -0.149314f, -0.149819f, -0.164921f, -0.202821f, -0.228829f, -0.241554f, -0.242902f, -0.245274f,
-0.243653f, -0.221133f, -0.198023f, -0.181055f, -0.183962f, -0.180451f, -0.166346f, -0.150473f, -0.13587f, -0.126713f,
-0.10544f, -0.094069f, -0.09761f, -0.12224f, -0.149696f, -0.166154f, -0.183275f, -0.193994f, -0.202378f, -0.192273f,
-0.177773f, -0.167892f, -0.159096f, -0.145702f, -0.118682f, -0.096664f, -0.080463f, -0.071829f, -0.06371f, -0.061322f,
-0.071536f, -0.083924f, -0.090086f, -0.084824f, -0.081669f, -0.081968f, -0.081162f, -0.074317f, -0.06601f, -0.063953f,
-0.061636f, -0.053252f, -0.04047f, -0.034364f, -0.035311f, -0.03567f, -0.03346f, -0.036152f, -0.046637f, -0.055132f,
-0.053412f, -0.046401f, -0.043242f, -0.042932f, -0.039295f, -0.033626f, -0.036648f, -0.048089f, -0.057198f, -0.056514f,
-0.055376f, -0.062854f, -0.070601f, -0.071907f, -0.069693f, -0.07585f, -0.082753f, -0.075007f, -0.052349f, -0.030273f,
-0.01847f, -0.003386f, 0.01337f, 0.017289f, 0.004468f, -0.004227f, 0.00517f, 0.016684f, 0.017851f, 0.017515f,
0.029433f, 0.042443f, 0.041663f, 0.037477f, 0.046094f, 0.059576f, 0.060021f, 0.050165f, 0.047671f, 0.052914f,
0.050882f, 0.04419f, 0.047009f, 0.059936f, 0.065562f, 0.060601f, 0.060399f, 0.068173f, 0.071255f, 0.062724f,
0.054959f, 0.056649f, 0.058916f, 0.05707f, 0.057496f, 0.066697f, 0.077471f, 0.078869f, 0.076622f, 0.076813f,
0.081623f, 0.085282f, 0.088005f, 0.095906f, 0.102863f, 0.105529f, 0.09983f, 0.095781f, 0.096568f, 0.098159f,
0.099581f, 0.098049f, 0.099136f, 0.095606f, 0.088141f, 0.078359f, 0.070411f, 0.066076f, 0.060552f, 0.059358f,
0.060997f, 0.067752f, 0.071508f, 0.071115f, 0.068702f, 0.064157f, 0.059509f, 0.052786f, 0.051144f, 0.053567f,
0.058782f, 0.062686f, 0.065488f, 0.070272f, 0.07425f, 0.077044f, 0.07692f, 0.078622f, 0.08191f, 0.0858f,
0.090022f, 0.095518f, 0.103457f, 0.10953f, 0.111325f, 0.108898f, 0.106424f, 0.106565f, 0.10857f, 0.11127f,
0.11477f, 0.118979f, 0.122f, 0.121361f, 0.116806f, 0.110644f, 0.10482f, 0.099758f, 0.095799f, 0.093648f,
0.093342f, 0.093652f, 0.09389f, 0.095855f, 0.100449f, 0.105458f, 0.10801f, 0.108102f, 0.108369f, 0.108445f,
0.105605f, 0.098244f, 0.089878f, 0.083597f, 0.079765f, 0.077595f, 0.077719f, 0.081385f, 0.086103f, 0.08966f,
0.091127f, 0.092295f, 0.091955f, 0.088844f, 0.083891f, 0.078562f, 0.074223f, 0.067348f, 0.05885f, 0.050257f,
0.044251f, 0.040835f, 0.039911f, 0.043898f, 0.050593f, 0.057036f, 0.057783f, 0.054118f, 0.048393f, 0.042266f,
0.036352f, 0.031358f, 0.029709f, 0.028762f, 0.027922f, 0.025453f, 0.024382f, 0.02504f, 0.024855f, 0.023748f,
0.020863f, 0.018955f, 0.015912f, 0.012399f, 0.009943f, 0.010343f, 0.014158f, 0.017925f, 0.022035f, 0.025649f,
0.028511f, 0.028867f, 0.026498f, 0.023725f, 0.021231f, 0.019346f, 0.017163f, 0.016492f, 0.01756f, 0.018496f,
0.017857f, 0.015534f, 0.013278f, 0.010784f, 0.007638f, 0.004499f, 0.0016f, -0.000914f, -0.004399f, -0.007897f,
-0.009986f, -0.010311f, -0.009526f, -0.008948f, -0.008159f, -0.007487f, -0.007574f, -0.009111f, -0.011381f, -0.013242f,
-0.014601f, -0.015681f, -0.016533f, -0.016625f, -0.016562f, -0.016993f, -0.018175f, -0.019309f, -0.019836f, -0.020238f,
-0.020576f, -0.021079f, -0.021145f, -0.021806f, -0.022642f, -0.023497f, -0.023772f, -0.023399f, -0.023607f, -0.023786f,
-0.024238f, -0.024537f, -0.025282f, -0.026204f, -0.026809f, -0.027338f, -0.027812f, -0.028993f, -0.029502f, -0.029827f,
-0.029969f, -0.030194f, -0.030162f, -0.029352f, -0.028813f, -0.028597f, -0.028525f, -0.027762f, -0.026752f, -0.025994f,
-0.025427f, -0.024877f, -0.024174f, -0.024078f, -0.023855f, -0.023364f, -0.022368f, -0.021615f, -0.021279f, -0.02101f,
-0.020935f, -0.020986f, -0.021438f, -0.021491f, -0.021262f, -0.020671f, -0.020546f, -0.020622f, -0.020838f, -0.021338f,
-0.021805f, -0.022336f, -0.022248f, -0.02244f, -0.022593f, -0.023279f, -0.02395f, -0.024585f, -0.025211f, -0.025406f,
-0.025392f, -0.024824f, -0.024647f, -0.024728f, -0.025102f, -0.025269f, -0.024946f, -0.024806f, -0.024544f, -0.024666f,
-0.024453f, -0.024457f, -0.024333f, -0.024079f, -0.023316f, -0.022267f, -0.021691f, -0.021486f, -0.021682f, -0.021718f,
-0.021943f, -0.021979f, -0.021759f, -0.021294f, -0.02078f, -0.020888f, -0.0211f, -0.021172f, -0.020941f, -0.020655f,
-0.020395f, -0.02002f, -0.01967f, -0.019523f, -0.019795f, -0.019966f, -0.019422f, -0.018535f, -0.017739f, -0.017138f,
-0.016829f, -0.016572f, -0.016536f, -0.016408f, -0.016269f, -0.015776f, -0.015349f, -0.015233f, -0.015067f, -0.015058f,
-0.014795f, -0.014816f, -0.014712f, -0.014744f, -0.014682f, -0.01457f, -0.014614f, -0.014437f, -0.014481f, -0.014243f,
-0.01444f, -0.014553f, -0.014887f, -0.015097f, -0.015155f, -0.015283f, -0.015156f, -0.015161f, -0.015055f, -0.015129f,
-0.015075f, -0.015163f, -0.015303f, -0.015193f, -0.015239f, -0.015262f, -0.015437f, -0.015398f, -0.015429f, -0.01555f,
-0.015769f, -0.015871f, -0.015713f, -0.01576f, -0.015807f, -0.015805f, -0.015582f, -0.015558f, -0.015788f, -0.015922f,
-0.015677f, -0.015345f, -0.015232f, -0.015203f, -0.014982f, -0.014833f, -0.014908f, -0.015327f, -0.015409f, -0.015192f,
-0.015087f, -0.015257f, -0.015293f, -0.015088f, -0.014734f, -0.014908f, -0.014952f, -0.014761f, -0.014372f, -0.014284f,
-0.014336f, -0.014201f, -0.013881f, -0.013834f, -0.014185f, -0.014364f, -0.014254f, -0.014179f, -0.014299f, -0.014338f,
-0.014109f, -0.013804f, -0.013756f, -0.014019f, -0.013862f, -0.013515f, -0.013337f, -0.013345f, -0.01335f, -0.013162f,
-0.013005f, -0.013139f, -0.013278f, -0.013244f, -0.013065f, -0.01305f, -0.013224f, -0.013135f, -0.0129f, -0.012803f,
-0.01287f, -0.013073f, -0.012943f, -0.012768f, -0.012642f, -0.012582f, -0.012415f, -0.012134f, -0.012038f, -0.012258f,
-0.012396f, -0.012371f, -0.012345f, -0.012402f, -0.012496f, -0.012421f, -0.012202f, -0.012071f, -0.012093f, -0.01202f,
-0.011787f, -0.011659f, -0.011594f, -0.011642f, -0.011562f, -0.011349f, -0.011269f, -0.011499f, -0.011709f, -0.01165f,
-0.011572f, -0.011583f, -0.011548f, -0.011343f, -0.011104f, -0.011079f, -0.011207f, -0.011142f, -0.010894f, -0.010698f,
-0.010696f, -0.010709f, -0.010506f, -0.010318f, -0.010454f, -0.010532f, -0.010565f, -0.010445f, -0.010469f, -0.010638f,
-0.010541f, -0.010273f, -0.010041f, -0.009986f, -0.010092f, -0.010157f, -0.009917f, -0.009849f, -0.009778f, -0.009599f,
-0.009256f, -0.009141f, -0.009247f, -0.009378f, -0.009278f, -0.009246f, -0.009291f, -0.009386f, -0.009355f, -0.009171f,
-0.009154f, -0.00914f, -0.00907f, -0.008882f, -0.008636f, -0.008551f, -0.008392f, -0.008217f, -0.007974f, -0.007962f,
-0.00814f, -0.008321f, -0.008346f, -0.008312f, -0.008382f, -0.008228f, -0.008054f, -0.007766f, -0.007768f, -0.007802f,
-0.007726f, -0.007673f, -0.007426f, -0.007364f, -0.007125f, -0.007117f, -0.006897f, -0.006949f, -0.006977f, -0.007028f,
-0.007051f, -0.007014f, -0.007175f, -0.007044f, -0.006972f, -0.006663f, -0.006683f, -0.006622f, -0.006631f, -0.00649f,
-0.006453f, -0.006368f, -0.006118f, -0.005991f, -0.005645f, -0.005848f, -0.005804f, -0.005981f, -0.005944f, -0.005896f,
-0.005888f, -0.005858f, -0.005861f, -0.005687f, -0.005804f, -0.005693f, -0.005636f, -0.005404f, -0.005331f, -0.005189f,
-0.004933f, -0.004807f, -0.004654f, -0.004815f, -0.004886f, -0.005093f, -0.005072f, -0.005176f, -0.005082f, -0.004896f,
-0.004788f, -0.004537f, -0.004595f, -0.004465f, -0.004574f, -0.004381f, -0.004311f, -0.004246f, -0.004099f, -0.004052f,
-0.00389f, -0.004085f, -0.003977f, -0.004059f, -0.00399f, -0.004013f, -0.00403f, -0.003984f, -0.003919f, -0.003729f,
-0.003722f, -0.003684f, -0.003807f, -0.003681f, -0.003548f, -0.003404f, -0.003211f, -0.003f, -0.002895f, -0.003058f,
-0.003146f, -0.003205f, -0.003164f, -0.003172f, -0.003181f, -0.003082f, -0.003041f, -0.002926f, -0.00299f, -0.002971f,
-0.002913f, -0.002804f, -0.002694f, -0.002646f, -0.002324f, -0.002292f, -0.002072f, -0.002215f, -0.002327f, -0.00249f,
-0.002551f, -0.002565f, -0.002631f, -0.002433f, -0.002341f, -0.002153f, -0.002189f, -0.001995f, -0.001871f, -0.001773f,
-0.00172f, -0.001781f, -0.00165f, -0.001735f, -0.001649f, -0.001807f, -0.001708f, -0.001672f, -0.001706f, -0.001747f,
-0.001752f, -0.001583f, -0.001555f, -0.001452f, -0.001543f, -0.001467f, -0.001431f, -0.001369f, -0.001181f, -0.001146f,
-0.000753f, -0.000856f, -0.000748f, -0.000953f, -0.000994f, -0.001061f, -0.001095f, -0.00111f, -0.001201f, -0.001066f,
-0.001018f, -0.000977f, -0.000934f, -0.000855f, -0.000693f, -0.000658f, -0.000522f, -0.000405f, -0.00018f, -0.000139f,
-0.000161f, -0.000276f, -0.000309f, -0.000428f, -0.000602f, -0.000642f, -0.00057f, -0.000495f, -0.000356f, -0.000411f,
-0.000225f, -0.000203f, -0.000072f, -0.000074f, 0.000083f, 0.000196f, 0.000283f, 0.000268f, 0.000181f, 0.000159f,
0.000139f, 0.00012f, 0.000018f, 0.000005f, 0.000134f, 0.000221f, 0.000343f, 0.000188f, 0.000342f, 0.000257f,
0.00027f, 0.000183f, 0.000331f, 0.000663f, 0.000722f, 0.000891f, 0.000779f, 0.000954f, 0.000752f, 0.000661f,
0.000457f, 0.000369f, 0.000462f, 0.000442f, 0.00059f, 0.00048f, 0.000824f, 0.000837f, 0.001001f, 0.000933f,
0.000944f, 0.001198f, 0.001141f, 0.001317f, 0.001124f, 0.001272f, 0.001117f, 0.000986f, 0.000834f, 0.000814f,
0.001073f, 0.001059f, 0.001164f, 0.000918f, 0.001203f, 0.001106f, 0.001173f, 0.001232f, 0.001336f, 0.001682f,
0.001557f, 0.001642f, 0.00153f, 0.001547f, 0.001535f, 0.001244f, 0.001275f, 0.001176f, 0.001565f, 0.00141f,
0.001609f, 0.001514f, 0.001618f, 0.001624f, 0.001375f, 0.001459f, 0.001425f, 0.001925f, 0.001864f, 0.002011f,
0.001944f, 0.001946f, 0.001978f, 0.001685f, 0.001737f, 0.001528f, 0.001787f, 0.001553f, 0.001587f, 0.001668f,
0.001807f, 0.002014f, 0.001756f, 0.002009f, 0.001982f, 0.002385f, 0.002271f, 0.002222f, 0.002177f, 0.002118f,
0.002126f, 0.001722f, 0.001804f, 0.001689f, 0.002091f, 0.002068f, 0.002008f, 0.00212f, 0.002148f, 0.002298f,
0.001985f, 0.002115f, 0.002192f, 0.002472f, 0.00243f, 0.002313f, 0.002514f, 0.002469f, 0.002491f, 0.002103f,
0.002074f, 0.002049f, 0.002157f, 0.002186f, 0.002078f, 0.002235f, 0.00227f, 0.002337f, 0.002256f, 0.002293f,
0.00258f, 0.002634f, 0.002792f, 0.002518f, 0.002696f, 0.002646f, 0.002553f, 0.002379f, 0.00224f, 0.002361f,
0.002353f, 0.002352f, 0.002211f, 0.002333f, 0.002486f, 0.00243f, 0.002495f, 0.002395f, 0.002813f, 0.00284f,
0.00304f, 0.002867f, 0.0029f, 0.00282f, 0.002513f, 0.002374f, 0.002201f, 0.00244f, 0.002377f, 0.002548f,
0.002464f, 0.002607f, 0.002715f, 0.002567f, 0.002655f, 0.002558f, 0.002859f, 0.002832f, 0.002868f, 0.002821f,
0.002893f, 0.003034f, 0.002856f, 0.002721f, 0.00252f, 0.002618f, 0.002561f, 0.002459f, 0.00251f, 0.002562f,
0.002802f, 0.002575f, 0.002633f, 0.002633f, 0.002844f, 0.003013f, 0.002971f, 0.003091f, 0.00292f, 0.003016f,
0.002896f, 0.002744f, 0.00278f, 0.002791f, 0.002831f, 0.002636f, 0.00267f, 0.002706f, 0.002681f, 0.002614f,
0.002504f, 0.002644f, 0.002788f, 0.003011f, 0.003069f, 0.003107f, 0.003223f, 0.003109f, 0.003027f, 0.00261f,
0.002752f, 0.002685f, 0.002675f, 0.002664f, 0.002608f, 0.002807f, 0.002645f, 0.002972f, 0.002781f, 0.003021f,
0.003035f, 0.002995f, 0.002989f, 0.002826f, 0.003161f, 0.002894f, 0.003023f, 0.002804f, 0.002825f, 0.002822f,
0.002662f, 0.002798f, 0.002653f, 0.002877f, 0.002649f, 0.002672f, 0.002606f, 0.002713f, 0.002998f, 0.002904f,
0.003196f, 0.003043f, 0.003261f, 0.003052f, 0.002947f, 0.002822f, 0.002735f, 0.002805f, 0.002503f, 0.002636f,
0.002646f, 0.002765f, 0.002829f, 0.002668f, 0.00287f, 0.002689f, 0.002924f, 0.002791f, 0.002981f, 0.003105f,
0.003121f, 0.003158f, 0.00288f, 0.002901f,
};


//R5.00 England Fire
const float TIR11[1024] = {
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, -0.019271f, -0.080793f, -0.156595f, -0.200216f, -0.205698f,
-0.196983f, -0.196996f, -0.204564f, -0.187705f, -0.099683f, 0.090748f, 0.37174f, 0.680151f, 0.919835f, 1.0f,
0.876206f, 0.574173f, 0.183985f, -0.173951f, -0.396043f, -0.434331f, -0.310144f, -0.098153f, 0.109759f, 0.243054f,
0.276461f, 0.230677f, 0.153096f, 0.090627f, 0.068539f, 0.083952f, 0.114134f, 0.132693f, 0.124213f, 0.090613f,
0.047869f, 0.016341f, 0.010326f, 0.03174f, 0.070003f, 0.107453f, 0.127297f, 0.120275f, 0.087424f, 0.038343f,
-0.013565f, -0.05618f, -0.082053f, -0.08928f, -0.080328f, -0.059951f, -0.033261f, -0.004695f, 0.022044f, 0.043694f,
0.057413f, 0.061196f, 0.054519f, 0.038762f, 0.017025f, -0.00654f, -0.027668f, -0.043057f, -0.051101f, -0.052111f,
-0.047961f, -0.041332f, -0.034851f, -0.030404f, -0.028768f, -0.029593f, -0.031717f, -0.03369f, -0.034359f, -0.033293f,
-0.030902f, -0.028212f, -0.0264f, -0.026331f, -0.028312f, -0.032007f, -0.036519f, -0.040653f, -0.043309f, -0.043906f,
-0.042644f, -0.040491f, -0.038778f, -0.038583f, -0.040258f, -0.043194f, -0.046034f, -0.047205f, -0.045589f, -0.04118f,
-0.035248f, -0.029901f, -0.027224f, -0.028306f, -0.032732f, -0.038822f, -0.044449f, -0.048075f, -0.049369f, -0.04912f,
-0.048676f, -0.049171f, -0.050954f, -0.053569f, -0.056113f, -0.057738f, -0.058074f, -0.057353f, -0.056302f, -0.055878f,
-0.056873f, -0.059634f, -0.063927f, -0.068986f, -0.073808f, -0.077477f, -0.079488f, -0.07991f, -0.079184f, -0.077754f,
-0.075801f, -0.073211f, -0.069827f, -0.065799f, -0.061791f, -0.058792f, -0.0576f, -0.058396f, -0.060582f, -0.063002f,
-0.064447f, -0.064222f, -0.062505f, -0.060252f, -0.058671f, -0.058534f, -0.059807f, -0.061753f, -0.063368f, -0.063982f,
-0.063673f, -0.06326f, -0.063774f, -0.065768f, -0.068954f, -0.072283f, -0.074375f, -0.074114f, -0.07113f, -0.065911f,
-0.059571f, -0.053521f, -0.049069f, -0.046981f, -0.047229f, -0.049097f, -0.051549f, -0.053665f, -0.054955f, -0.055404f,
-0.055251f, -0.05467f, -0.053622f, -0.051996f, -0.049839f, -0.047528f, -0.045714f, -0.044955f, -0.0454f, -0.046691f,
-0.048164f, -0.049232f, -0.049681f, -0.049698f, -0.049662f, -0.04985f, -0.050281f, -0.050763f, -0.051117f, -0.05137f,
-0.05171f, -0.052294f, -0.053099f, -0.053922f, -0.054489f, -0.054622f, -0.054377f, -0.054033f, -0.053895f, -0.054133f,
-0.054636f, -0.055f, -0.054759f, -0.053679f, -0.051903f, -0.049875f, -0.048151f, -0.047107f, -0.046727f, -0.046631f,
-0.04629f, -0.045321f, -0.043734f, -0.041967f, -0.040612f, -0.040056f, -0.04024f, -0.040677f, -0.040702f, -0.039813f,
-0.037932f, -0.035383f, -0.032709f, -0.030445f, -0.028923f, -0.028214f, -0.028207f, -0.028697f, -0.029444f, -0.030258f,
-0.031042f, -0.031754f, -0.03234f, -0.03267f, -0.032505f, -0.031559f, -0.029648f, -0.026808f, -0.023328f, -0.019695f,
-0.016448f, -0.013982f, -0.012362f, -0.011277f, -0.01019f, -0.008579f, -0.00618f, -0.003178f, -0.000145f, 0.002286f,
0.003753f, 0.004358f, 0.004651f, 0.005358f, 0.007039f, 0.009832f, 0.01337f, 0.016923f, 0.019667f, 0.020946f,
0.020514f, 0.01868f, 0.016258f, 0.014242f, 0.013363f, 0.0138f, 0.015212f, 0.016987f, 0.01849f, 0.019277f,
0.019228f, 0.018507f, 0.01743f, 0.016348f, 0.015556f, 0.015232f, 0.015444f, 0.016181f, 0.017377f, 0.018942f,
0.020753f, 0.022638f, 0.024427f, 0.026021f, 0.027416f, 0.028704f, 0.030026f, 0.03149f, 0.033139f, 0.034968f,
0.036937f, 0.038972f, 0.040955f, 0.042726f, 0.044115f, 0.044998f, 0.045345f, 0.045228f, 0.044841f, 0.044469f,
0.044429f, 0.044926f, 0.045979f, 0.047448f, 0.04907f, 0.050558f, 0.051757f, 0.052663f, 0.05335f, 0.053924f,
0.054457f, 0.054971f, 0.05544f, 0.055815f, 0.056078f, 0.056261f, 0.05643f, 0.05666f, 0.057f, 0.057445f,
0.057945f, 0.058429f, 0.058828f, 0.059113f, 0.05931f, 0.059469f, 0.059637f, 0.059841f, 0.06007f, 0.060292f,
0.060481f, 0.06063f, 0.060743f, 0.060835f, 0.060923f, 0.061024f, 0.061134f, 0.061197f, 0.061168f, 0.061054f,
0.060871f, 0.060656f, 0.060465f, 0.06033f, 0.060223f, 0.060092f, 0.059903f, 0.059653f, 0.059358f, 0.059049f,
0.058762f, 0.05853f, 0.058367f, 0.058254f, 0.058163f, 0.058049f, 0.057848f, 0.057552f, 0.057201f, 0.056846f,
0.05654f, 0.056292f, 0.056081f, 0.055862f, 0.055588f, 0.055254f, 0.054897f, 0.054552f, 0.054244f, 0.053981f,
0.053764f, 0.053563f, 0.053317f, 0.05296f, 0.052484f, 0.051925f, 0.051339f, 0.050797f, 0.050313f, 0.049841f,
0.049359f, 0.048851f, 0.048281f, 0.047644f, 0.046978f, 0.046334f, 0.045759f, 0.045257f, 0.044775f, 0.044244f,
0.04361f, 0.042877f, 0.042106f, 0.041371f, 0.040719f, 0.04017f, 0.039703f, 0.039256f, 0.038766f, 0.038193f,
0.037543f, 0.036871f, 0.036245f, 0.035696f, 0.035207f, 0.03472f, 0.034152f, 0.033471f, 0.032703f, 0.031886f,
0.031068f, 0.030293f, 0.029563f, 0.02885f, 0.028121f, 0.027334f, 0.026446f, 0.025454f, 0.02438f, 0.023266f,
0.022162f, 0.021083f, 0.020021f, 0.018955f, 0.01785f, 0.016684f, 0.01546f, 0.014213f, 0.012981f, 0.011792f,
0.010679f, 0.009675f, 0.008763f, 0.007883f, 0.006986f, 0.006053f, 0.005101f, 0.004163f, 0.003268f, 0.002449f,
0.00172f, 0.001057f, 0.000425f, -0.00021f, -0.000867f, -0.001534f, -0.002179f, -0.002773f, -0.003313f, -0.003805f,
-0.004261f, -0.004702f, -0.005157f, -0.005652f, -0.006194f, -0.006753f, -0.007284f, -0.007748f, -0.008124f, -0.00843f,
-0.008704f, -0.008988f, -0.009315f, -0.009694f, -0.010125f, -0.010584f, -0.011025f, -0.011423f, -0.011775f, -0.012091f,
-0.012386f, -0.012693f, -0.013043f, -0.013426f, -0.013797f, -0.014129f, -0.014421f, -0.014697f, -0.014986f, -0.015309f,
-0.015669f, -0.016049f, -0.016421f, -0.016763f, -0.017068f, -0.017339f, -0.017597f, -0.017866f, -0.018156f, -0.01848f,
-0.018844f, -0.019222f, -0.019571f, -0.019874f, -0.020133f, -0.020363f, -0.020594f, -0.020854f, -0.021144f, -0.021439f,
-0.021713f, -0.021961f, -0.022185f, -0.022409f, -0.022663f, -0.022964f, -0.023304f, -0.023651f, -0.023967f, -0.024232f,
-0.024432f, -0.024569f, -0.024677f, -0.024808f, -0.025004f, -0.025277f, -0.02561f, -0.025955f, -0.02625f, -0.026464f,
-0.026618f, -0.026751f, -0.026896f, -0.027071f, -0.027269f, -0.027467f, -0.027652f, -0.027811f, -0.027926f, -0.028011f,
-0.028101f, -0.028218f, -0.028376f, -0.028568f, -0.028743f, -0.028863f, -0.028928f, -0.028948f, -0.028933f, -0.028913f,
-0.028909f, -0.028927f, -0.028964f, -0.029002f, -0.029014f, -0.028992f, -0.028935f, -0.028852f, -0.028764f, -0.02869f,
-0.028635f, -0.028599f, -0.028561f, -0.028486f, -0.028354f, -0.028179f, -0.027982f, -0.027783f, -0.027605f, -0.027465f,
-0.027358f, -0.027254f, -0.027122f, -0.026957f, -0.026758f, -0.02652f, -0.026262f, -0.026011f, -0.025787f, -0.025604f,
-0.025445f, -0.025275f, -0.025082f, -0.024851f, -0.024574f, -0.024275f, -0.023986f, -0.023733f, -0.023522f, -0.023335f,
-0.023154f, -0.022957f, -0.022716f, -0.022431f, -0.022124f, -0.02181f, -0.021519f, -0.021275f, -0.021059f, -0.020852f,
-0.02065f, -0.02043f, -0.020168f, -0.019864f, -0.019543f, -0.019234f, -0.018951f, -0.018704f, -0.018482f, -0.01825f,
-0.017993f, -0.017716f, -0.017428f, -0.017144f, -0.016868f, -0.016591f, -0.01632f, -0.016043f, -0.015748f, -0.015444f,
-0.01515f, -0.014882f, -0.014646f, -0.014429f, -0.014206f, -0.013962f, -0.01369f, -0.013389f, -0.013064f, -0.012739f,
-0.012444f, -0.012181f, -0.011929f, -0.011676f, -0.011415f, -0.011138f, -0.01085f, -0.010553f, -0.010263f, -0.010001f,
-0.009766f, -0.009542f, -0.00932f, -0.009086f, -0.008815f, -0.008507f, -0.008192f, -0.007893f, -0.007621f, -0.007382f,
-0.007168f, -0.006969f, -0.006764f, -0.00653f, -0.006261f, -0.005971f, -0.005685f, -0.005414f, -0.005165f, -0.004942f,
-0.004739f, -0.004537f, -0.00432f, -0.004073f, -0.003799f, -0.003521f, -0.003259f, -0.003035f, -0.002853f, -0.002695f,
-0.002538f, -0.002358f, -0.002141f, -0.001895f, -0.001642f, -0.001396f, -0.001172f, -0.000976f, -0.000807f, -0.000652f,
-0.000495f, -0.00032f, -0.000118f, 0.000101f, 0.000322f, 0.00053f, 0.000705f, 0.000841f, 0.000954f, 0.001075f,
0.001234f, 0.001435f, 0.001645f, 0.001826f, 0.001962f, 0.002063f, 0.002149f, 0.002239f, 0.002354f, 0.002513f,
0.002704f, 0.002892f, 0.003037f, 0.003125f, 0.00317f, 0.003206f, 0.003265f, 0.003369f, 0.003514f, 0.003685f,
0.003853f, 0.003997f, 0.004107f, 0.004175f, 0.004201f, 0.004211f, 0.004238f, 0.00429f, 0.004368f, 0.004466f,
0.004565f, 0.004652f, 0.004727f, 0.004793f, 0.004857f, 0.004929f, 0.005007f, 0.00507f, 0.005112f, 0.005147f,
0.005181f, 0.005215f, 0.005258f, 0.005313f, 0.005375f, 0.005441f, 0.005508f, 0.005562f, 0.005595f, 0.005614f,
0.005624f, 0.005635f, 0.005662f, 0.005706f, 0.005749f, 0.005783f, 0.005801f, 0.005808f, 0.005821f, 0.005842f,
0.005871f, 0.005912f, 0.005952f, 0.005981f, 0.005997f, 0.005994f, 0.005977f, 0.005956f, 0.005939f, 0.005935f,
0.005957f, 0.006004f, 0.006058f, 0.006103f, 0.006133f, 0.00614f, 0.006123f, 0.006087f, 0.006047f, 0.006018f,
0.006004f, 0.006014f, 0.00604f, 0.00606f, 0.006069f, 0.006066f, 0.006038f, 0.005989f, 0.005943f, 0.00592f,
0.005924f, 0.005945f, 0.005972f, 0.005988f, 0.005979f, 0.005953f, 0.005919f, 0.005879f, 0.00585f, 0.005849f,
0.005867f, 0.00589f, 0.005895f, 0.005865f, 0.005799f, 0.005719f, 0.005651f, 0.00561f, 0.005595f, 0.005599f,
0.00561f, 0.005612f, 0.005598f, 0.005563f, 0.00551f, 0.005453f, 0.00541f, 0.005384f, 0.005365f, 0.005351f,
0.005336f, 0.005299f, 0.005242f, 0.005184f, 0.005135f, 0.005099f, 0.005078f, 0.005071f, 0.005062f, 0.005033f,
0.004979f, 0.004914f, 0.004858f, 0.004821f, 0.004801f, 0.004784f, 0.004758f, 0.004716f, 0.004658f, 0.004595f,
0.004538f, 0.004496f, 0.004481f, 0.004489f, 0.004496f, 0.004481f, 0.004442f, 0.004379f, 0.004304f, 0.004232f,
0.004179f, 0.004144f, 0.004118f, 0.004097f, 0.004076f, 0.004053f, 0.004024f, 0.003995f, 0.003966f, 0.003932f,
0.00389f, 0.003845f, 0.0038f, 0.003757f, 0.003713f, 0.003669f, 0.003627f, 0.003597f, 0.003577f, 0.003549f,
0.003506f, 0.003459f, 0.003414f, 0.003381f, 0.003362f, 0.003345f, 0.003326f, 0.003314f, 0.003305f, 0.003282f,
0.003238f, 0.003185f, 0.003127f, 0.003069f, 0.003011f, 0.002955f, 0.00291f, 0.002884f, 0.002884f, 0.002904f,
0.002913f, 0.002891f, 0.002839f, 0.002771f, 0.002701f, 0.002647f, 0.002625f, 0.002634f, 0.002654f, 0.002662f,
0.002643f, 0.002593f, 0.00252f, 0.002442f, 0.002375f, 0.002331f, 0.002315f, 0.002318f, 0.00233f, 0.002337f,
0.002319f, 0.002272f, 0.002214f, 0.002159f, 0.002121f, 0.002109f, 0.002111f, 0.002104f, 0.002073f, 0.002025f,
0.001973f, 0.001926f, 0.001895f, 0.001885f, 0.001889f, 0.001894f, 0.001893f, 0.001876f, 0.001839f, 0.001779f,
0.00171f, 0.001653f, 0.001619f, 0.001606f, 0.001603f, 0.0016f, 0.001587f, 0.001566f, 0.001549f, 0.001532f,
0.001516f, 0.001501f, 0.001482f, 0.001459f, 0.001427f, 0.001386f, 0.001343f, 0.001309f, 0.00129f, 0.001283f,
0.001282f, 0.001277f, 0.001258f, 0.001223f, 0.001182f, 0.001153f, 0.00114f, 0.001127f, 0.001105f, 0.001075f,
0.001047f, 0.001031f, 0.001027f, 0.00103f, 0.001027f, 0.001011f, 0.000987f, 0.000953f, 0.000914f, 0.000885f,
0.000875f, 0.000878f, 0.000884f, 0.000883f, 0.000871f, 0.000845f, 0.000811f, 0.000781f, 0.000754f, 0.000734f,
0.000721f, 0.000709f, 0.000699f, 0.000689f, 0.000673f, 0.000654f, 0.000641f, 0.000637f, 0.000641f, 0.000645f,
0.000642f, 0.000628f, 0.000605f, 0.000574f, 0.000538f, 0.000503f, 0.000478f, 0.000465f, 0.000457f, 0.000452f,
0.000446f, 0.000444f, 0.000448f, 0.00045f, 0.00045f, 0.00044f, 0.000417f, 0.000387f, 0.000352f, 0.000317f,
0.000284f, 0.000267f, 0.000269f, 0.000279f, 0.00029f, 0.000298f, 0.000299f, 0.000288f, 0.000264f, 0.000228f,
0.00019f, 0.000164f, 0.000159f, 0.000178f, 0.000202f, 0.000207f, 0.000186f, 0.000148f, 0.000101f, 0.000064f,
0.00005f, 0.000056f, 0.000074f, 0.000091f, 0.000099f, 0.000095f, 0.000076f, 0.000043f, 0.000006f, -0.000021f,
-0.00003f, -0.000024f, -0.000015f, -0.000009f,
};

//R4.00 JM War 10
const float TIR12[1024] = {
0.0f, 0.005222f, 0.009108f, 0.013619f, 0.017659f, 0.021061f, 0.024593f, 0.029395f, 0.035913f, 0.04257f,
0.046067f, 0.043025f, 0.033538f, 0.021495f, 0.008069f, -0.018465f, -0.076634f, -0.160196f, -0.210477f, -0.136238f,
0.11597f, 0.492656f, 0.840912f, 1.0f, 0.900451f, 0.589226f, 0.177714f, -0.220231f, -0.514985f, -0.647576f,
-0.609389f, -0.457613f, -0.288243f, -0.175043f, -0.129121f, -0.117097f, -0.105731f, -0.083112f, -0.049292f, -0.00771f,
0.028387f, 0.038217f, 0.010429f, -0.042254f, -0.095099f, -0.133029f, -0.155036f, -0.163259f, -0.155759f, -0.137024f,
-0.120106f, -0.116727f, -0.125527f, -0.137128f, -0.147347f, -0.155821f, -0.160039f, -0.15293f, -0.134619f, -0.113994f,
-0.09887f, -0.088312f, -0.077012f, -0.065974f, -0.059047f, -0.05757f, -0.058875f, -0.063911f, -0.077611f, -0.100624f,
-0.126744f, -0.148417f, -0.164345f, -0.17519f, -0.178899f, -0.173174f, -0.161509f, -0.151038f, -0.144077f, -0.137387f,
-0.128483f, -0.120761f, -0.118426f, -0.120628f, -0.123737f, -0.127397f, -0.133152f, -0.139004f, -0.140004f, -0.134896f,
-0.127602f, -0.121393f, -0.115617f, -0.109572f, -0.105654f, -0.106143f, -0.109578f, -0.112135f, -0.11261f, -0.112915f,
-0.113015f, -0.110103f, -0.103072f, -0.095548f, -0.09103f, -0.089265f, -0.087967f, -0.0866f, -0.086268f, -0.086752f,
-0.086541f, -0.085389f, -0.085643f, -0.088289f, -0.091355f, -0.093364f, -0.09533f, -0.098319f, -0.100728f, -0.100612f,
-0.098435f, -0.095958f, -0.092601f, -0.086339f, -0.077552f, -0.069557f, -0.064107f, -0.059512f, -0.053565f, -0.047044f,
-0.041465f, -0.036614f, -0.032123f, -0.029555f, -0.030452f, -0.033609f, -0.035727f, -0.034719f, -0.030496f, -0.02364f,
-0.014761f, -0.00583f, 0.000791f, 0.003992f, 0.005077f, 0.005489f, 0.005461f, 0.004707f, 0.003612f, 0.002701f,
0.001745f, 0.000245f, -0.001176f, -0.001322f, -0.000266f, 0.000361f, -0.000681f, -0.002474f, -0.002326f, 0.001779f,
0.009479f, 0.018147f, 0.024754f, 0.027524f, 0.026685f, 0.023936f, 0.021391f, 0.020573f, 0.022177f, 0.025844f,
0.030393f, 0.034642f, 0.038271f, 0.042121f, 0.047149f, 0.053118f, 0.058337f, 0.06103f, 0.060925f, 0.0592f,
0.057546f, 0.056631f, 0.056188f, 0.055429f, 0.054427f, 0.053874f, 0.054955f, 0.058177f, 0.06341f, 0.069602f,
0.07548f, 0.079697f, 0.081608f, 0.081308f, 0.080037f, 0.079025f, 0.078908f, 0.079095f, 0.078372f, 0.075877f,
0.071744f, 0.067247f, 0.064314f, 0.064403f, 0.068062f, 0.074218f, 0.081323f, 0.087842f, 0.093041f, 0.096673f,
0.098702f, 0.099004f, 0.097989f, 0.096211f, 0.094296f, 0.092726f, 0.091676f, 0.091023f, 0.090586f, 0.09042f,
0.090774f, 0.091816f, 0.093086f, 0.093511f, 0.092125f, 0.08864f, 0.083648f, 0.078377f, 0.074344f, 0.073006f,
0.074921f, 0.079287f, 0.084474f, 0.08876f, 0.091429f, 0.092189f, 0.090905f, 0.087655f, 0.083306f, 0.079248f,
0.076786f, 0.075845f, 0.075458f, 0.074804f, 0.073714f, 0.07271f, 0.072318f, 0.072991f, 0.075123f, 0.078943f,
0.084302f, 0.090239f, 0.095205f, 0.097642f, 0.096672f, 0.092776f, 0.087483f, 0.082596f, 0.079381f, 0.078018f,
0.077791f, 0.077433f, 0.075855f, 0.072933f, 0.069207f, 0.06561f, 0.062787f, 0.061039f, 0.060626f, 0.061349f,
0.062511f, 0.062884f, 0.06172f, 0.059294f, 0.056846f, 0.05539f, 0.055342f, 0.056545f, 0.05845f, 0.060166f,
0.060746f, 0.059642f, 0.057387f, 0.055121f, 0.053787f, 0.053709f, 0.054358f, 0.054819f, 0.054356f, 0.05272f,
0.050311f, 0.048054f, 0.046863f, 0.046994f, 0.048142f, 0.049628f, 0.050994f, 0.05173f, 0.051371f, 0.049491f,
0.045943f, 0.041126f, 0.035817f, 0.03083f, 0.026883f, 0.024307f, 0.023089f, 0.022937f, 0.023451f, 0.024063f,
0.024594f, 0.024737f, 0.024661f, 0.024465f, 0.024199f, 0.023706f, 0.022864f, 0.02163f, 0.020298f, 0.019095f,
0.018161f, 0.017446f, 0.016863f, 0.016386f, 0.015908f, 0.015437f, 0.014916f, 0.014473f, 0.014212f, 0.014039f,
0.013903f, 0.013677f, 0.013289f, 0.0127f, 0.01203f, 0.011414f, 0.010958f, 0.010584f, 0.010133f, 0.009626f,
0.009113f, 0.00859f, 0.007976f, 0.007139f, 0.006106f, 0.004999f, 0.003911f, 0.002979f, 0.002216f, 0.001541f,
0.000997f, 0.00054f, 0.000139f, -0.000149f, -0.000403f, -0.000619f, -0.000814f, -0.000919f, -0.001023f, -0.001208f,
-0.00148f, -0.001762f, -0.002017f, -0.002149f, -0.002235f, -0.002238f, -0.00219f, -0.00222f, -0.002353f, -0.002575f,
-0.002808f, -0.00295f, -0.003021f, -0.003025f, -0.002994f, -0.003034f, -0.003169f, -0.003381f, -0.003689f, -0.003926f,
-0.004065f, -0.004207f, -0.004383f, -0.004657f, -0.004971f, -0.005297f, -0.005616f, -0.005912f, -0.006096f, -0.006162f,
-0.006168f, -0.006161f, -0.006151f, -0.006238f, -0.006338f, -0.006538f, -0.006723f, -0.006821f, -0.006716f, -0.006449f,
-0.006112f, -0.005761f, -0.005449f, -0.005217f, -0.005073f, -0.005016f, -0.004911f, -0.004789f, -0.00461f, -0.004472f,
-0.004385f, -0.004373f, -0.004409f, -0.004462f, -0.004516f, -0.004487f, -0.004438f, -0.004409f, -0.004379f, -0.004324f,
-0.004138f, -0.003963f, -0.003865f, -0.003897f, -0.003925f, -0.003982f, -0.003977f, -0.003949f, -0.003893f, -0.003727f,
-0.00354f, -0.003386f, -0.003407f, -0.003521f, -0.00372f, -0.003905f, -0.003992f, -0.003999f, -0.003851f, -0.0038f,
-0.003879f, -0.004121f, -0.004527f, -0.005021f, -0.005418f, -0.005744f, -0.005893f, -0.00592f, -0.005945f, -0.006075f,
-0.006336f, -0.006615f, -0.006885f, -0.007103f, -0.007242f, -0.007297f, -0.007347f, -0.00743f, -0.007555f, -0.007741f,
-0.008014f, -0.008282f, -0.008477f, -0.008543f, -0.008502f, -0.008419f, -0.008339f, -0.008377f, -0.008488f, -0.008681f,
-0.008878f, -0.009095f, -0.00921f, -0.009177f, -0.008986f, -0.008821f, -0.008803f, -0.00896f, -0.009248f, -0.009479f,
-0.00958f, -0.009545f, -0.009372f, -0.009205f, -0.009089f, -0.00914f, -0.009247f, -0.009405f, -0.009484f, -0.009502f,
-0.009374f, -0.009205f, -0.00903f, -0.008995f, -0.009163f, -0.009469f, -0.009754f, -0.009913f, -0.00987f, -0.009655f,
-0.009332f, -0.009088f, -0.008993f, -0.009101f, -0.009289f, -0.009491f, -0.009595f, -0.009654f, -0.009631f, -0.009503f,
-0.009345f, -0.009217f, -0.009237f, -0.009367f, -0.009524f, -0.009621f, -0.009621f, -0.009533f, -0.009419f, -0.009265f,
-0.009153f, -0.009147f, -0.009259f, -0.009434f, -0.009644f, -0.009728f, -0.009633f, -0.00936f, -0.00906f, -0.008972f,
-0.009025f, -0.009267f, -0.009458f, -0.009548f, -0.009485f, -0.009382f, -0.00918f, -0.009067f, -0.009021f, -0.009118f,
-0.009246f, -0.009339f, -0.009303f, -0.009235f, -0.009071f, -0.008922f, -0.00879f, -0.008803f, -0.00893f, -0.009124f,
-0.009231f, -0.009215f, -0.009096f, -0.008881f, -0.008691f, -0.008605f, -0.00867f, -0.008794f, -0.008916f, -0.008976f,
-0.008978f, -0.008944f, -0.008824f, -0.008645f, -0.008453f, -0.008365f, -0.00845f, -0.008614f, -0.008745f, -0.008736f,
-0.00862f, -0.008497f, -0.00837f, -0.008361f, -0.008394f, -0.008448f, -0.008507f, -0.008536f, -0.008511f, -0.008388f,
-0.008216f, -0.008039f, -0.007944f, -0.008042f, -0.008249f, -0.00843f, -0.008447f, -0.008321f, -0.008131f, -0.008018f,
-0.007881f, -0.007815f, -0.007796f, -0.007901f, -0.008033f, -0.00812f, -0.008139f, -0.008074f, -0.007898f, -0.007689f,
-0.007545f, -0.00755f, -0.007682f, -0.007876f, -0.007999f, -0.008022f, -0.007844f, -0.007642f, -0.007419f, -0.007295f,
-0.00731f, -0.007432f, -0.00753f, -0.007562f, -0.007566f, -0.007514f, -0.007412f, -0.007275f, -0.007201f, -0.007251f,
-0.007413f, -0.007507f, -0.007441f, -0.007248f, -0.007048f, -0.006972f, -0.00698f, -0.00703f, -0.007041f, -0.007053f,
-0.007032f, -0.007032f, -0.00701f, -0.007023f, -0.006953f, -0.006841f, -0.006798f, -0.006825f, -0.006943f, -0.006917f,
-0.006839f, -0.006719f, -0.006627f, -0.006627f, -0.006627f, -0.006627f, -0.006579f, -0.006546f, -0.006509f, -0.006509f,
-0.006531f, -0.006564f, -0.006508f, -0.006433f, -0.006328f, -0.006368f, -0.006464f, -0.00657f, -0.006526f, -0.006431f,
-0.006282f, -0.006165f, -0.006097f, -0.00605f, -0.006074f, -0.006125f, -0.006169f, -0.006166f, -0.006131f, -0.006085f,
-0.006045f, -0.00598f, -0.005958f, -0.005996f, -0.006056f, -0.006012f, -0.005809f, -0.005609f, -0.005524f, -0.005597f,
-0.005758f, -0.00586f, -0.005934f, -0.005902f, -0.005824f, -0.005713f, -0.005588f, -0.005486f, -0.005396f, -0.005357f,
-0.00538f, -0.005479f, -0.005548f, -0.005555f, -0.005464f, -0.005411f, -0.005421f, -0.005462f, -0.005422f, -0.005312f,
-0.00524f, -0.005149f, -0.005115f, -0.005109f, -0.005148f, -0.005149f, -0.00519f, -0.005132f, -0.005106f, -0.005109f,
-0.005116f, -0.005112f, -0.005021f, -0.004903f, -0.004868f, -0.004902f, -0.00497f, -0.005008f, -0.00496f, -0.00484f,
-0.00475f, -0.004684f, -0.004686f, -0.004779f, -0.00483f, -0.004803f, -0.00478f, -0.004761f, -0.004698f, -0.004564f,
-0.004421f, -0.004331f, -0.004415f, -0.004602f, -0.004745f, -0.004699f, -0.00452f, -0.004334f, -0.004239f, -0.004231f,
-0.004316f, -0.00435f, -0.004417f, -0.004425f, -0.004423f, -0.004383f, -0.004343f, -0.004216f, -0.004075f, -0.003983f,
-0.003998f, -0.004115f, -0.004239f, -0.00424f, -0.004144f, -0.003989f, -0.003868f, -0.003786f, -0.003814f, -0.003927f,
-0.004066f, -0.004142f, -0.004174f, -0.004082f, -0.003946f, -0.003755f, -0.003637f, -0.00355f, -0.003632f, -0.003798f,
-0.003925f, -0.003877f, -0.003757f, -0.003579f, -0.003476f, -0.003477f, -0.003557f, -0.003628f, -0.003677f, -0.003695f,
-0.003656f, -0.003584f, -0.0035f, -0.003405f, -0.003376f, -0.003313f, -0.00339f, -0.003485f, -0.00362f, -0.003537f,
-0.003385f, -0.003162f, -0.00307f, -0.003089f, -0.003177f, -0.003292f, -0.003382f, -0.003444f, -0.003399f, -0.003266f,
-0.003068f, -0.002848f, -0.002746f, -0.002738f, -0.002945f, -0.003197f, -0.003435f, -0.003423f, -0.003233f, -0.002946f,
-0.002768f, -0.002679f, -0.002682f, -0.002746f, -0.002881f, -0.003004f, -0.003049f, -0.002935f, -0.002771f, -0.002626f,
-0.00253f, -0.002521f, -0.002654f, -0.002846f, -0.00296f, -0.002908f, -0.002679f, -0.002414f, -0.002288f, -0.002324f,
-0.002476f, -0.00263f, -0.002784f, -0.002866f, -0.002808f, -0.002648f, -0.00239f, -0.002171f, -0.002108f, -0.002158f,
-0.00232f, -0.002535f, -0.002671f, -0.002632f, -0.002416f, -0.002177f, -0.002046f, -0.002068f, -0.002175f, -0.002281f,
-0.002431f, -0.002471f, -0.002435f, -0.002223f, -0.00204f, -0.001881f, -0.001882f, -0.00197f, -0.002049f, -0.002257f,
-0.00236f, -0.00238f, -0.002187f, -0.00194f, -0.001719f, -0.001664f, -0.001712f, -0.001848f, -0.002018f, -0.002154f,
-0.002191f, -0.002092f, -0.00189f, -0.00168f, -0.001625f, -0.001658f, -0.001779f, -0.001912f, -0.001983f, -0.001926f,
-0.001722f, -0.001473f, -0.001365f, -0.001436f, -0.001616f, -0.001773f, -0.001891f, -0.001982f, -0.001962f, -0.001798f,
-0.001576f, -0.001316f, -0.001172f, -0.001211f, -0.00136f, -0.001596f, -0.001813f, -0.001897f, -0.001749f, -0.001442f,
-0.001205f, -0.001128f, -0.001199f, -0.00134f, -0.001507f, -0.001632f, -0.001654f, -0.001542f, -0.001342f, -0.00114f,
-0.001081f, -0.001124f, -0.001279f, -0.00141f, -0.001471f, -0.001417f, -0.001257f, -0.001057f, -0.00091f, -0.00091f,
-0.001033f, -0.001197f, -0.001315f, -0.001428f, -0.001431f, -0.001337f, -0.0011f, -0.000887f, -0.000813f, -0.000861f,
-0.00099f, -0.001121f, -0.001216f, -0.001202f, -0.001158f, -0.000969f, -0.000807f, -0.00069f, -0.000703f, -0.000788f,
-0.000929f, -0.001044f, -0.001131f, -0.001096f, -0.00091f, -0.00071f, -0.000594f, -0.000602f, -0.000693f, -0.000881f,
-0.001006f, -0.001053f, -0.001009f, -0.000854f, -0.000653f, -0.000501f, -0.000482f, -0.000566f, -0.000708f, -0.000777f,
-0.000801f, -0.000735f, -0.00066f, -0.000613f, -0.000617f, -0.000614f, -0.000628f, -0.000646f, -0.000625f, -0.00065f,
-0.000581f, -0.000536f, -0.000449f, -0.000378f, -0.000388f, -0.00043f, -0.00053f, -0.000606f, -0.000682f, -0.000692f,
-0.000616f, -0.000458f, -0.000288f, -0.000218f, -0.000264f, -0.000444f, -0.000525f, -0.00058f, -0.000502f, -0.000407f,
-0.000309f, -0.000251f, -0.00021f, -0.000198f, -0.000266f, -0.000338f, -0.000403f, -0.000442f, -0.000406f, -0.000339f,
-0.000213f, -0.000113f, -0.000093f, -0.000173f, -0.000226f, -0.00028f, -0.000312f, -0.000309f, -0.000243f, -0.000167f,
-0.000086f, -0.000119f, -0.0002f, -0.000277f, -0.000284f, -0.00023f, -0.000103f, -0.000002f, -0.000001f, -0.000001f,
-0.000032f, -0.000099f, -0.000111f, -0.000101f,
};
//= {
//0.005325f, 0.009201f, 0.013505f, 0.017109f, 0.019857f, 0.022581f, 0.026496f, 0.032067f, 0.037642f, 0.039816f,
//0.035192f, 0.024081f, 0.010788f, -0.003207f, -0.029731f, -0.087469f, -0.169264f, -0.214021f, -0.128478f, 0.138784f,
//0.526121f, 0.869246f, 1.0f, 0.851644f, 0.484086f, 0.025806f, -0.395522f, -0.684053f, -0.782815f, -0.692118f,
//-0.482383f, -0.262807f, -0.115433f, -0.052336f, -0.035673f, -0.026501f, -0.008965f, 0.018657f, 0.053324f, 0.08144f,
//0.081792f, 0.043459f, -0.019058f, -0.078755f, -0.119258f, -0.139793f, -0.143669f, -0.130272f, -0.105474f, -0.083678f,
//-0.077402f, -0.085048f, -0.096286f, -0.106117f, -0.113814f, -0.116762f, -0.107883f, -0.087679f, -0.0658f, -0.050687f,
//-0.041424f, -0.032279f, -0.023953f, -0.020179f, -0.02213f, -0.0268f, -0.034875f, -0.051188f, -0.076152f, -0.103078f,
//-0.123979f, -0.137579f, -0.14493f, -0.14443f, -0.134248f, -0.11849f, -0.104921f, -0.096123f, -0.088667f, -0.079766f,
//-0.072713f, -0.071679f, -0.075579f, -0.080383f, -0.085473f, -0.092316f, -0.098822f, -0.099926f, -0.094466f, -0.086739f,
//-0.08039f, -0.074885f, -0.069493f, -0.0666f, -0.068437f, -0.073332f, -0.077151f, -0.078531f, -0.079457f, -0.079986f,
//-0.077326f, -0.070445f, -0.063221f, -0.059382f, -0.058666f, -0.058592f, -0.058459f, -0.059315f, -0.060896f, -0.06162f,
//-0.061225f, -0.06215f, -0.065431f, -0.069006f, -0.071305f, -0.07336f, -0.076306f, -0.07853f, -0.078059f, -0.075438f,
//-0.072591f, -0.069023f, -0.062714f, -0.054114f, -0.046706f, -0.042323f, -0.039155f, -0.034803f, -0.029977f, -0.026216f,
//-0.023283f, -0.020753f, -0.020171f, -0.02305f, -0.028042f, -0.031638f, -0.031651f, -0.028082f, -0.021723f, -0.013407f,
//-0.005317f, 0.00005f, 0.001602f, 0.00083f, -0.00059f, -0.002282f, -0.00447f, -0.006742f, -0.008556f, -0.010173f,
//-0.012139f, -0.01385f, -0.014108f, -0.013035f, -0.012375f, -0.013449f, -0.015306f, -0.01514f, -0.010891f, -0.003038f,
//0.005549f, 0.011633f, 0.013393f, 0.011215f, 0.007072f, 0.00334f, 0.001682f, 0.002789f, 0.006174f, 0.010473f,
//0.014349f, 0.017419f, 0.02055f, 0.024754f, 0.029793f, 0.033919f, 0.035315f, 0.033781f, 0.030661f, 0.027827f,
//0.026032f, 0.024992f, 0.023845f, 0.022607f, 0.021957f, 0.023074f, 0.026415f, 0.031743f, 0.03787f, 0.043405f,
//0.046948f, 0.0479f, 0.046485f, 0.044123f, 0.042198f, 0.041413f, 0.041142f, 0.040091f, 0.037349f, 0.033074f,
//0.028628f, 0.026026f, 0.026728f, 0.031175f, 0.038081f, 0.045675f, 0.052267f, 0.057088f, 0.05996f, 0.060975f,
//0.060148f, 0.05803f, 0.055302f, 0.052673f, 0.050661f, 0.049421f, 0.048776f, 0.048481f, 0.048538f, 0.04916f,
//0.050484f, 0.052002f, 0.052589f, 0.051263f, 0.047789f, 0.042872f, 0.037871f, 0.034394f, 0.03391f, 0.036883f,
//0.042317f, 0.048366f, 0.053151f, 0.055921f, 0.056459f, 0.054763f, 0.051064f, 0.046388f, 0.042264f, 0.040057f,
//0.039646f, 0.039934f, 0.039978f, 0.039549f, 0.039172f, 0.039392f, 0.040666f, 0.043366f, 0.047671f, 0.053359f,
//0.059375f, 0.064094f, 0.065945f, 0.064135f, 0.059332f, 0.0533f, 0.048033f, 0.044875f, 0.043949f, 0.044393f,
//0.044775f, 0.043892f, 0.041604f, 0.038509f, 0.035621f, 0.033632f, 0.032836f, 0.033449f, 0.035192f, 0.037276f,
//0.038395f, 0.037784f, 0.035784f, 0.03375f, 0.032788f, 0.033328f, 0.035161f, 0.037651f, 0.039823f, 0.040683f,
//0.039702f, 0.0375f, 0.035339f, 0.034241f, 0.034535f, 0.035626f, 0.036513f, 0.036401f, 0.035044f, 0.032899f,
//0.030969f, 0.030221f, 0.030898f, 0.032628f, 0.034642f, 0.03642f, 0.037424f, 0.037203f, 0.035372f, 0.031864f,
//0.027177f, 0.022188f, 0.017782f, 0.014687f, 0.01319f, 0.013185f, 0.014269f, 0.015942f, 0.017559f, 0.018907f,
//0.019684f, 0.02009f, 0.020271f, 0.020312f, 0.02008f, 0.019472f, 0.018466f, 0.017385f, 0.016478f, 0.01589f,
//0.01556f, 0.015379f, 0.015304f, 0.015214f, 0.01511f, 0.014935f, 0.01482f, 0.014875f, 0.015002f, 0.015144f,
//0.015169f, 0.015007f, 0.014625f, 0.014157f, 0.013753f, 0.013524f, 0.013389f, 0.013177f, 0.012905f, 0.012624f,
//0.012334f, 0.011951f, 0.011345f, 0.010546f, 0.00969f, 0.008881f, 0.008257f, 0.007828f, 0.007498f, 0.007301f,
//0.007183f, 0.007104f, 0.007118f, 0.007142f, 0.007177f, 0.007209f, 0.007308f, 0.007385f, 0.007357f, 0.007222f,
//0.007066f, 0.006931f, 0.006919f, 0.006951f, 0.007059f, 0.007208f, 0.007263f, 0.007198f, 0.007034f, 0.006857f,
//0.006775f, 0.006767f, 0.006829f, 0.006922f, 0.006933f, 0.006839f, 0.006663f, 0.006388f, 0.006192f, 0.006105f,
//0.00602f, 0.005901f, 0.005681f, 0.005423f, 0.005156f, 0.004903f, 0.00468f, 0.004576f, 0.004594f, 0.004669f,
//0.004745f, 0.004811f, 0.004764f, 0.004692f, 0.004512f, 0.004345f, 0.004269f, 0.004402f, 0.004695f, 0.005047f,
//0.005392f, 0.005673f, 0.00585f, 0.005922f, 0.005894f, 0.005915f, 0.005954f, 0.006054f, 0.006114f, 0.006121f,
//0.006052f, 0.005939f, 0.005813f, 0.005696f, 0.005672f, 0.005675f, 0.00566f, 0.005646f, 0.005657f, 0.005802f,
//0.00593f, 0.005973f, 0.005876f, 0.005781f, 0.00566f, 0.005608f, 0.005584f, 0.005591f, 0.005711f, 0.00585f,
//0.005946f, 0.005858f, 0.005671f, 0.005399f, 0.005152f, 0.005019f, 0.004978f, 0.005102f, 0.005124f, 0.005006f,
//0.004719f, 0.004268f, 0.003739f, 0.003329f, 0.003014f, 0.002896f, 0.002909f, 0.002922f, 0.002818f, 0.00257f,
//0.002299f, 0.002039f, 0.001836f, 0.001716f, 0.001683f, 0.001651f, 0.001579f, 0.001456f, 0.001264f, 0.000983f,
//0.000708f, 0.000513f, 0.000456f, 0.000508f, 0.000597f, 0.000672f, 0.000613f, 0.00047f, 0.000237f, 0.000002f,
//-0.000246f, -0.000384f, -0.000364f, -0.000183f, -0.000037f, -0.000055f, -0.000264f, -0.00061f, -0.000892f, -0.001029f,
//-0.001018f, -0.000864f, -0.000722f, -0.000644f, -0.00075f, -0.00092f, -0.001141f, -0.001276f, -0.001342f, -0.001255f,
//-0.001127f, -0.000999f, -0.001026f, -0.001268f, -0.001649f, -0.001999f, -0.002204f, -0.002187f, -0.001989f, -0.001687f,
//-0.00148f, -0.001445f, -0.001631f, -0.001903f, -0.002182f, -0.002349f, -0.002457f, -0.002474f, -0.002379f, -0.002259f,
//-0.002176f, -0.002254f, -0.002451f, -0.002673f, -0.002827f, -0.002874f, -0.002825f, -0.002751f, -0.00264f, -0.002579f,
//-0.002636f, -0.002817f, -0.003062f, -0.003333f, -0.003465f, -0.003404f, -0.003157f, -0.00289f, -0.002854f, -0.002977f,
//-0.003297f, -0.00356f, -0.003706f, -0.003683f, -0.003614f, -0.003446f, -0.003376f, -0.003385f, -0.003546f, -0.003739f,
//-0.003889f, -0.003901f, -0.003875f, -0.003751f, -0.003646f, -0.003566f, -0.003642f, -0.003839f, -0.0041f, -0.004262f,
//-0.004288f, -0.004203f, -0.004019f, -0.003867f, -0.003833f, -0.003962f, -0.004154f, -0.004339f, -0.00445f, -0.004495f,
//-0.004496f, -0.00441f, -0.004265f, -0.004115f, -0.00408f, -0.00423f, -0.004461f, -0.004652f, -0.004689f, -0.004609f,
//-0.004519f, -0.004431f, -0.004469f, -0.004554f, -0.00466f, -0.004768f, -0.004841f, -0.004854f, -0.004764f, -0.004626f,
//-0.004488f, -0.004443f, -0.004602f, -0.004872f, -0.005109f, -0.005165f, -0.005065f, -0.004895f, -0.004812f, -0.004712f,
//-0.004693f, -0.004727f, -0.00489f, -0.005076f, -0.005209f, -0.005263f, -0.005224f, -0.00507f, -0.004886f, -0.004778f,
//-0.004832f, -0.00502f, -0.00527f, -0.005436f, -0.005489f, -0.005328f, -0.005142f, -0.004943f, -0.004856f, -0.004922f,
//-0.005101f, -0.005252f, -0.005327f, -0.005365f, -0.005341f, -0.005264f, -0.005153f, -0.005111f, -0.005201f, -0.005407f,
//-0.005538f, -0.005498f, -0.005322f, -0.005143f, -0.005098f, -0.005148f, -0.005244f, -0.005297f, -0.005346f, -0.005359f,
//-0.00539f, -0.005396f, -0.005436f, -0.005392f, -0.005303f, -0.005287f, -0.005348f, -0.0055f, -0.005503f, -0.005447f,
//-0.005348f, -0.005281f, -0.005311f, -0.005345f, -0.005378f, -0.00536f, -0.005356f, -0.005347f, -0.005375f, -0.005426f,
//-0.005487f, -0.005453f, -0.005399f, -0.005314f, -0.00538f, -0.005506f, -0.005639f, -0.005612f, -0.005529f, -0.005392f,
//-0.005291f, -0.005248f, -0.005232f, -0.00529f, -0.005376f, -0.00545f, -0.005472f, -0.005456f, -0.005427f, -0.005405f,
//-0.005357f, -0.005355f, -0.005417f, -0.005499f, -0.005473f, -0.005282f, -0.005096f, -0.005037f, -0.005146f, -0.005345f,
//-0.005479f, -0.005573f, -0.00555f, -0.005477f, -0.005369f, -0.005251f, -0.005163f, -0.005094f, -0.005082f, -0.005136f,
//-0.005266f, -0.005362f, -0.005387f, -0.005306f, -0.005262f, -0.005285f, -0.00534f, -0.005312f, -0.005212f, -0.005151f,
//-0.005075f, -0.005061f, -0.005078f, -0.005142f, -0.005164f, -0.005223f, -0.005178f, -0.005164f, -0.005179f, -0.005197f,
//-0.005205f, -0.005122f, -0.005011f, -0.00499f, -0.005043f, -0.005131f, -0.005184f, -0.005146f, -0.005031f, -0.004949f,
//-0.004895f, -0.004915f, -0.005029f, -0.005097f, -0.005081f, -0.005065f, -0.005052f, -0.004994f, -0.004865f, -0.004731f,
//-0.004656f, -0.004765f, -0.004979f, -0.005141f, -0.0051f, -0.004916f, -0.004725f, -0.004636f, -0.004644f, -0.004751f,
//-0.004805f, -0.004887f, -0.004904f, -0.004906f, -0.004866f, -0.004827f, -0.0047f, -0.004562f, -0.00448f, -0.004515f,
//-0.004655f, -0.004798f, -0.004809f, -0.004713f, -0.004556f, -0.004437f, -0.004364f, -0.00441f, -0.004544f, -0.004702f,
//-0.004785f, -0.004817f, -0.004716f, -0.004569f, -0.004371f, -0.004255f, -0.004181f, -0.004286f, -0.004477f, -0.004622f,
//-0.004577f, -0.004452f, -0.004269f, -0.004167f, -0.00418f, -0.004277f, -0.004364f, -0.004422f, -0.004444f, -0.004402f,
//-0.004326f, -0.004239f, -0.004144f, -0.004122f, -0.004067f, -0.004158f, -0.004267f, -0.004411f, -0.004325f, -0.004165f,
//-0.003934f, -0.003845f, -0.003879f, -0.003987f, -0.00412f, -0.004221f, -0.004285f, -0.004232f, -0.004087f, -0.003878f,
//-0.003654f, -0.003562f, -0.003576f, -0.003812f, -0.004091f, -0.00434f, -0.004319f, -0.004104f, -0.003791f, -0.0036f,
//-0.003515f, -0.003534f, -0.00362f, -0.003777f, -0.003915f, -0.003962f, -0.00384f, -0.003665f, -0.003513f, -0.003419f,
//-0.003421f, -0.003573f, -0.003782f, -0.003902f, -0.003842f, -0.003595f, -0.003315f, -0.003188f, -0.00324f, -0.003414f,
//-0.003588f, -0.003751f, -0.00383f, -0.003756f, -0.003575f, -0.003296f, -0.003069f, -0.003015f, -0.003086f, -0.003274f,
//-0.003511f, -0.003654f, -0.003606f, -0.00337f, -0.003112f, -0.002975f, -0.003007f, -0.003132f, -0.003253f, -0.003413f,
//-0.003451f, -0.003403f, -0.003174f, -0.002977f, -0.002815f, -0.002826f, -0.002934f, -0.00303f, -0.003252f, -0.003357f,
//-0.003367f, -0.003152f, -0.002884f, -0.002652f, -0.002605f, -0.002672f, -0.00283f, -0.00302f, -0.003163f, -0.003194f,
//-0.003078f, -0.002854f, -0.00263f, -0.002574f, -0.002618f, -0.002755f, -0.0029f, -0.002975f, -0.00291f, -0.002691f,
//-0.00243f, -0.002324f, -0.00241f, -0.002612f, -0.002784f, -0.002906f, -0.002989f, -0.002951f, -0.002761f, -0.002516f,
//-0.002242f, -0.002101f, -0.00216f, -0.002336f, -0.002597f, -0.002826f, -0.002904f, -0.002733f, -0.002396f, -0.00214f,
//-0.002063f, -0.002149f, -0.00231f, -0.002494f, -0.002623f, -0.002638f, -0.002507f, -0.002287f, -0.002071f, -0.002012f,
//-0.002067f, -0.002238f, -0.002381f, -0.002443f, -0.00238f, -0.002204f, -0.001991f, -0.00184f, -0.001849f, -0.001991f,
//-0.002171f, -0.002297f, -0.002407f, -0.002395f, -0.00228f, -0.002018f, -0.00179f, -0.001716f, -0.001777f, -0.001925f,
//-0.00207f, -0.00217f, -0.002149f, -0.002092f, -0.001887f, -0.001713f, -0.001595f, -0.001618f, -0.001719f, -0.001874f,
//-0.001997f, -0.002082f, -0.002034f, -0.001827f, -0.00161f, -0.001488f, -0.001504f, -0.001608f, -0.001811f, -0.001942f,
//-0.001983f, -0.001923f, -0.001747f, -0.001529f, -0.001369f, -0.001356f, -0.001454f, -0.001613f, -0.001691f, -0.001714f,
//-0.001639f, -0.001552f, -0.001498f, -0.001498f, -0.001494f, -0.001507f, -0.001525f, -0.001502f, -0.001524f, -0.001449f,
//-0.001399f, -0.001309f, -0.001238f, -0.001252f, -0.001303f, -0.00141f, -0.001487f, -0.00156f, -0.001559f, -0.001467f,
//-0.001291f, -0.001109f, -0.001039f, -0.001094f, -0.00129f, -0.001379f, -0.001433f, -0.001344f, -0.001235f, -0.001127f,
//-0.001065f, -0.001025f, -0.001018f, -0.001094f, -0.001174f, -0.00124f, -0.001275f, -0.00123f, -0.00115f, -0.001012f,
//-0.000906f, -0.000887f, -0.000975f, -0.001036f, -0.001093f, -0.001123f, -0.001113f, -0.001038f, -0.000952f, -0.000865f,
//-0.000897f, -0.000982f, -0.001061f, -0.001064f, -0.001001f, -0.000863f, -0.000755f, -0.000755f, -0.00076f, -0.000797f,
//-0.000869f, -0.000882f, -0.00087f, -0.000875f,
//};

//R4.00 Bog Sheba
const float TIR13[1024] = {
0.018115f, 0.10593f, 0.301247f, 0.573384f, 0.837803f, 1.0f, 0.990387f, 0.7935f, 0.460902f, 0.090542f,
-0.219013f, -0.407281f, -0.463122f, -0.414193f, -0.307888f, -0.189879f, -0.085776f, 0.003895f, 0.09144f, 0.183373f,
0.271226f, 0.33563f, 0.355903f, 0.319039f, 0.227285f, 0.10154f, -0.024557f, -0.118462f, -0.16152f, -0.153292f,
-0.10776f, -0.046138f, 0.010503f, 0.047921f, 0.06277f, 0.061091f, 0.051927f, 0.041511f, 0.032032f, 0.023529f,
0.015577f, 0.008047f, 0.002039f, 0.000463f, 0.006462f, 0.020305f, 0.038094f, 0.05387f, 0.062781f, 0.062506f,
0.053098f, 0.036742f, 0.01738f, -0.000684f, -0.014578f, -0.023487f, -0.027705f, -0.027558f, -0.023406f, -0.016014f,
-0.006207f, 0.005474f, 0.018153f, 0.02996f, 0.038579f, 0.042425f, 0.041024f, 0.034625f, 0.024013f, 0.010607f,
-0.003736f, -0.017198f, -0.028214f, -0.035446f, -0.037945f, -0.03568f, -0.029936f, -0.023002f, -0.017191f, -0.013978f,
-0.01381f, -0.016247f, -0.020097f, -0.023775f, -0.026044f, -0.026672f, -0.026497f, -0.026862f, -0.028742f, -0.032213f,
-0.036617f, -0.041079f, -0.044813f, -0.04726f, -0.048388f, -0.048857f, -0.049667f, -0.051594f, -0.054946f, -0.059509f,
-0.064487f, -0.068687f, -0.071155f, -0.071721f, -0.070943f, -0.069717f, -0.069045f, -0.069822f, -0.072409f, -0.076356f,
-0.080616f, -0.084069f, -0.085948f, -0.086001f, -0.084377f, -0.081406f, -0.077544f, -0.073337f, -0.069197f, -0.065327f,
-0.061944f, -0.059381f, -0.057853f, -0.05738f, -0.058025f, -0.059852f, -0.062523f, -0.065296f, -0.067537f, -0.068982f,
-0.069541f, -0.06921f, -0.068231f, -0.067088f, -0.066219f, -0.065802f, -0.065862f, -0.06639f, -0.067287f, -0.068318f,
-0.06926f, -0.070024f, -0.070568f, -0.070807f, -0.070693f, -0.070316f, -0.069867f, -0.069494f, -0.06926f, -0.0692f,
-0.06932f, -0.069589f, -0.069968f, -0.070445f, -0.071017f, -0.071653f, -0.072283f, -0.072828f, -0.073245f, -0.073515f,
-0.073653f, -0.073714f, -0.073752f, -0.073814f, -0.073925f, -0.074088f, -0.074292f, -0.0745f, -0.074642f, -0.074655f,
-0.074533f, -0.074316f, -0.074023f, -0.073654f, -0.073221f, -0.072756f, -0.072266f, -0.071748f, -0.071233f, -0.070779f,
-0.070399f, -0.070048f, -0.06966f, -0.069171f, -0.068542f, -0.067785f, -0.066949f, -0.066086f, -0.065222f, -0.064325f,
-0.063335f, -0.062229f, -0.061052f, -0.059883f, -0.058797f, -0.05785f, -0.057074f, -0.056432f, -0.055814f, -0.055128f,
-0.054375f, -0.053584f, -0.052765f, -0.051939f, -0.051131f, -0.050342f, -0.049527f, -0.048631f, -0.047658f, -0.046663f,
-0.045704f, -0.044811f, -0.043991f, -0.043245f, -0.042534f, -0.041765f, -0.040877f, -0.039889f, -0.038858f, -0.03784f,
-0.036838f, -0.035815f, -0.034732f, -0.033533f, -0.032142f, -0.030542f, -0.028795f, -0.026999f, -0.025211f, -0.023435f,
-0.021664f, -0.019884f, -0.018061f, -0.016181f, -0.014302f, -0.012559f, -0.011084f, -0.009913f, -0.008967f, -0.00811f,
-0.007212f, -0.006182f, -0.005028f, -0.003879f, -0.002911f, -0.002226f, -0.001785f, -0.001466f, -0.001135f, -0.000685f,
-0.000079f, 0.000638f, 0.001347f, 0.001921f, 0.002327f, 0.002641f, 0.002966f, 0.003371f, 0.003891f, 0.004544f,
0.005327f, 0.006174f, 0.006979f, 0.007714f, 0.008448f, 0.009265f, 0.010204f, 0.011276f, 0.012458f, 0.01366f,
0.01475f, 0.015668f, 0.016475f, 0.01731f, 0.018333f, 0.019683f, 0.021467f, 0.023677f, 0.026083f, 0.028237f,
0.029656f, 0.030009f, 0.029218f, 0.027455f, 0.025105f, 0.022694f, 0.020772f, 0.019747f, 0.019755f, 0.020686f,
0.022288f, 0.02422f, 0.026114f, 0.02771f, 0.028902f, 0.029672f, 0.029993f, 0.029832f, 0.029234f, 0.028331f,
0.027289f, 0.026251f, 0.02534f, 0.024695f, 0.024416f, 0.024484f, 0.024777f, 0.025182f, 0.025625f, 0.026019f,
0.02627f, 0.026335f, 0.026244f, 0.026066f, 0.025859f, 0.025667f, 0.025526f, 0.025455f, 0.025427f, 0.025374f,
0.025251f, 0.025079f, 0.024883f, 0.024676f, 0.024454f, 0.02422f, 0.02399f, 0.023757f, 0.023492f, 0.023221f,
0.023016f, 0.022912f, 0.022861f, 0.022796f, 0.022697f, 0.022564f, 0.02239f, 0.022189f, 0.022021f, 0.021947f,
0.021961f, 0.021993f, 0.021976f, 0.021871f, 0.021676f, 0.021407f, 0.021095f, 0.020807f, 0.020611f, 0.02052f,
0.020497f, 0.02049f, 0.020466f, 0.020404f, 0.020295f, 0.02017f, 0.02011f, 0.02017f, 0.020281f, 0.020319f,
0.020216f, 0.019975f, 0.019626f, 0.019234f, 0.018895f, 0.018691f, 0.01863f, 0.01862f, 0.018512f, 0.018233f,
0.017836f, 0.017433f, 0.017126f, 0.016994f, 0.017053f, 0.017206f, 0.017272f, 0.017112f, 0.016737f, 0.016278f,
0.015882f, 0.015635f, 0.015567f, 0.015652f, 0.015803f, 0.015883f, 0.015802f, 0.015572f, 0.015293f, 0.015075f,
0.014987f, 0.015033f, 0.01517f, 0.015304f, 0.015309f, 0.015118f, 0.014792f, 0.014457f, 0.014192f, 0.014028f,
0.013969f, 0.013962f, 0.013899f, 0.013709f, 0.013409f, 0.01309f, 0.012839f, 0.012675f, 0.012577f, 0.012514f,
0.012443f, 0.012313f, 0.012078f, 0.011756f, 0.011434f, 0.011195f, 0.011052f, 0.010992f, 0.011009f, 0.011092f,
0.011179f, 0.0112f, 0.011153f, 0.011086f, 0.011029f, 0.010991f, 0.010992f, 0.011053f, 0.011152f, 0.011224f,
0.011226f, 0.01118f, 0.011143f, 0.01116f, 0.01124f, 0.01137f, 0.011532f, 0.011688f, 0.01177f, 0.011741f,
0.01164f, 0.01154f, 0.011483f, 0.011473f, 0.011516f, 0.011623f, 0.011763f, 0.011865f, 0.011883f, 0.011841f,
0.011792f, 0.011772f, 0.011789f, 0.011848f, 0.011933f, 0.011993f, 0.011967f, 0.011841f, 0.011668f, 0.011534f,
0.011486f, 0.011525f, 0.011642f, 0.011816f, 0.011967f, 0.012009f, 0.011927f, 0.011783f, 0.011645f, 0.011542f,
0.011499f, 0.01153f, 0.011608f, 0.011668f, 0.011656f, 0.011559f, 0.011406f, 0.01125f, 0.01113f, 0.011067f,
0.011072f, 0.011143f, 0.011224f, 0.011237f, 0.01117f, 0.011082f, 0.011014f, 0.010957f, 0.010907f, 0.010875f,
0.010839f, 0.010749f, 0.01059f, 0.010399f, 0.010226f, 0.010112f, 0.010076f, 0.01012f, 0.010223f, 0.010337f,
0.010392f, 0.010334f, 0.010168f, 0.009954f, 0.009744f, 0.00957f, 0.00946f, 0.009427f, 0.009432f, 0.009403f,
0.009299f, 0.00915f, 0.009009f, 0.008901f, 0.00884f, 0.008839f, 0.008882f, 0.008922f, 0.008901f, 0.008793f,
0.008611f, 0.008398f, 0.008195f, 0.00803f, 0.007929f, 0.007898f, 0.007904f, 0.007897f, 0.007858f, 0.007802f,
0.007743f, 0.007681f, 0.007629f, 0.007604f, 0.007591f, 0.007543f, 0.007421f, 0.00723f, 0.007026f, 0.006865f,
0.006775f, 0.00676f, 0.006808f, 0.006879f, 0.006915f, 0.006875f, 0.006755f, 0.006589f, 0.006429f, 0.006308f,
0.006243f, 0.006246f, 0.006295f, 0.006323f, 0.006276f, 0.006156f, 0.006002f, 0.005844f, 0.005717f, 0.005669f,
0.005708f, 0.005776f, 0.005804f, 0.005765f, 0.005669f, 0.005538f, 0.005407f, 0.005311f, 0.005275f, 0.005298f,
0.005348f, 0.005378f, 0.005355f, 0.005281f, 0.005183f, 0.005087f, 0.005008f, 0.004968f, 0.004979f, 0.005007f,
0.004995f, 0.004926f, 0.00482f, 0.00469f, 0.004562f, 0.004485f, 0.004499f, 0.004575f, 0.004644f, 0.00466f,
0.004607f, 0.004501f, 0.004381f, 0.00429f, 0.004256f, 0.004286f, 0.004355f, 0.004396f, 0.004357f, 0.004241f,
0.004081f, 0.003902f, 0.00374f, 0.003648f, 0.003661f, 0.003752f, 0.003857f, 0.003928f, 0.00394f, 0.003884f,
0.003764f, 0.003621f, 0.003509f, 0.003455f, 0.003431f, 0.00339f, 0.003308f, 0.003199f, 0.003096f, 0.00302f,
0.002983f, 0.003f, 0.003069f, 0.003137f, 0.003134f, 0.003057f, 0.002941f, 0.002803f, 0.002658f, 0.002548f,
0.002513f, 0.002544f, 0.002586f, 0.002589f, 0.002532f, 0.002422f, 0.002281f, 0.002136f, 0.00203f, 0.002013f,
0.002083f, 0.002179f, 0.002226f, 0.002192f, 0.00209f, 0.001939f, 0.001766f, 0.001617f, 0.001543f, 0.001541f,
0.001553f, 0.001534f, 0.001487f, 0.001421f, 0.00132f, 0.001193f, 0.001091f, 0.00106f, 0.001093f, 0.00114f,
0.001152f, 0.001113f, 0.00103f, 0.000902f, 0.000743f, 0.000604f, 0.000543f, 0.000548f, 0.000553f, 0.000516f,
0.000445f, 0.000358f, 0.00026f, 0.000169f, 0.000123f, 0.000143f, 0.000193f, 0.000205f, 0.000152f, 0.000053f,
-0.000077f, -0.000244f, -0.00042f, -0.000542f, -0.000564f, -0.000504f, -0.000428f, -0.000385f, -0.000392f, -0.000454f,
-0.00058f, -0.000747f, -0.000878f, -0.000913f, -0.000886f, -0.000872f, -0.000901f, -0.000954f, -0.001033f, -0.001144f,
-0.001259f, -0.001323f, -0.001316f, -0.001279f, -0.001264f, -0.001281f, -0.001314f, -0.001369f, -0.001461f, -0.001576f,
-0.001665f, -0.001688f, -0.001665f, -0.001654f, -0.001679f, -0.001715f, -0.001763f, -0.001846f, -0.001942f, -0.00198f,
-0.001933f, -0.001868f, -0.001863f, -0.001926f, -0.002031f, -0.002165f, -0.002311f, -0.002428f, -0.00247f, -0.002428f,
-0.002341f, -0.002262f, -0.00221f, -0.002182f, -0.002198f, -0.002295f, -0.002447f, -0.002571f, -0.002617f, -0.002617f,
-0.002614f, -0.002609f, -0.002602f, -0.002632f, -0.002726f, -0.002843f, -0.002908f, -0.002889f, -0.002823f, -0.002762f,
-0.002723f, -0.002701f, -0.002703f, -0.002745f, -0.002815f, -0.002874f, -0.002909f, -0.002955f, -0.003037f, -0.00312f,
-0.003166f, -0.003194f, -0.003235f, -0.003259f, -0.003212f, -0.003089f, -0.002954f, -0.002863f, -0.002828f, -0.002851f,
-0.002945f, -0.003106f, -0.003275f, -0.003372f, -0.003368f, -0.003308f, -0.003251f, -0.003217f, -0.003197f, -0.003204f,
-0.003245f, -0.003291f, -0.003299f, -0.003267f, -0.003236f, -0.003233f, -0.003236f, -0.003231f, -0.003244f, -0.0033f,
-0.003378f, -0.003425f, -0.003425f, -0.003397f, -0.003368f, -0.003341f, -0.003317f, -0.003316f, -0.003347f, -0.003378f,
-0.003365f, -0.003313f, -0.003283f, -0.003315f, -0.003385f, -0.003457f, -0.003519f, -0.003562f, -0.003558f, -0.003485f,
-0.003374f, -0.003289f, -0.003257f, -0.003262f, -0.003292f, -0.00336f, -0.003454f, -0.003532f, -0.00355f, -0.003501f,
-0.003419f, -0.003347f, -0.003304f, -0.003296f, -0.003336f, -0.003422f, -0.003506f, -0.003521f, -0.003451f, -0.003355f,
-0.003291f, -0.003268f, -0.003271f, -0.003305f, -0.003366f, -0.00342f, -0.00344f, -0.003437f, -0.003438f, -0.00344f,
-0.003418f, -0.003368f, -0.003309f, -0.003259f, -0.003221f, -0.00319f, -0.003164f, -0.003161f, -0.003196f, -0.00326f,
-0.003335f, -0.003417f, -0.003496f, -0.003525f, -0.003465f, -0.003335f, -0.003199f, -0.003107f, -0.003073f, -0.003093f,
-0.003145f, -0.0032f, -0.003231f, -0.003222f, -0.003184f, -0.003149f, -0.003145f, -0.003166f, -0.003195f, -0.003231f,
-0.003283f, -0.003325f, -0.003315f, -0.003241f, -0.003131f, -0.003016f, -0.002921f, -0.002877f, -0.002902f, -0.002977f,
-0.003056f, -0.003111f, -0.003134f, -0.003136f, -0.003136f, -0.003146f, -0.003158f, -0.003146f, -0.003097f, -0.003013f,
-0.00291f, -0.002818f, -0.002782f, -0.002809f, -0.002866f, -0.002917f, -0.002954f, -0.002976f, -0.002974f, -0.002945f,
-0.002899f, -0.002853f, -0.002822f, -0.002817f, -0.002842f, -0.002887f, -0.002925f, -0.002923f, -0.002865f, -0.002764f,
-0.002656f, -0.002578f, -0.002556f, -0.00259f, -0.002654f, -0.002716f, -0.002755f, -0.002766f, -0.002755f, -0.002734f,
-0.002706f, -0.002667f, -0.002621f, -0.002588f, -0.002576f, -0.002578f, -0.002585f, -0.002588f, -0.002582f, -0.002565f,
-0.00254f, -0.002519f, -0.002513f, -0.002513f, -0.002506f, -0.002483f, -0.00245f, -0.002418f, -0.002404f, -0.002417f,
-0.00245f, -0.002479f, -0.002481f, -0.002447f, -0.002383f, -0.002321f, -0.002289f, -0.002286f, -0.002294f, -0.00232f,
-0.002356f, -0.002371f, -0.002353f, -0.002316f, -0.002268f, -0.002201f, -0.002119f, -0.002055f, -0.002038f, -0.002072f,
-0.002144f, -0.002223f, -0.002278f, -0.002296f, -0.00228f, -0.002233f, -0.002162f, -0.00209f, -0.002026f, -0.001965f,
-0.001902f, -0.001863f, -0.001883f, -0.001956f, -0.002035f, -0.002085f, -0.002106f, -0.002096f, -0.002041f, -0.001957f,
-0.001884f, -0.001839f, -0.001821f, -0.001825f, -0.001842f, -0.001866f, -0.001891f, -0.001898f, -0.001863f, -0.001791f,
-0.001722f, -0.001686f, -0.001677f, -0.001695f, -0.001758f, -0.001844f, -0.00189f, -0.001864f, -0.001787f, -0.001702f,
-0.001633f, -0.001579f, -0.001539f, -0.001527f, -0.001546f, -0.001579f, -0.001605f, -0.001626f, -0.00165f, -0.001671f,
-0.001665f, -0.001622f, -0.001569f, -0.001533f, -0.001502f, -0.001451f, -0.00139f, -0.001362f, -0.00138f, -0.001417f,
-0.001459f, -0.00151f, -0.001543f, -0.001513f,
};


//R4.00 Orangutan
const float TIR14[1024] = {
0.0f, -0.0372f, -0.137191f, -0.269058f, -0.317277f, -0.185249f, 0.114513f, 0.497866f, 0.832163f, 1.0f,
0.962723f, 0.716184f, 0.308352f, -0.144055f, -0.507285f, -0.692148f, -0.693214f, -0.562629f, -0.378616f, -0.212437f,
-0.115069f, -0.103946f, -0.154411f, -0.223779f, -0.271275f, -0.278043f, -0.242311f, -0.176476f, -0.10149f, -0.037678f,
-0.000499f, 0.009645f, -0.000286f, -0.022218f, -0.054214f, -0.091956f, -0.125015f, -0.147561f, -0.159701f, -0.166134f,
-0.16779f, -0.165708f, -0.160607f, -0.154978f, -0.147609f, -0.136314f, -0.120298f, -0.09991f, -0.077229f, -0.052885f,
-0.031053f, -0.014225f, -0.004489f, -0.001577f, -0.005578f, -0.016289f, -0.032555f, -0.053033f, -0.074068f, -0.093108f,
-0.10715f, -0.115449f, -0.116742f, -0.11167f, -0.101604f, -0.089323f, -0.077174f, -0.065999f, -0.056478f, -0.048567f,
-0.042771f, -0.038098f, -0.035496f, -0.035083f, -0.037934f, -0.044145f, -0.052045f, -0.060906f, -0.068946f, -0.075656f,
-0.078792f, -0.079167f, -0.076659f, -0.071598f, -0.064071f, -0.055156f, -0.045441f, -0.035447f, -0.026259f, -0.01841f,
-0.012167f, -0.007687f, -0.004711f, -0.002851f, -0.002225f, -0.003103f, -0.005417f, -0.009591f, -0.015373f, -0.022979f,
-0.031218f, -0.04002f, -0.048447f, -0.055736f, -0.061281f, -0.0641f, -0.064101f, -0.060733f, -0.05423f, -0.045139f,
-0.034949f, -0.024284f, -0.014378f, -0.006016f, 0.001093f, 0.007208f, 0.013144f, 0.018915f, 0.025494f, 0.033306f,
0.042019f, 0.050415f, 0.058561f, 0.065531f, 0.070999f, 0.074443f, 0.076954f, 0.07862f, 0.079827f, 0.080814f,
0.081622f, 0.081806f, 0.080592f, 0.077825f, 0.073814f, 0.069818f, 0.066304f, 0.063575f, 0.06203f, 0.061347f,
0.060982f, 0.06098f, 0.061161f, 0.061495f, 0.06201f, 0.063055f, 0.065189f, 0.067619f, 0.070145f, 0.073111f,
0.075847f, 0.078497f, 0.081213f, 0.083415f, 0.085642f, 0.086931f, 0.087612f, 0.087933f, 0.088605f, 0.08899f,
0.089412f, 0.089978f, 0.090866f, 0.091617f, 0.092441f, 0.093254f, 0.094359f, 0.095558f, 0.096614f, 0.09784f,
0.098591f, 0.098951f, 0.09884f, 0.098795f, 0.098605f, 0.098173f, 0.097583f, 0.096376f, 0.094643f, 0.092759f,
0.09109f, 0.089747f, 0.088902f, 0.088105f, 0.088099f, 0.087915f, 0.087582f, 0.086629f, 0.085913f, 0.085454f,
0.08524f, 0.085526f, 0.086116f, 0.086638f, 0.086358f, 0.086111f, 0.085704f, 0.085801f, 0.085721f, 0.086097f,
0.086643f, 0.087182f, 0.087456f, 0.087457f, 0.087585f, 0.087342f, 0.087293f, 0.087358f, 0.087306f, 0.08671f,
0.086097f, 0.085399f, 0.084449f, 0.08317f, 0.08176f, 0.080195f, 0.077869f, 0.075147f, 0.072567f, 0.070256f,
0.067975f, 0.065621f, 0.063626f, 0.061621f, 0.059233f, 0.056729f, 0.054631f, 0.052787f, 0.051573f, 0.050574f,
0.049853f, 0.048914f, 0.047496f, 0.045941f, 0.044515f, 0.043121f, 0.042016f, 0.041461f, 0.041189f, 0.040408f,
0.03939f, 0.037957f, 0.036441f, 0.034747f, 0.033136f, 0.032054f, 0.031213f, 0.029899f, 0.028137f, 0.026263f,
0.024545f, 0.022519f, 0.020192f, 0.0184f, 0.016377f, 0.014176f, 0.011787f, 0.009622f, 0.007514f, 0.005162f,
0.002991f, 0.001023f, -0.000937f, -0.003192f, -0.005289f, -0.007002f, -0.008695f, -0.010287f, -0.011636f, -0.012968f,
-0.014624f, -0.016519f, -0.01801f, -0.01929f, -0.020294f, -0.02125f, -0.021914f, -0.022445f, -0.023483f, -0.024714f,
-0.025755f, -0.026407f, -0.027037f, -0.027501f, -0.02747f, -0.027248f, -0.027529f, -0.027872f, -0.028193f, -0.028534f,
-0.028516f, -0.028501f, -0.028575f, -0.028929f, -0.029487f, -0.030418f, -0.03129f, -0.032294f, -0.033013f, -0.033525f,
-0.03396f, -0.034454f, -0.035034f, -0.035518f, -0.035971f, -0.036774f, -0.037184f, -0.037625f, -0.038115f, -0.038604f,
-0.038978f, -0.03914f, -0.039046f, -0.039019f, -0.039065f, -0.039079f, -0.039115f, -0.039544f, -0.039795f, -0.040127f,
-0.039917f, -0.039878f, -0.039374f, -0.03919f, -0.0391f, -0.039279f, -0.0396f, -0.03968f, -0.039628f, -0.039216f,
-0.038651f, -0.038123f, -0.037923f, -0.037913f, -0.037898f, -0.038129f, -0.038111f, -0.03791f, -0.037436f, -0.037014f,
-0.036849f, -0.037006f, -0.036879f, -0.036916f, -0.036806f, -0.036758f, -0.036295f, -0.035734f, -0.035311f, -0.034826f,
-0.03434f, -0.033762f, -0.033504f, -0.033318f, -0.032935f, -0.032482f, -0.032143f, -0.031457f, -0.030777f, -0.029972f,
-0.029139f, -0.028516f, -0.028205f, -0.027944f, -0.027557f, -0.027107f, -0.026492f, -0.025737f, -0.024973f, -0.024128f,
-0.0236f, -0.023144f, -0.022957f, -0.022721f, -0.022486f, -0.021947f, -0.021124f, -0.020285f, -0.019615f, -0.019357f,
-0.01905f, -0.018959f, -0.018841f, -0.018605f, -0.018091f, -0.017535f, -0.016995f, -0.016765f, -0.016515f, -0.016348f,
-0.016365f, -0.016273f, -0.015846f, -0.015491f, -0.015094f, -0.014654f, -0.014097f, -0.013799f, -0.01343f, -0.013226f,
-0.012811f, -0.01263f, -0.01227f, -0.011892f, -0.011076f, -0.010377f, -0.01007f, -0.009776f, -0.009253f, -0.008925f,
-0.008585f, -0.008183f, -0.007581f, -0.007189f, -0.006826f, -0.006584f, -0.006203f, -0.005984f, -0.00593f, -0.005976f,
-0.00582f, -0.00579f, -0.005945f, -0.005994f, -0.006126f, -0.006547f, -0.006875f, -0.00737f, -0.007777f, -0.008233f,
-0.008391f, -0.008638f, -0.009081f, -0.009472f, -0.00997f, -0.010216f, -0.010538f, -0.010818f, -0.010903f, -0.011096f,
-0.011306f, -0.011644f, -0.011792f, -0.011903f, -0.012149f, -0.012467f, -0.012588f, -0.01278f, -0.012805f, -0.012913f,
-0.012872f, -0.012804f, -0.012908f, -0.01312f, -0.013248f, -0.013291f, -0.013288f, -0.01318f, -0.013051f, -0.013038f,
-0.012948f, -0.013121f, -0.013062f, -0.013046f, -0.013022f, -0.013091f, -0.013042f, -0.013078f, -0.01299f, -0.012982f,
-0.012643f, -0.012492f, -0.012425f, -0.012362f, -0.012398f, -0.012438f, -0.012366f, -0.012259f, -0.012097f, -0.01204f,
-0.012039f, -0.012071f, -0.012003f, -0.011781f, -0.011768f, -0.011632f, -0.011595f, -0.011568f, -0.011463f, -0.011404f,
-0.011469f, -0.011297f, -0.011306f, -0.011102f, -0.011079f, -0.011076f, -0.010926f, -0.010786f, -0.010744f, -0.010849f,
-0.010745f, -0.010556f, -0.010478f, -0.010504f, -0.010275f, -0.010173f, -0.010226f, -0.01034f, -0.010344f, -0.010143f,
-0.009966f, -0.00999f, -0.00993f, -0.009872f, -0.009738f, -0.009878f, -0.009518f, -0.009462f, -0.00913f, -0.009174f,
-0.009086f, -0.008995f, -0.008923f, -0.008826f, -0.008822f, -0.008716f, -0.008918f, -0.008824f, -0.008852f, -0.008585f,
-0.008395f, -0.008289f, -0.008066f, -0.008085f, -0.008061f, -0.008174f, -0.007959f, -0.007753f, -0.007593f, -0.00758f,
-0.007602f, -0.007589f, -0.007588f, -0.00754f, -0.007264f, -0.007051f, -0.006879f, -0.006909f, -0.006806f, -0.006718f,
-0.006626f, -0.006653f, -0.006527f, -0.006625f, -0.006509f, -0.00642f, -0.006281f, -0.006104f, -0.005951f, -0.005937f,
-0.005885f, -0.005832f, -0.005916f, -0.00569f, -0.005648f, -0.005556f, -0.005627f, -0.00538f, -0.005228f, -0.005264f,
-0.005101f, -0.004993f, -0.00475f, -0.004836f, -0.004992f, -0.004937f, -0.004664f, -0.004567f, -0.004623f, -0.004423f,
-0.004444f, -0.004328f, -0.004284f, -0.004156f, -0.003842f, -0.003728f, -0.003783f, -0.003962f, -0.003997f, -0.003869f,
-0.003775f, -0.003534f, -0.003375f, -0.003328f, -0.003105f, -0.003233f, -0.003191f, -0.003067f, -0.002955f, -0.00296f,
-0.002927f, -0.002782f, -0.002753f, -0.002689f, -0.002521f, -0.002577f, -0.002531f, -0.002655f, -0.002358f, -0.002325f,
-0.001932f, -0.001856f, -0.001712f, -0.001835f, -0.001941f, -0.002028f, -0.001852f, -0.001656f, -0.001551f, -0.00161f,
-0.001534f, -0.001466f, -0.001532f, -0.001463f, -0.001122f, -0.000863f, -0.000833f, -0.000884f, -0.000995f, -0.000906f,
-0.000875f, -0.00082f, -0.000803f, -0.000727f, -0.000584f, -0.000615f, -0.000514f, -0.000272f, -0.000036f, 0.000051f,
-0.000076f, -0.00012f, -0.0001f, 0.000009f, 0.000118f, 0.000151f, 0.000167f, 0.000302f, 0.000259f, 0.000251f,
0.000306f, 0.000581f, 0.000473f, 0.000617f, 0.000591f, 0.000694f, 0.000864f, 0.0009f, 0.001043f, 0.000935f,
0.000966f, 0.000933f, 0.000964f, 0.001085f, 0.001353f, 0.001502f, 0.001409f, 0.001283f, 0.001258f, 0.00137f,
0.001442f, 0.001645f, 0.001767f, 0.001852f, 0.001757f, 0.001737f, 0.001715f, 0.001823f, 0.002072f, 0.002014f,
0.002201f, 0.002079f, 0.002112f, 0.002152f, 0.002184f, 0.002351f, 0.00227f, 0.002222f, 0.002286f, 0.002444f,
0.002532f, 0.002734f, 0.002733f, 0.002843f, 0.002733f, 0.002631f, 0.002735f, 0.002904f, 0.002988f, 0.002934f,
0.002922f, 0.002974f, 0.002927f, 0.002791f, 0.003011f, 0.003282f, 0.003342f, 0.003201f, 0.003217f, 0.003374f,
0.003496f, 0.003478f, 0.0034f, 0.003498f, 0.003369f, 0.003368f, 0.003397f, 0.003746f, 0.003922f, 0.00397f,
0.003923f, 0.003708f, 0.003665f, 0.00359f, 0.003694f, 0.003941f, 0.004019f, 0.004013f, 0.004095f, 0.003926f,
0.003942f, 0.003912f, 0.004123f, 0.004228f, 0.004184f, 0.004186f, 0.004253f, 0.004454f, 0.004369f, 0.00433f,
0.004423f, 0.00442f, 0.004311f, 0.004328f, 0.004452f, 0.004587f, 0.004688f, 0.004486f, 0.00445f, 0.00451f,
0.00456f, 0.004539f, 0.004738f, 0.004859f, 0.00484f, 0.004694f, 0.004599f, 0.00475f, 0.00477f, 0.004867f,
0.004902f, 0.004999f, 0.005004f, 0.004903f, 0.005042f, 0.005113f, 0.005032f, 0.004883f, 0.004813f, 0.004855f,
0.005013f, 0.005113f, 0.005283f, 0.005426f, 0.005143f, 0.00502f, 0.004909f, 0.004993f, 0.005043f, 0.005207f,
0.005277f, 0.005365f, 0.005303f, 0.005203f, 0.005343f, 0.005442f, 0.005493f, 0.005348f, 0.005238f, 0.005266f,
0.005281f, 0.005254f, 0.00542f, 0.005519f, 0.005475f, 0.005477f, 0.005301f, 0.005355f, 0.005368f, 0.005452f,
0.005579f, 0.005427f, 0.00546f, 0.005482f, 0.005569f, 0.005648f, 0.005746f, 0.005766f, 0.005517f, 0.005154f,
0.005152f, 0.00523f, 0.005466f, 0.005642f, 0.005753f, 0.005803f, 0.005701f, 0.005679f, 0.005497f, 0.00548f,
0.005434f, 0.00549f, 0.005468f, 0.005555f, 0.005698f, 0.005803f, 0.005755f, 0.005718f, 0.005721f, 0.005406f,
0.005322f, 0.005449f, 0.005579f, 0.005679f, 0.005815f, 0.005911f, 0.005579f, 0.005538f, 0.005479f, 0.005628f,
0.005572f, 0.005506f, 0.005446f, 0.005613f, 0.005531f, 0.005521f, 0.005561f, 0.005741f, 0.005606f, 0.005358f,
0.005309f, 0.005577f, 0.005702f, 0.005677f, 0.00566f, 0.005725f, 0.005533f, 0.005397f, 0.005332f, 0.00545f,
0.005487f, 0.005632f, 0.005609f, 0.005625f, 0.005594f, 0.005506f, 0.005535f, 0.005593f, 0.005476f, 0.005272f,
0.005288f, 0.005139f, 0.005322f, 0.005313f, 0.005399f, 0.005579f, 0.005339f, 0.005278f, 0.005356f, 0.005535f,
0.005458f, 0.005377f, 0.005307f, 0.005342f, 0.005169f, 0.005184f, 0.005227f, 0.005369f, 0.005354f, 0.005207f,
0.005064f, 0.004973f, 0.005075f, 0.005056f, 0.005175f, 0.005332f, 0.005326f, 0.005338f, 0.005295f, 0.005184f,
0.005024f, 0.004982f, 0.004963f, 0.00496f, 0.004858f, 0.004989f, 0.005073f, 0.005244f, 0.005032f, 0.004933f,
0.00486f, 0.004842f, 0.004774f, 0.004706f, 0.004889f, 0.005048f, 0.004941f, 0.004777f, 0.004772f, 0.004784f,
0.004736f, 0.00461f, 0.004702f, 0.004764f, 0.004674f, 0.004611f, 0.004694f, 0.004739f, 0.004815f, 0.004675f,
0.004529f, 0.004514f, 0.004486f, 0.004549f, 0.004604f, 0.004552f, 0.004524f, 0.004453f, 0.004331f, 0.004292f,
0.004333f, 0.004331f, 0.004497f, 0.004495f, 0.004276f, 0.004345f, 0.004329f, 0.004356f, 0.004217f, 0.004257f,
0.004176f, 0.004164f, 0.004112f, 0.004109f, 0.004028f, 0.004045f, 0.004046f, 0.003912f, 0.003999f, 0.003991f,
0.003976f, 0.004072f, 0.004071f, 0.004099f, 0.003948f, 0.003948f, 0.003827f, 0.003809f, 0.003785f, 0.003927f,
0.003727f, 0.003573f, 0.003544f, 0.003628f, 0.003721f, 0.003677f, 0.003576f, 0.003629f, 0.003674f, 0.003479f,
0.00348f, 0.003542f, 0.003464f, 0.003563f, 0.003405f, 0.003469f, 0.003552f, 0.003566f, 0.003458f, 0.003599f,
0.003423f, 0.003246f, 0.003218f, 0.00315f, 0.003124f, 0.003065f, 0.003225f, 0.003242f, 0.003264f, 0.003038f,
0.002992f, 0.002947f, 0.002999f, 0.002907f, 0.002867f, 0.003116f, 0.003029f, 0.002985f, 0.002835f, 0.003011f,
0.002993f, 0.002758f, 0.002686f, 0.002794f, 0.002846f, 0.002659f, 0.002671f, 0.002726f, 0.002708f, 0.00257f,
0.002562f, 0.002566f, 0.002599f, 0.002552f,
};
//{
//-0.00541f, -0.000258f, 0.01538f, 0.028466f, 0.02459f, 0.015609f, 0.020819f, 0.032253f, 0.029301f, 0.008393f,
//-0.041933f, -0.150088f, -0.283274f, -0.310597f, -0.136866f, 0.202309f, 0.598469f, 0.902857f, 1.0f, 0.872658f,
//0.539479f, 0.071455f, -0.393863f, -0.715884f, -0.817731f, -0.72096f, -0.504547f, -0.264489f, -0.076982f, 0.012223f,
//-0.001967f, -0.079324f, -0.165985f, -0.21718f, -0.217512f, -0.171442f, -0.09772f, -0.021806f, 0.03467f, 0.057693f,
//0.051116f, 0.025876f, -0.007603f, -0.047205f, -0.088353f, -0.120041f, -0.137508f, -0.142876f, -0.142841f, -0.138864f,
//-0.132289f, -0.123918f, -0.116464f, -0.108182f, -0.09649f, -0.080672f, -0.061344f, -0.040962f, -0.020058f, -0.00313f,
//0.00767f, 0.010761f, 0.007247f, -0.002444f, -0.017699f, -0.036978f, -0.058737f, -0.079014f, -0.095488f, -0.105486f,
//-0.109038f, -0.105429f, -0.096035f, -0.082779f, -0.068889f, -0.056738f, -0.046789f, -0.039357f, -0.033994f, -0.03099f,
//-0.028968f, -0.028936f, -0.030869f, -0.035853f, -0.043778f, -0.052596f, -0.061576f, -0.068864f, -0.074216f, -0.075398f,
//-0.073811f, -0.069559f, -0.063199f, -0.054915f, -0.045975f, -0.036942f, -0.028259f, -0.020986f, -0.015467f, -0.011765f,
//-0.009849f, -0.009265f, -0.009493f, -0.010655f, -0.013034f, -0.016508f, -0.021531f, -0.027751f, -0.035395f, -0.043086f,
//-0.050866f, -0.057773f, -0.06313f, -0.066479f, -0.066943f, -0.064704f, -0.05935f, -0.051361f, -0.041476f, -0.031388f,
//-0.021629f, -0.01339f, -0.007262f, -0.002612f, 0.001033f, 0.004683f, 0.008323f, 0.013025f, 0.019128f, 0.026111f,
//0.032534f, 0.038579f, 0.043267f, 0.046391f, 0.047513f, 0.048035f, 0.048043f, 0.047951f, 0.047964f, 0.048055f,
//0.047664f, 0.045929f, 0.042783f, 0.038663f, 0.035014f, 0.032226f, 0.030487f, 0.030098f, 0.030546f, 0.031148f,
//0.031975f, 0.032832f, 0.033713f, 0.034674f, 0.036122f, 0.038655f, 0.041287f, 0.043825f, 0.046706f, 0.049168f,
//0.051447f, 0.053755f, 0.055444f, 0.057196f, 0.057917f, 0.058087f, 0.058021f, 0.058517f, 0.058764f, 0.059142f,
//0.059741f, 0.060727f, 0.061535f, 0.062428f, 0.063302f, 0.0645f, 0.065767f, 0.066834f, 0.068085f, 0.068773f,
//0.069062f, 0.068895f, 0.068916f, 0.068844f, 0.068568f, 0.068191f, 0.067193f, 0.065729f, 0.064248f, 0.063137f,
//0.062454f, 0.062333f, 0.062207f, 0.062921f, 0.063302f, 0.063441f, 0.062847f, 0.062571f, 0.062591f, 0.062859f,
//0.06364f, 0.064667f, 0.065509f, 0.06538f, 0.06534f, 0.06515f, 0.06557f, 0.065757f, 0.066457f, 0.067291f,
//0.068056f, 0.068479f, 0.068596f, 0.068891f, 0.068778f, 0.068935f, 0.069233f, 0.069393f, 0.068951f, 0.068563f,
//0.068133f, 0.067467f, 0.066493f, 0.065457f, 0.064322f, 0.062398f, 0.060172f, 0.058252f, 0.05672f, 0.055246f,
//0.053703f, 0.052579f, 0.051409f, 0.049781f, 0.04805f, 0.046807f, 0.04582f, 0.045489f, 0.045283f, 0.045279f,
//0.044915f, 0.043957f, 0.042861f, 0.04194f, 0.041059f, 0.0405f, 0.040522f, 0.040767f, 0.040336f, 0.039624f,
//0.038465f, 0.037277f, 0.035942f, 0.034761f, 0.034204f, 0.033877f, 0.032953f, 0.031536f, 0.030056f, 0.02881f,
//0.027235f, 0.025371f, 0.024181f, 0.022713f, 0.02106f, 0.019224f, 0.017684f, 0.016209f, 0.01445f, 0.012917f,
//0.011606f, 0.01027f, 0.008576f, 0.007077f, 0.005999f, 0.004889f, 0.00385f, 0.003039f, 0.002184f, 0.000917f,
//-0.000615f, -0.001661f, -0.002498f, -0.003071f, -0.003659f, -0.003973f, -0.004213f, -0.005096f, -0.006186f, -0.007029f,
//-0.007436f, -0.00787f, -0.008154f, -0.00793f, -0.007584f, -0.007898f, -0.008284f, -0.00864f, -0.009016f, -0.008987f,
//-0.009002f, -0.009147f, -0.009619f, -0.010292f, -0.011342f, -0.01225f, -0.013259f, -0.013898f, -0.014305f, -0.014653f,
//-0.015095f, -0.015648f, -0.016092f, -0.016512f, -0.01734f, -0.017691f, -0.018102f, -0.018582f, -0.019065f, -0.019423f,
//-0.019558f, -0.019442f, -0.019461f, -0.019596f, -0.019708f, -0.01986f, -0.020462f, -0.020821f, -0.021263f, -0.021077f,
//-0.02114f, -0.020696f, -0.020682f, -0.020785f, -0.021187f, -0.021711f, -0.021921f, -0.021981f, -0.021649f, -0.021201f,
//-0.020852f, -0.020907f, -0.021162f, -0.021377f, -0.021844f, -0.021985f, -0.021915f, -0.021557f, -0.021306f, -0.021371f,
//-0.021787f, -0.021834f, -0.022065f, -0.022111f, -0.02223f, -0.021875f, -0.021457f, -0.02124f, -0.020967f, -0.020711f,
//-0.020363f, -0.020394f, -0.02048f, -0.020318f, -0.020079f, -0.019982f, -0.019485f, -0.019034f, -0.018466f, -0.017899f,
//-0.017596f, -0.017634f, -0.017686f, -0.017557f, -0.017345f, -0.016945f, -0.016407f, -0.015888f, -0.015299f, -0.015093f,
//-0.014945f, -0.015076f, -0.015099f, -0.015094f, -0.014723f, -0.014054f, -0.013415f, -0.013003f, -0.013061f, -0.013014f,
//-0.013183f, -0.013274f, -0.013202f, -0.012808f, -0.012397f, -0.012028f, -0.012023f, -0.011969f, -0.01199f, -0.012197f,
//-0.012242f, -0.011893f, -0.011657f, -0.011386f, -0.01108f, -0.010656f, -0.010549f, -0.010347f, -0.010328f, -0.01005f,
//-0.010044f, -0.009816f, -0.009572f, -0.00884f, -0.008299f, -0.008224f, -0.008134f, -0.007763f, -0.007622f, -0.007451f,
//-0.0072f, -0.006723f, -0.006507f, -0.006313f, -0.006246f, -0.005998f, -0.005935f, -0.006038f, -0.006218f, -0.006134f,
//-0.006191f, -0.006439f, -0.006533f, -0.006709f, -0.007193f, -0.007522f, -0.008019f, -0.008378f, -0.008778f, -0.008826f,
//-0.009001f, -0.009403f, -0.009727f, -0.010165f, -0.010301f, -0.010542f, -0.010739f, -0.010726f, -0.010863f, -0.011028f,
//-0.011341f, -0.011427f, -0.011485f, -0.011709f, -0.012009f, -0.012074f, -0.012234f, -0.012208f, -0.012297f, -0.012223f,
//-0.012142f, -0.012273f, -0.012518f, -0.01265f, -0.012682f, -0.012672f, -0.012553f, -0.012434f, -0.01246f, -0.0124f,
//-0.012642f, -0.012597f, -0.012609f, -0.012615f, -0.012726f, -0.012693f, -0.012765f, -0.012691f, -0.012718f, -0.01237f,
//-0.012275f, -0.012277f, -0.012276f, -0.012382f, -0.012475f, -0.01243f, -0.01235f, -0.012217f, -0.012213f, -0.012268f,
//-0.012351f, -0.012309f, -0.012099f, -0.012144f, -0.012042f, -0.012058f, -0.012079f, -0.012005f, -0.011988f, -0.012109f,
//-0.011946f, -0.012004f, -0.011812f, -0.011842f, -0.011886f, -0.011756f, -0.011648f, -0.011658f, -0.011824f, -0.011734f,
//-0.011556f, -0.01152f, -0.011599f, -0.011378f, -0.011319f, -0.011436f, -0.011601f, -0.01162f, -0.011407f, -0.011244f,
//-0.011322f, -0.011291f, -0.011261f, -0.011145f, -0.011347f, -0.010958f, -0.010953f, -0.010628f, -0.010756f, -0.01071f,
//-0.010657f, -0.010623f, -0.010558f, -0.010599f, -0.010513f, -0.010779f, -0.010677f, -0.010724f, -0.010431f, -0.010257f,
//-0.01019f, -0.00999f, -0.010076f, -0.010093f, -0.010254f, -0.010023f, -0.009826f, -0.009695f, -0.009736f, -0.009801f,
//-0.009813f, -0.009832f, -0.009792f, -0.009497f, -0.009301f, -0.009164f, -0.00926f, -0.009183f, -0.009123f, -0.009057f,
//-0.009125f, -0.009005f, -0.009145f, -0.009023f, -0.008942f, -0.008808f, -0.00864f, -0.008511f, -0.008542f, -0.008517f,
//-0.008487f, -0.008606f, -0.008357f, -0.008339f, -0.00826f, -0.008366f, -0.008097f, -0.007959f, -0.008039f, -0.007878f,
//-0.007789f, -0.007549f, -0.007698f, -0.007897f, -0.007829f, -0.007522f, -0.007443f, -0.007538f, -0.007324f, -0.007379f,
//-0.007263f, -0.007236f, -0.007109f, -0.006781f, -0.006705f, -0.006816f, -0.007041f, -0.007072f, -0.006913f, -0.00681f,
//-0.006548f, -0.006402f, -0.006388f, -0.006165f, -0.006354f, -0.006318f, -0.006188f, -0.00608f, -0.006108f, -0.006082f,
//-0.005925f, -0.005911f, -0.005852f, -0.005675f, -0.005763f, -0.005718f, -0.005863f, -0.005513f, -0.005496f, -0.005068f,
//-0.005036f, -0.004916f, -0.005096f, -0.005227f, -0.005315f, -0.005093f, -0.004871f, -0.004773f, -0.004861f, -0.004778f,
//-0.004707f, -0.00479f, -0.004703f, -0.004317f, -0.00406f, -0.004078f, -0.00417f, -0.004308f, -0.004197f, -0.00416f,
//-0.004095f, -0.004075f, -0.003985f, -0.003825f, -0.003872f, -0.003758f, -0.003492f, -0.003254f, -0.003199f, -0.003377f,
//-0.003431f, -0.003399f, -0.003267f, -0.003145f, -0.003114f, -0.0031f, -0.002946f, -0.003004f, -0.003008f, -0.002936f,
//-0.002619f, -0.002764f, -0.002598f, -0.002637f, -0.002518f, -0.002331f, -0.002308f, -0.002158f, -0.002298f, -0.002257f,
//-0.002287f, -0.002237f, -0.002087f, -0.001784f, -0.001641f, -0.001776f, -0.001922f, -0.00193f, -0.00178f, -0.001689f,
//-0.001457f, -0.001335f, -0.001259f, -0.001383f, -0.001399f, -0.001411f, -0.00127f, -0.000983f, -0.001068f, -0.000857f,
//-0.00101f, -0.000964f, -0.000908f, -0.000864f, -0.000666f, -0.000765f, -0.000808f, -0.000715f, -0.000523f, -0.000427f,
//-0.000206f, -0.00023f, -0.000115f, -0.000251f, -0.000356f, -0.000211f, -0.000008f, 0.000082f, 0.000015f, 0.00001f,
//0.000083f, 0.000041f, -0.000092f, 0.000193f, 0.000506f, 0.00055f, 0.000376f, 0.000406f, 0.000597f, 0.000732f,
//0.000702f, 0.000615f, 0.000744f, 0.000606f, 0.000633f, 0.000692f, 0.001107f, 0.001284f, 0.00131f, 0.001237f,
//0.000993f, 0.000977f, 0.000927f, 0.001085f, 0.001386f, 0.001466f, 0.001452f, 0.001546f, 0.001352f, 0.001397f,
//0.001386f, 0.00165f, 0.001768f, 0.001713f, 0.001722f, 0.00181f, 0.002042f, 0.001933f, 0.001897f, 0.002019f,
//0.002022f, 0.001912f, 0.001959f, 0.002123f, 0.002285f, 0.002394f, 0.002159f, 0.002143f, 0.002239f, 0.002315f,
//0.002305f, 0.002548f, 0.00268f, 0.002648f, 0.002483f, 0.002401f, 0.002607f, 0.002642f, 0.002764f, 0.002808f,
//0.002921f, 0.002925f, 0.002815f, 0.002994f, 0.003078f, 0.002987f, 0.002835f, 0.002793f, 0.002881f, 0.003089f,
//0.00321f, 0.003401f, 0.003545f, 0.003204f, 0.003091f, 0.003005f, 0.003146f, 0.003232f, 0.003437f, 0.003516f,
//0.003613f, 0.003536f, 0.003432f, 0.003614f, 0.003732f, 0.003787f, 0.003621f, 0.00352f, 0.003586f, 0.003631f,
//0.003623f, 0.003835f, 0.00395f, 0.003896f, 0.003907f, 0.003719f, 0.003814f, 0.003853f, 0.003968f, 0.004121f,
//0.003946f, 0.004005f, 0.004048f, 0.00416f, 0.004254f, 0.004363f, 0.004378f, 0.004096f, 0.003722f, 0.003793f,
//0.003939f, 0.004241f, 0.004442f, 0.004551f, 0.004588f, 0.004458f, 0.004441f, 0.004248f, 0.004266f, 0.004247f,
//0.004343f, 0.00434f, 0.004462f, 0.004633f, 0.004746f, 0.00468f, 0.004641f, 0.004655f, 0.004312f, 0.00427f,
//0.004464f, 0.004636f, 0.004755f, 0.004906f, 0.004999f, 0.004608f, 0.004595f, 0.004561f, 0.004764f, 0.004712f,
//0.004656f, 0.004614f, 0.004832f, 0.004745f, 0.004751f, 0.004814f, 0.005029f, 0.004867f, 0.004602f, 0.004591f,
//0.004934f, 0.005075f, 0.005036f, 0.005016f, 0.005095f, 0.004879f, 0.004752f, 0.004719f, 0.004892f, 0.004951f,
//0.005126f, 0.005094f, 0.005115f, 0.005083f, 0.004994f, 0.005048f, 0.005128f, 0.005004f, 0.004797f, 0.00486f,
//0.004725f, 0.004977f, 0.004979f, 0.005089f, 0.005294f, 0.005006f, 0.004958f, 0.005071f, 0.005284f, 0.005186f,
//0.0051f, 0.005038f, 0.005101f, 0.004922f, 0.004973f, 0.005047f, 0.005223f, 0.005203f, 0.005041f, 0.004902f,
//0.004835f, 0.00499f, 0.004986f, 0.005139f, 0.005316f, 0.005293f, 0.005299f, 0.005245f, 0.005125f, 0.004964f,
//0.004953f, 0.004965f, 0.004989f, 0.004897f, 0.005076f, 0.005178f, 0.005368f, 0.005109f, 0.005012f, 0.004954f,
//0.004962f, 0.00491f, 0.00486f, 0.005097f, 0.005277f, 0.005138f, 0.004957f, 0.004976f, 0.00501f, 0.00497f,
//0.004845f, 0.00498f, 0.00506f, 0.004962f, 0.004905f, 0.005019f, 0.005074f, 0.00516f, 0.004995f, 0.004843f,
//0.004856f, 0.004848f, 0.004941f, 0.005012f, 0.004955f, 0.004932f, 0.004863f, 0.004743f, 0.004728f, 0.004801f,
//0.004814f, 0.005012f, 0.005f, 0.004747f, 0.004848f, 0.00484f, 0.004881f, 0.004728f, 0.004795f, 0.004715f,
//0.00472f, 0.004678f, 0.004693f, 0.004616f, 0.004655f, 0.004671f, 0.004529f, 0.004653f, 0.00465f, 0.004641f,
//0.004756f, 0.004749f, 0.004778f, 0.004602f, 0.004618f, 0.004492f, 0.004496f, 0.004488f, 0.004666f, 0.004436f,
//0.004284f, 0.004286f, 0.004409f, 0.004524f, 0.00447f, 0.004359f, 0.004434f, 0.004488f, 0.004267f, 0.004289f,
//0.004376f, 0.004292f, 0.004416f, 0.004234f, 0.004323f, 0.004421f, 0.004429f, 0.004301f, 0.004469f, 0.00426f,
//0.004074f, 0.004073f, 0.004023f, 0.00402f, 0.003974f, 0.004177f, 0.004193f, 0.004212f, 0.00395f, 0.003922f,
//0.003893f, 0.003971f, 0.003875f, 0.003846f, 0.004143f, 0.004025f, 0.003972f, 0.003805f, 0.004024f, 0.003994f,
//0.003726f, 0.00367f, 0.003818f, 0.003881f,
//};

//R4.00 JoSox
const float TIR15[1024] = {
0.009252f, 0.010048f, 0.012522f, 0.015166f, 0.017313f, 0.018418f, 0.018557f, 0.018247f, 0.018406f, 0.019898f,
0.022612f, 0.026836f, 0.031387f, 0.036314f, 0.040943f, 0.044385f, 0.045984f, 0.044329f, 0.040313f, 0.034197f,
0.027351f, 0.021539f, 0.018135f, 0.018654f, 0.023239f, 0.030778f, 0.038174f, 0.042469f, 0.040597f, 0.032406f,
0.019764f, 0.005664f, -0.006588f, -0.015183f, -0.018073f, -0.015028f, -0.007641f, 0.001242f, 0.009716f, 0.018802f,
0.027508f, 0.034305f, 0.035468f, 0.031847f, 0.024012f, 0.011153f, -0.000471f, -0.005944f, 0.005217f, 0.0467f,
0.141793f, 0.330399f, 0.605523f, 0.875829f, 1.0f, 0.870481f, 0.49308f, -0.010654f, -0.479981f, -0.79865f,
-0.92917f, -0.894792f, -0.733478f, -0.505046f, -0.281786f, -0.123205f, -0.044428f, -0.005654f, 0.023949f, 0.051468f,
0.059313f, 0.046374f, 0.031134f, 0.01665f, 0.004142f, -0.015421f, -0.027792f, -0.031339f, -0.037883f, -0.058671f,
-0.095498f, -0.125071f, -0.148427f, -0.16438f, -0.18188f, -0.190487f, -0.182316f, -0.17019f, -0.159681f, -0.159916f,
-0.151329f, -0.137295f, -0.119959f, -0.104108f, -0.088343f, -0.063768f, -0.048111f, -0.043407f, -0.058134f, -0.075475f,
-0.092857f, -0.113443f, -0.132137f, -0.148634f, -0.149181f, -0.147393f, -0.142836f, -0.137903f, -0.124523f, -0.101194f,
-0.081153f, -0.062541f, -0.05058f, -0.037205f, -0.033065f, -0.038643f, -0.048553f, -0.055408f, -0.055936f, -0.060424f,
-0.064554f, -0.067949f, -0.064315f, -0.061255f, -0.061154f, -0.058801f, -0.051816f, -0.041126f, -0.037091f, -0.03552f,
-0.034792f, -0.032269f, -0.035934f, -0.045646f, -0.052901f, -0.053842f, -0.051034f, -0.051786f, -0.051067f, -0.046804f,
-0.041272f, -0.043199f, -0.050588f, -0.055009f, -0.054813f, -0.056435f, -0.064451f, -0.07055f, -0.072493f, -0.074087f,
-0.081675f, -0.086593f, -0.079155f, -0.062164f, -0.044729f, -0.029993f, -0.009656f, 0.009154f, 0.016957f, 0.012577f,
0.011667f, 0.018792f, 0.023621f, 0.022772f, 0.023084f, 0.032072f, 0.038481f, 0.03749f, 0.036302f, 0.042935f,
0.049816f, 0.047345f, 0.039985f, 0.036796f, 0.036062f, 0.029785f, 0.022803f, 0.023613f, 0.030092f, 0.032105f,
0.029546f, 0.031456f, 0.036693f, 0.038279f, 0.032239f, 0.028115f, 0.027951f, 0.027768f, 0.025652f, 0.026315f,
0.033545f, 0.041121f, 0.044246f, 0.045097f, 0.047995f, 0.052717f, 0.056336f, 0.060563f, 0.067474f, 0.074109f,
0.076814f, 0.074358f, 0.072481f, 0.072768f, 0.073088f, 0.073269f, 0.071589f, 0.071456f, 0.067108f, 0.059872f,
0.050368f, 0.041914f, 0.03513f, 0.027783f, 0.024551f, 0.023997f, 0.028475f, 0.031182f, 0.032855f, 0.032769f,
0.031156f, 0.028636f, 0.02354f, 0.022933f, 0.023873f, 0.028383f, 0.031386f, 0.035821f, 0.041604f, 0.046688f,
0.05105f, 0.052721f, 0.056163f, 0.05933f, 0.063366f, 0.066893f, 0.071926f, 0.079143f, 0.084177f, 0.086615f,
0.084746f, 0.083152f, 0.081611f, 0.081385f, 0.081579f, 0.082922f, 0.085631f, 0.087229f, 0.086569f, 0.082502f,
0.077346f, 0.070677f, 0.064237f, 0.05807f, 0.05386f, 0.051271f, 0.049392f, 0.049011f, 0.050906f, 0.055742f,
0.061007f, 0.065417f, 0.068498f, 0.071868f, 0.074354f, 0.073786f, 0.069504f, 0.063707f, 0.058295f, 0.053482f,
0.050508f, 0.049718f, 0.052307f, 0.056093f, 0.060295f, 0.063996f, 0.067378f, 0.069338f, 0.068808f, 0.066614f,
0.063247f, 0.059347f, 0.052547f, 0.044855f, 0.036527f, 0.029615f, 0.024651f, 0.022698f, 0.025352f, 0.031028f,
0.037564f, 0.040862f, 0.041643f, 0.039882f, 0.036685f, 0.032579f, 0.028722f, 0.026784f, 0.025445f, 0.02458f,
0.023336f, 0.023559f, 0.024675f, 0.025624f, 0.025496f, 0.024028f, 0.023139f, 0.020221f, 0.017623f, 0.015178f,
0.01536f, 0.017891f, 0.02116f, 0.025471f, 0.029622f, 0.033787f, 0.035591f, 0.035699f, 0.034465f, 0.033181f,
0.031236f, 0.028703f, 0.027774f, 0.027367f, 0.027742f, 0.026967f, 0.025349f, 0.023402f, 0.020875f, 0.018059f,
0.014412f, 0.011228f, 0.007937f, 0.004259f, 0.000914f, -0.001418f, -0.001935f, -0.001465f, -0.000505f, 0.000919f,
0.002349f, 0.003494f, 0.003611f, 0.003063f, 0.002836f, 0.00234f, 0.001878f, 0.001557f, 0.001569f, 0.001584f,
0.001479f, 0.001095f, 0.000813f, 0.000698f, 0.000428f, 0.000519f, 0.000176f, 0.000012f, -0.000543f, -0.001445f,
-0.002059f, -0.002439f, -0.002481f, -0.002838f, -0.00291f, -0.003371f, -0.003854f, -0.004657f, -0.005216f, -0.005804f,
-0.006363f, -0.00695f, -0.007884f, -0.008294f, -0.009012f, -0.009476f, -0.009741f, -0.009565f, -0.008785f, -0.008444f,
-0.007925f, -0.007728f, -0.006769f, -0.006319f, -0.005646f, -0.004998f, -0.004322f, -0.003807f, -0.003751f, -0.003094f,
-0.002566f, -0.001671f, -0.001329f, -0.001108f, -0.000836f, -0.001156f, -0.001564f, -0.00217f, -0.002246f, -0.002634f,
-0.002859f, -0.003337f, -0.003766f, -0.004035f, -0.004854f, -0.005456f, -0.005896f, -0.006056f, -0.006542f, -0.007103f,
-0.00789f, -0.008433f, -0.009214f, -0.009912f, -0.010251f, -0.010375f, -0.009957f, -0.010085f, -0.010062f, -0.010489f,
-0.010566f, -0.01036f, -0.010033f, -0.009645f, -0.009424f, -0.009058f, -0.00922f, -0.009185f, -0.009006f, -0.008412f,
-0.007726f, -0.00728f, -0.007004f, -0.007005f, -0.007143f, -0.007686f, -0.00786f, -0.00829f, -0.00808f, -0.008335f,
-0.008635f, -0.009002f, -0.009217f, -0.009106f, -0.009119f, -0.009131f, -0.008979f, -0.008951f, -0.009283f, -0.00971f,
-0.009802f, -0.009896f, -0.00937f, -0.009222f, -0.008961f, -0.008876f, -0.0085f, -0.008424f, -0.008178f, -0.008008f,
-0.007538f, -0.007406f, -0.007606f, -0.007607f, -0.007804f, -0.007818f, -0.008036f, -0.008185f, -0.008396f, -0.008599f,
-0.008727f, -0.00924f, -0.009443f, -0.00987f, -0.009832f, -0.010242f, -0.010317f, -0.010439f, -0.010623f, -0.010787f,
-0.011225f, -0.01129f, -0.011621f, -0.01154f, -0.011678f, -0.011853f, -0.011812f, -0.012043f, -0.011927f, -0.012351f,
-0.012316f, -0.01265f, -0.012611f, -0.013014f, -0.013065f, -0.01321f, -0.013163f, -0.013164f, -0.013243f, -0.013131f,
-0.013327f, -0.013212f, -0.01325f, -0.013564f, -0.013563f, -0.013621f, -0.013647f, -0.014112f, -0.01409f, -0.014176f,
-0.013926f, -0.014051f, -0.013943f, -0.014043f, -0.013894f, -0.014172f, -0.014494f, -0.014376f, -0.014553f, -0.014497f,
-0.014553f, -0.014612f, -0.014323f, -0.014319f, -0.014315f, -0.014633f, -0.014677f, -0.014672f, -0.014858f, -0.015087f,
-0.01492f, -0.014979f, -0.014806f, -0.015081f, -0.015084f, -0.015032f, -0.014954f, -0.014956f, -0.01509f, -0.014838f,
-0.015062f, -0.014901f, -0.015208f, -0.015208f, -0.015173f, -0.015284f, -0.015297f, -0.015459f, -0.015204f, -0.015321f,
-0.015165f, -0.015386f, -0.015231f, -0.015244f, -0.01529f, -0.015299f, -0.015322f, -0.015174f, -0.015102f, -0.015336f,
-0.015504f, -0.015622f, -0.015412f, -0.015426f, -0.015457f, -0.015281f, -0.015163f, -0.015131f, -0.015178f, -0.01535f,
-0.015289f, -0.015406f, -0.01551f, -0.01564f, -0.015393f, -0.015415f, -0.015206f, -0.015113f, -0.015075f, -0.015062f,
-0.015137f, -0.015082f, -0.015188f, -0.015007f, -0.015022f, -0.01509f, -0.015286f, -0.015358f, -0.015115f, -0.015104f,
-0.015007f, -0.014833f, -0.014807f, -0.014794f, -0.014746f, -0.014873f, -0.014802f, -0.014934f, -0.014774f, -0.014936f,
-0.014794f, -0.014671f, -0.01453f, -0.01457f, -0.014514f, -0.014516f, -0.01445f, -0.014464f, -0.014497f, -0.01449f,
-0.014095f, -0.014299f, -0.014207f, -0.014293f, -0.014273f, -0.014206f, -0.014218f, -0.014017f, -0.014089f, -0.013935f,
-0.013788f, -0.013851f, -0.013837f, -0.013795f, -0.013779f, -0.013703f, -0.013891f, -0.013851f, -0.013637f, -0.013586f,
-0.013462f, -0.01345f, -0.013148f, -0.013241f, -0.013141f, -0.013117f, -0.013087f, -0.012894f, -0.013052f, -0.012957f,
-0.013147f, -0.013014f, -0.01299f, -0.01281f, -0.012594f, -0.012501f, -0.012309f, -0.012298f, -0.01232f, -0.012502f,
-0.012369f, -0.012494f, -0.012555f, -0.012438f, -0.012281f, -0.012226f, -0.011989f, -0.011797f, -0.011782f, -0.011773f,
-0.011694f, -0.011739f, -0.011595f, -0.01161f, -0.011309f, -0.011494f, -0.011279f, -0.011396f, -0.011176f, -0.011242f,
-0.011113f, -0.011051f, -0.010855f, -0.010837f, -0.010841f, -0.010742f, -0.010779f, -0.010591f, -0.010518f, -0.01049f,
-0.010169f, -0.010344f, -0.010238f, -0.0103f, -0.009977f, -0.010218f, -0.009983f, -0.010062f, -0.009892f, -0.009642f,
-0.00968f, -0.009505f, -0.009628f, -0.009589f, -0.00957f, -0.009445f, -0.009445f, -0.009268f, -0.009187f, -0.008848f,
-0.008827f, -0.008787f, -0.008631f, -0.008637f, -0.008581f, -0.008703f, -0.008601f, -0.008675f, -0.008552f, -0.008272f,
-0.008312f, -0.007942f, -0.008093f, -0.007833f, -0.007864f, -0.007795f, -0.007711f, -0.007701f, -0.007545f, -0.007696f,
-0.007562f, -0.007558f, -0.007378f, -0.007284f, -0.007057f, -0.006907f, -0.006889f, -0.006692f, -0.006883f, -0.006744f,
-0.00687f, -0.006701f, -0.006788f, -0.006645f, -0.006301f, -0.006423f, -0.006165f, -0.006095f, -0.005873f, -0.005996f,
-0.005915f, -0.005935f, -0.00577f, -0.005522f, -0.005561f, -0.0054f, -0.005472f, -0.005407f, -0.005472f, -0.005374f,
-0.005245f, -0.005278f, -0.00481f, -0.004885f, -0.004623f, -0.004693f, -0.004462f, -0.004416f, -0.004491f, -0.004567f,
-0.004564f, -0.004423f, -0.004434f, -0.004175f, -0.004208f, -0.003948f, -0.003923f, -0.003784f, -0.003671f, -0.003621f,
-0.003391f, -0.003478f, -0.003373f, -0.003613f, -0.003321f, -0.003395f, -0.003343f, -0.003224f, -0.003017f, -0.00286f,
-0.002807f, -0.002538f, -0.002685f, -0.00248f, -0.002639f, -0.002664f, -0.00255f, -0.002531f, -0.00224f, -0.002316f,
-0.002068f, -0.001932f, -0.001811f, -0.001884f, -0.001768f, -0.001724f, -0.001759f, -0.001436f, -0.001642f, -0.00152f,
-0.001568f, -0.001296f, -0.001325f, -0.001184f, -0.001235f, -0.001062f, -0.000849f, -0.000986f, -0.000726f, -0.000849f,
-0.000631f, -0.000738f, -0.000632f, -0.000566f, -0.000637f, -0.000292f, -0.000404f, -0.000307f, -0.000315f, -0.000085f,
0.0f, -0.000033f, 0.000172f, 0.000133f, 0.000524f, 0.000286f, 0.000528f, 0.000351f, 0.000603f, 0.000473f,
0.000443f, 0.000594f, 0.000601f, 0.001007f, 0.000733f, 0.001036f, 0.001047f, 0.001231f, 0.001068f, 0.001029f,
0.001132f, 0.001079f, 0.001312f, 0.001227f, 0.001561f, 0.001476f, 0.001719f, 0.00175f, 0.001818f, 0.001861f,
0.001921f, 0.002045f, 0.001903f, 0.001825f, 0.001825f, 0.001875f, 0.002044f, 0.002042f, 0.002335f, 0.002382f,
0.00262f, 0.002573f, 0.002604f, 0.002643f, 0.002719f, 0.002595f, 0.002549f, 0.002508f, 0.002807f, 0.002822f,
0.002981f, 0.002962f, 0.003173f, 0.003134f, 0.003024f, 0.003026f, 0.003024f, 0.003473f, 0.00327f, 0.003503f,
0.003406f, 0.003585f, 0.003572f, 0.003434f, 0.003628f, 0.003402f, 0.00372f, 0.003498f, 0.003832f, 0.003731f,
0.00396f, 0.004011f, 0.003923f, 0.004013f, 0.003845f, 0.004135f, 0.00399f, 0.004171f, 0.004147f, 0.00428f,
0.004441f, 0.004283f, 0.004397f, 0.004526f, 0.004754f, 0.004556f, 0.004679f, 0.004425f, 0.00459f, 0.004545f,
0.004465f, 0.004613f, 0.004634f, 0.005013f, 0.004859f, 0.005026f, 0.004991f, 0.005058f, 0.005038f, 0.004845f,
0.004987f, 0.004801f, 0.005125f, 0.005017f, 0.005217f, 0.00528f, 0.005369f, 0.005448f, 0.005312f, 0.005452f,
0.005299f, 0.005481f, 0.00547f, 0.00535f, 0.005518f, 0.005492f, 0.005515f, 0.005434f, 0.005542f, 0.00558f,
0.005755f, 0.00567f, 0.005648f, 0.005933f, 0.005795f, 0.005886f, 0.005697f, 0.005846f, 0.005815f, 0.005853f,
0.005924f, 0.005813f, 0.006146f, 0.005909f, 0.005987f, 0.005848f, 0.006009f, 0.006137f, 0.006262f, 0.006161f,
0.006216f, 0.006095f, 0.006281f, 0.006039f, 0.005983f, 0.006133f, 0.00611f, 0.006299f, 0.006358f, 0.00637f,
0.006445f, 0.006529f, 0.006457f, 0.006346f, 0.006302f, 0.006346f, 0.006215f, 0.006289f, 0.006337f, 0.006416f,
0.006489f, 0.006423f, 0.006581f, 0.006504f, 0.006671f, 0.006686f, 0.006611f, 0.006614f, 0.006504f, 0.006528f,
0.006414f, 0.00656f, 0.006646f, 0.006727f, 0.006678f, 0.006653f, 0.006689f, 0.006592f, 0.006863f, 0.006498f,
0.006584f, 0.006541f, 0.006558f, 0.006638f, 0.006555f, 0.006861f, 0.006721f, 0.006953f, 0.006636f, 0.006697f,
0.006636f, 0.006735f, 0.006732f, 0.006548f, 0.006865f, 0.006689f, 0.006728f, 0.006608f, 0.006666f, 0.006842f,
0.006682f, 0.006896f, 0.006618f, 0.006892f,
};

//R4.00 reverend Red
const float TIR16[1024] = {
0.004702f, -0.012911f, -0.03724f, -0.055525f, -0.048477f, -0.002246f, 0.070109f, 0.114422f, 0.065174f, -0.090956f,
-0.292006f, -0.450499f, -0.498464f, -0.395038f, -0.136107f, 0.227819f, 0.602454f, 0.881448f, 0.978916f, 0.865048f,
0.576279f, 0.194987f, -0.185051f, -0.482355f, -0.646989f, -0.672136f, -0.590055f, -0.452805f, -0.308053f, -0.187168f,
-0.103377f, -0.054965f, -0.03089f, -0.020282f, -0.020169f, -0.03337f, -0.061249f, -0.098035f, -0.135225f, -0.166731f,
-0.186405f, -0.188816f, -0.170193f, -0.134809f, -0.093566f, -0.058593f, -0.038168f, -0.035547f, -0.050478f, -0.080841f,
-0.121084f, -0.162503f, -0.194689f, -0.209259f, -0.203178f, -0.177067f, -0.136233f, -0.088514f, -0.043767f, -0.010843f,
0.005297f, 0.003837f, -0.011152f, -0.034419f, -0.059489f, -0.081924f, -0.099521f, -0.112613f, -0.122655f, -0.129664f,
-0.133592f, -0.132834f, -0.127513f, -0.118084f, -0.105897f, -0.092569f, -0.079922f, -0.06938f, -0.061408f, -0.05523f,
-0.049931f, -0.045f, -0.040423f, -0.03727f, -0.036358f, -0.038038f, -0.042244f, -0.048581f, -0.055702f, -0.061644f,
-0.065394f, -0.065664f, -0.062614f, -0.056748f, -0.048828f, -0.040129f, -0.031652f, -0.024621f, -0.02007f, -0.01852f,
-0.019712f, -0.023582f, -0.029066f, -0.035114f, -0.041339f, -0.047253f, -0.052247f, -0.056579f, -0.059883f, -0.061921f,
-0.062685f, -0.0618f, -0.058583f, -0.054056f, -0.0482f, -0.042383f, -0.037161f, -0.032945f, -0.029616f, -0.026792f,
-0.023447f, -0.01948f, -0.014111f, -0.007941f, -0.000806f, 0.00609f, 0.012314f, 0.017502f, 0.021408f, 0.024207f,
0.026024f, 0.027485f, 0.028837f, 0.030322f, 0.032811f, 0.035755f, 0.039388f, 0.042852f, 0.045999f, 0.048387f,
0.049752f, 0.049924f, 0.049173f, 0.047733f, 0.045704f, 0.043611f, 0.041715f, 0.040352f, 0.039397f, 0.039077f,
0.039105f, 0.039692f, 0.040533f, 0.041798f, 0.043268f, 0.045098f, 0.047321f, 0.049702f, 0.052253f, 0.055027f,
0.057693f, 0.059951f, 0.062013f, 0.06359f, 0.064756f, 0.065923f, 0.06703f, 0.068368f, 0.069846f, 0.071329f,
0.072504f, 0.073373f, 0.07392f, 0.074136f, 0.074062f, 0.073926f, 0.073615f, 0.073041f, 0.072512f, 0.071237f,
0.069493f, 0.067305f, 0.064871f, 0.062526f, 0.060246f, 0.058579f, 0.056939f, 0.055663f, 0.054215f, 0.052692f,
0.051081f, 0.049501f, 0.048571f, 0.048299f, 0.048723f, 0.049823f, 0.051559f, 0.053464f, 0.055549f, 0.05771f,
0.060013f, 0.062269f, 0.064752f, 0.067363f, 0.069837f, 0.072204f, 0.074305f, 0.07582f, 0.077088f, 0.07784f,
0.078664f, 0.079536f, 0.080166f, 0.080709f, 0.080916f, 0.080394f, 0.079652f, 0.078233f, 0.076646f, 0.074773f,
0.072862f, 0.070734f, 0.068601f, 0.066216f, 0.063754f, 0.061112f, 0.058537f, 0.056067f, 0.053775f, 0.051634f,
0.049706f, 0.048116f, 0.046528f, 0.045427f, 0.044378f, 0.043813f, 0.043611f, 0.043748f, 0.044078f, 0.044239f,
0.044335f, 0.044153f, 0.043732f, 0.04336f, 0.043041f, 0.042963f, 0.043033f, 0.043034f, 0.042785f, 0.042259f,
0.041463f, 0.040374f, 0.039167f, 0.037902f, 0.036722f, 0.035613f, 0.034384f, 0.032876f, 0.031141f, 0.029009f,
0.026797f, 0.024766f, 0.023125f, 0.021896f, 0.02093f, 0.020123f, 0.019292f, 0.018167f, 0.016931f, 0.015758f,
0.014785f, 0.014085f, 0.014036f, 0.014321f, 0.014858f, 0.015303f, 0.015705f, 0.015845f, 0.015857f, 0.015975f,
0.016476f, 0.017209f, 0.018257f, 0.019225f, 0.019845f, 0.019811f, 0.01946f, 0.018735f, 0.018603f, 0.018932f,
0.020158f, 0.02136f, 0.022522f, 0.022351f, 0.020909f, 0.018125f, 0.014424f, 0.010151f, 0.006351f, 0.003536f,
0.002075f, 0.001518f, 0.002003f, 0.002414f, 0.002819f, 0.002848f, 0.002641f, 0.002292f, 0.001887f, 0.001646f,
0.001262f, 0.000832f, 0.000201f, -0.000611f, -0.001134f, -0.001807f, -0.001996f, -0.001928f, -0.001444f, -0.000818f,
-0.000155f, 0.000294f, 0.000594f, 0.000594f, 0.000465f, 0.000249f, 0.000193f, 0.000056f, 0.000389f, 0.000698f,
0.000894f, 0.001328f, 0.001609f, 0.001736f, 0.001811f, 0.001698f, 0.001407f, 0.000981f, 0.000497f, -0.000136f,
-0.000634f, -0.001021f, -0.001228f, -0.001422f, -0.001569f, -0.001626f, -0.001716f, -0.001776f, -0.001841f, -0.001768f,
-0.001411f, -0.001124f, -0.000678f, -0.000288f, 0.000179f, 0.000358f, 0.000588f, 0.000742f, 0.001198f, 0.001494f,
0.002333f, 0.002745f, 0.003343f, 0.003673f, 0.003808f, 0.003753f, 0.00361f, 0.003606f, 0.003992f, 0.004441f,
0.005027f, 0.005294f, 0.005385f, 0.005283f, 0.004783f, 0.00432f, 0.003776f, 0.003403f, 0.003321f, 0.003193f,
0.003179f, 0.003142f, 0.002908f, 0.002728f, 0.002215f, 0.00206f, 0.001988f, 0.00203f, 0.00237f, 0.002126f,
0.002364f, 0.001858f, 0.001697f, 0.001502f, 0.001717f, 0.001978f, 0.002746f, 0.003491f, 0.00414f, 0.004547f,
0.004682f, 0.004535f, 0.004273f, 0.004036f, 0.004025f, 0.004186f, 0.004584f, 0.005004f, 0.005354f, 0.005367f,
0.005505f, 0.005235f, 0.005165f, 0.005019f, 0.005046f, 0.005042f, 0.005055f, 0.004897f, 0.004766f, 0.004403f,
0.004236f, 0.004094f, 0.00412f, 0.00439f, 0.004752f, 0.004974f, 0.005279f, 0.005313f, 0.005227f, 0.004934f,
0.004735f, 0.004276f, 0.004163f, 0.003788f, 0.003756f, 0.003427f, 0.003432f, 0.003239f, 0.002975f, 0.002816f,
0.002492f, 0.002103f, 0.001729f, 0.001262f, 0.001025f, 0.000721f, 0.000392f, 0.000331f, 0.000262f, 0.000076f,
-0.000039f, -0.000184f, -0.000516f, -0.000663f, -0.000871f, -0.001239f, -0.001322f, -0.001487f, -0.0015f, -0.001803f,
-0.001799f, -0.001828f, -0.001957f, -0.001959f, -0.002127f, -0.002089f, -0.002072f, -0.002205f, -0.002356f, -0.002462f,
-0.002371f, -0.00263f, -0.00254f, -0.00262f, -0.002735f, -0.002823f, -0.002921f, -0.002918f, -0.002976f, -0.002945f,
-0.002855f, -0.002874f, -0.002779f, -0.002968f, -0.003141f, -0.003392f, -0.003564f, -0.003742f, -0.003751f, -0.003598f,
-0.003343f, -0.003303f, -0.003178f, -0.003314f, -0.003663f, -0.004007f, -0.004175f, -0.004519f, -0.004488f, -0.004496f,
-0.004294f, -0.004262f, -0.004217f, -0.004285f, -0.004383f, -0.004545f, -0.004636f, -0.004767f, -0.004636f, -0.00485f,
-0.004829f, -0.005079f, -0.005314f, -0.005545f, -0.005494f, -0.005586f, -0.005378f, -0.005343f, -0.00519f, -0.005287f,
-0.005555f, -0.005832f, -0.006009f, -0.006259f, -0.00632f, -0.006186f, -0.006088f, -0.006022f, -0.006119f, -0.006188f,
-0.006335f, -0.006739f, -0.006658f, -0.006696f, -0.006571f, -0.006434f, -0.006441f, -0.006667f, -0.006969f, -0.00728f,
-0.007429f, -0.007674f, -0.007505f, -0.007238f, -0.006875f, -0.00683f, -0.006927f, -0.007142f, -0.007574f, -0.007874f,
-0.008067f, -0.008082f, -0.007844f, -0.007702f, -0.007543f, -0.007566f, -0.00779f, -0.00793f, -0.008077f, -0.008266f,
-0.008073f, -0.007936f, -0.007801f, -0.007936f, -0.008144f, -0.008529f, -0.008836f, -0.009215f, -0.009042f, -0.008784f,
-0.008302f, -0.007994f, -0.007876f, -0.007914f, -0.008288f, -0.008814f, -0.009149f, -0.009261f, -0.009232f, -0.009034f,
-0.008784f, -0.008737f, -0.008588f, -0.008994f, -0.009068f, -0.009261f, -0.009128f, -0.008923f, -0.008747f, -0.008471f,
-0.008662f, -0.008897f, -0.009295f, -0.009765f, -0.009815f, -0.009818f, -0.009496f, -0.00901f, -0.008664f, -0.00848f,
-0.008707f, -0.009077f, -0.009503f, -0.009837f, -0.009872f, -0.009596f, -0.009258f, -0.009059f, -0.008868f, -0.008952f,
-0.009302f, -0.00953f, -0.009625f, -0.009676f, -0.009396f, -0.009133f, -0.008883f, -0.008849f, -0.009123f, -0.009505f,
-0.009701f, -0.009893f, -0.009739f, -0.009488f, -0.009027f, -0.008864f, -0.00875f, -0.009053f, -0.009287f, -0.00956f,
-0.009625f, -0.009481f, -0.009291f, -0.008913f, -0.008729f, -0.008827f, -0.00901f, -0.009351f, -0.009494f, -0.009592f,
-0.009395f, -0.00907f, -0.008664f, -0.008722f, -0.008787f, -0.009018f, -0.009452f, -0.009511f, -0.009483f, -0.009176f,
-0.008671f, -0.008243f, -0.008084f, -0.008118f, -0.008499f, -0.009141f, -0.009342f, -0.009715f, -0.009343f, -0.009072f,
-0.008561f, -0.00819f, -0.008076f, -0.008218f, -0.008437f, -0.008744f, -0.008858f, -0.008627f, -0.0085f, -0.008182f,
-0.008154f, -0.008184f, -0.00837f, -0.008687f, -0.008782f, -0.008797f, -0.008546f, -0.008151f, -0.007748f, -0.007485f,
-0.007537f, -0.007786f, -0.008007f, -0.008336f, -0.00825f, -0.008318f, -0.008112f, -0.007924f, -0.007782f, -0.00782f,
-0.007903f, -0.007977f, -0.007892f, -0.007695f, -0.007472f, -0.007236f, -0.006944f, -0.007039f, -0.007359f, -0.007746f,
-0.008005f, -0.008205f, -0.00805f, -0.007635f, -0.00719f, -0.006783f, -0.006509f, -0.006538f, -0.006885f, -0.007168f,
-0.007455f, -0.007604f, -0.007431f, -0.00726f, -0.006937f, -0.006763f, -0.006698f, -0.006639f, -0.00675f, -0.006718f,
-0.006775f, -0.006708f, -0.006574f, -0.006493f, -0.006438f, -0.006534f, -0.006677f, -0.006715f, -0.006751f, -0.006591f,
-0.006407f, -0.006154f, -0.00605f, -0.005921f, -0.006004f, -0.006118f, -0.006228f, -0.006443f, -0.00629f, -0.006168f,
-0.006001f, -0.00586f, -0.005751f, -0.005853f, -0.005715f, -0.005986f, -0.005874f, -0.005925f, -0.005829f, -0.005692f,
-0.005588f, -0.005507f, -0.005531f, -0.00555f, -0.005611f, -0.005625f, -0.005525f, -0.00543f, -0.005111f, -0.005105f,
-0.005012f, -0.005094f, -0.005179f, -0.00522f, -0.005327f, -0.005388f, -0.005502f, -0.005357f, -0.005316f, -0.005001f,
-0.004808f, -0.004732f, -0.004596f, -0.004522f, -0.004627f, -0.00464f, -0.004797f, -0.005014f, -0.004909f, -0.004834f,
-0.004874f, -0.004623f, -0.004623f, -0.004492f, -0.004352f, -0.004505f, -0.004332f, -0.004333f, -0.004314f, -0.004217f,
-0.004199f, -0.004087f, -0.004291f, -0.004267f, -0.004418f, -0.004444f, -0.004522f, -0.004335f, -0.003987f, -0.003775f,
-0.003607f, -0.003729f, -0.003643f, -0.003845f, -0.003906f, -0.004163f, -0.003965f, -0.003899f, -0.003755f, -0.003685f,
-0.003743f, -0.003737f, -0.00383f, -0.003816f, -0.003617f, -0.003501f, -0.003296f, -0.003181f, -0.003224f, -0.003333f,
-0.003611f, -0.003881f, -0.003885f, -0.003878f, -0.003506f, -0.00309f, -0.002816f, -0.002569f, -0.002741f, -0.00303f,
-0.003331f, -0.003683f, -0.003675f, -0.003501f, -0.00318f, -0.002905f, -0.002713f, -0.002616f, -0.002956f, -0.003057f,
-0.003238f, -0.0033f, -0.003049f, -0.002732f, -0.002466f, -0.002387f, -0.002364f, -0.002764f, -0.003129f, -0.003235f,
-0.003264f, -0.002904f, -0.002422f, -0.002155f, -0.001985f, -0.002004f, -0.002513f, -0.002811f, -0.003084f, -0.003129f,
-0.002957f, -0.002388f, -0.002109f, -0.001858f, -0.001789f, -0.002258f, -0.002653f, -0.002853f, -0.002886f, -0.002586f,
-0.002194f, -0.001789f, -0.001641f, -0.001744f, -0.002017f, -0.002536f, -0.002787f, -0.002719f, -0.002506f, -0.001996f,
-0.001656f, -0.00133f, -0.001533f, -0.001916f, -0.002273f, -0.002596f, -0.002663f, -0.00233f, -0.001792f, -0.001441f,
-0.00124f, -0.001394f, -0.00175f, -0.002326f, -0.002547f, -0.002617f, -0.002182f, -0.001635f, -0.001153f, -0.00091f,
-0.001039f, -0.001523f, -0.002032f, -0.002405f, -0.002495f, -0.002255f, -0.001726f, -0.001119f, -0.000786f, -0.000761f,
-0.001235f, -0.001773f, -0.002254f, -0.002371f, -0.002194f, -0.001724f, -0.001224f, -0.000779f, -0.000847f, -0.001006f,
-0.001447f, -0.001841f, -0.001938f, -0.001807f, -0.001386f, -0.001096f, -0.000873f, -0.001001f, -0.001232f, -0.001756f,
-0.001948f, -0.001865f, -0.00151f, -0.000968f, -0.000509f, -0.000328f, -0.000548f, -0.001002f, -0.001578f, -0.002042f,
-0.002215f, -0.001894f, -0.001313f, -0.000715f, -0.000386f, -0.00038f, -0.000724f, -0.001123f, -0.001496f, -0.001721f,
-0.001488f, -0.000996f, -0.000611f, -0.000309f, -0.00035f, -0.00075f, -0.001149f, -0.0017f, -0.001719f, -0.001658f,
-0.001105f, -0.000633f, -0.00025f, -0.000008f, -0.000378f, -0.000711f, -0.001173f, -0.001428f, -0.001438f, -0.001166f,
-0.00081f, -0.000529f, -0.000384f, -0.000535f, -0.000758f, -0.000983f, -0.001054f, -0.000857f, -0.000704f, -0.000357f,
-0.000359f, -0.00029f, -0.0006f, -0.000916f, -0.001227f, -0.001217f, -0.001004f, -0.000739f, -0.000311f, -0.00009f,
-0.000078f, -0.000227f, -0.000629f, -0.000833f, -0.001027f, -0.000853f, -0.000609f, -0.000268f, -0.00012f, -0.000062f,
-0.000276f, -0.00049f, -0.000858f, -0.000972f, -0.00088f, -0.000683f, -0.000401f, 0.000014f, 0.000059f, 0.000036f,
-0.000158f, -0.000373f, -0.00062f, -0.000653f, -0.000657f, -0.000465f, -0.00025f, -0.000183f, -0.000149f, -0.000184f,
-0.000306f, -0.000332f, -0.000447f, -0.000328f,
};

//R4.00 Crank It
const float TIR17[1024] = {
0.0f, 0.021745f, 0.125995f, 0.356719f, 0.673195f, 0.94418f, 1.0f, 0.753939f, 0.275675f, -0.267529f,
-0.696144f, -0.888559f, -0.812585f, -0.513006f, -0.107561f, 0.246283f, 0.421125f, 0.380989f, 0.195883f, -0.015277f,
-0.153802f, -0.178045f, -0.102235f, 0.029113f, 0.159546f, 0.241754f, 0.254896f, 0.209f, 0.136744f, 0.069828f,
0.025136f, 0.002396f, -0.00906f, -0.019033f, -0.032914f, -0.048542f, -0.05935f, -0.059051f, -0.044649f, -0.019669f,
0.00886f, 0.03226f, 0.044485f, 0.044794f, 0.036456f, 0.025954f, 0.017357f, 0.011374f, 0.006131f, -0.001447f,
-0.011714f, -0.023486f, -0.034028f, -0.040789f, -0.04292f, -0.040604f, -0.036227f, -0.032482f, -0.031658f, -0.034215f,
-0.038214f, -0.0413f, -0.040997f, -0.036756f, -0.029414f, -0.020787f, -0.013729f, -0.010169f, -0.011336f, -0.016429f,
-0.02324f, -0.029562f, -0.033589f, -0.035222f, -0.034957f, -0.034084f, -0.034145f, -0.036069f, -0.040236f, -0.045463f,
-0.050185f, -0.052831f, -0.052665f, -0.050472f, -0.047807f, -0.046867f, -0.048726f, -0.053048f, -0.058021f, -0.061097f,
-0.061013f, -0.058044f, -0.054724f, -0.05397f, -0.057611f, -0.066144f, -0.077382f, -0.088235f, -0.095948f, -0.09919f,
-0.099306f, -0.098986f, -0.100637f, -0.104871f, -0.110151f, -0.113644f, -0.113129f, -0.10791f, -0.098898f, -0.088726f,
-0.080033f, -0.074969f, -0.074161f, -0.075967f, -0.077993f, -0.077965f, -0.075344f, -0.071329f, -0.068008f, -0.067472f,
-0.070224f, -0.075578f, -0.08141f, -0.085112f, -0.085218f, -0.081658f, -0.076172f, -0.071132f, -0.068541f, -0.069064f,
-0.07177f, -0.074955f, -0.076595f, -0.075729f, -0.072627f, -0.068657f, -0.065645f, -0.064725f, -0.066142f, -0.068699f,
-0.070624f, -0.070251f, -0.066854f, -0.06108f, -0.054187f, -0.048201f, -0.044243f, -0.042342f, -0.041788f, -0.040782f,
-0.038248f, -0.03364f, -0.027583f, -0.021847f, -0.017736f, -0.016456f, -0.017827f, -0.020363f, -0.022714f, -0.023649f,
-0.022639f, -0.020419f, -0.01836f, -0.01745f, -0.018436f, -0.020922f, -0.023608f, -0.025434f, -0.025229f, -0.02319f,
-0.02032f, -0.017694f, -0.016636f, -0.017227f, -0.018966f, -0.020659f, -0.021031f, -0.019748f, -0.016898f, -0.013691f,
-0.011232f, -0.010223f, -0.010915f, -0.012281f, -0.013246f, -0.012829f, -0.010644f, -0.007283f, -0.003753f, -0.001113f,
0.000171f, 0.000249f, 0.000075f, 0.000586f, 0.00234f, 0.005434f, 0.009014f, 0.012242f, 0.014244f, 0.014766f,
0.014387f, 0.013763f, 0.013953f, 0.015376f, 0.017798f, 0.020482f, 0.022371f, 0.022919f, 0.021879f, 0.019962f,
0.018149f, 0.01715f, 0.017526f, 0.018895f, 0.02055f, 0.021514f, 0.021128f, 0.019607f, 0.017543f, 0.015923f,
0.015352f, 0.015926f, 0.017277f, 0.018665f, 0.019432f, 0.019238f, 0.018452f, 0.017623f, 0.017504f, 0.01861f,
0.02071f, 0.023397f, 0.025709f, 0.026955f, 0.027108f, 0.026399f, 0.025641f, 0.025503f, 0.026301f, 0.027901f,
0.029688f, 0.031048f, 0.031447f, 0.030818f, 0.02962f, 0.02851f, 0.028043f, 0.028523f, 0.029698f, 0.030989f,
0.032058f, 0.032553f, 0.032486f, 0.03228f, 0.032405f, 0.03326f, 0.034854f, 0.036979f, 0.039024f, 0.040552f,
0.041414f, 0.041601f, 0.04176f, 0.042241f, 0.043366f, 0.045244f, 0.047333f, 0.049381f, 0.050876f, 0.051689f,
0.052155f, 0.052436f, 0.053031f, 0.054126f, 0.05566f, 0.057281f, 0.058559f, 0.059341f, 0.059433f, 0.059182f,
0.058769f, 0.057876f, 0.055829f, 0.051681f, 0.045569f, 0.038659f, 0.032928f, 0.030313f, 0.031512f, 0.036245f,
0.043035f, 0.049795f, 0.054725f, 0.056635f, 0.05551f, 0.052498f, 0.049254f, 0.047074f, 0.046585f, 0.047561f,
0.049194f, 0.050658f, 0.051145f, 0.05037f, 0.04861f, 0.046413f, 0.044461f, 0.043167f, 0.04268f, 0.042826f,
0.043249f, 0.043711f, 0.043992f, 0.043987f, 0.043827f, 0.043627f, 0.043516f, 0.04371f, 0.044063f, 0.044365f,
0.044495f, 0.044254f, 0.043715f, 0.04298f, 0.042213f, 0.041547f, 0.04105f, 0.040869f, 0.040736f, 0.04052f,
0.040182f, 0.039622f, 0.039025f, 0.038441f, 0.038054f, 0.037904f, 0.037907f, 0.038056f, 0.038f, 0.037722f,
0.037293f, 0.036688f, 0.036127f, 0.035629f, 0.035199f, 0.034834f, 0.034468f, 0.033961f, 0.033236f, 0.032424f,
0.031548f, 0.030737f, 0.030048f, 0.029472f, 0.029057f, 0.028655f, 0.028157f, 0.027437f, 0.02654f, 0.025669f,
0.024877f, 0.024233f, 0.023624f, 0.022923f, 0.022126f, 0.021161f, 0.020008f, 0.018769f, 0.01763f, 0.016731f,
0.016059f, 0.015449f, 0.014806f, 0.014094f, 0.013227f, 0.012262f, 0.011388f, 0.010769f, 0.01039f, 0.010247f,
0.010073f, 0.009566f, 0.008908f, 0.00803f, 0.007179f, 0.006734f, 0.00651f, 0.006586f, 0.006712f, 0.006629f,
0.006311f, 0.005566f, 0.004752f, 0.004006f, 0.003481f, 0.003399f, 0.003483f, 0.003617f, 0.003441f, 0.002841f,
0.002009f, 0.001035f, 0.000411f, 0.000217f, 0.000391f, 0.000896f, 0.001245f, 0.001234f, 0.00083f, 0.000175f,
-0.000373f, -0.000612f, -0.000373f, 0.000165f, 0.000617f, 0.000758f, 0.000395f, -0.000399f, -0.001275f, -0.001943f,
-0.002143f, -0.001814f, -0.00124f, -0.000787f, -0.000776f, -0.001349f, -0.002383f, -0.0035f, -0.004184f, -0.004155f,
-0.003477f, -0.002517f, -0.001796f, -0.001757f, -0.0025f, -0.003734f, -0.004947f, -0.005573f, -0.005388f, -0.004511f,
-0.003423f, -0.002799f, -0.002965f, -0.004001f, -0.005426f, -0.006528f, -0.006864f, -0.00617f, -0.004899f, -0.003703f,
-0.003215f, -0.003861f, -0.005317f, -0.007064f, -0.008237f, -0.008219f, -0.007116f, -0.005372f, -0.003989f, -0.003638f,
-0.004504f, -0.006317f, -0.008134f, -0.00914f, -0.008813f, -0.007347f, -0.005584f, -0.004403f, -0.004489f, -0.00585f,
-0.007865f, -0.0095f, -0.009928f, -0.008929f, -0.006946f, -0.005062f, -0.004204f, -0.004892f, -0.00691f, -0.009228f,
-0.010746f, -0.01072f, -0.009197f, -0.006901f, -0.00498f, -0.004427f, -0.005497f, -0.00776f, -0.010048f, -0.011226f,
-0.010756f, -0.008847f, -0.006512f, -0.004901f, -0.004935f, -0.006612f, -0.00906f, -0.011183f, -0.011839f, -0.010699f,
-0.008354f, -0.005911f, -0.004644f, -0.005201f, -0.007314f, -0.010005f, -0.012012f, -0.012314f, -0.010789f, -0.00823f,
-0.00588f, -0.004909f, -0.005685f, -0.007838f, -0.010284f, -0.011765f, -0.011731f, -0.010225f, -0.008082f, -0.00651f,
-0.006253f, -0.007478f, -0.009559f, -0.011336f, -0.011836f, -0.010776f, -0.008604f, -0.006419f, -0.005378f, -0.005947f,
-0.007966f, -0.010527f, -0.012407f, -0.012805f, -0.011574f, -0.009396f, -0.007281f, -0.006185f, -0.00655f, -0.008047f,
-0.009896f, -0.01111f, -0.011201f, -0.010244f, -0.008745f, -0.007613f, -0.007407f, -0.008192f, -0.009549f, -0.010724f,
-0.011143f, -0.010625f, -0.009431f, -0.008139f, -0.007443f, -0.007672f, -0.008652f, -0.009943f, -0.010909f, -0.011095f,
-0.010443f, -0.009347f, -0.008329f, -0.00778f, -0.007946f, -0.008611f, -0.009448f, -0.010164f, -0.010444f, -0.010343f,
-0.010055f, -0.009722f, -0.009471f, -0.00934f, -0.00929f, -0.009231f, -0.009131f, -0.009074f, -0.009143f, -0.009289f,
-0.009471f, -0.009566f, -0.009445f, -0.009209f, -0.008992f, -0.009038f, -0.009476f, -0.01016f, -0.010803f, -0.010965f,
-0.010465f, -0.009412f, -0.008199f, -0.007419f, -0.007483f, -0.008487f, -0.009962f, -0.011233f, -0.011661f, -0.010928f,
-0.009454f, -0.007873f, -0.007022f, -0.007463f, -0.008944f, -0.01084f, -0.01218f, -0.012244f, -0.01095f, -0.008801f,
-0.00691f, -0.006275f, -0.00725f, -0.00939f, -0.011607f, -0.012717f, -0.012095f, -0.009996f, -0.007356f, -0.005549f,
-0.005616f, -0.007628f, -0.010717f, -0.013391f, -0.014293f, -0.012857f, -0.009689f, -0.006265f, -0.004192f, -0.00453f,
-0.007086f, -0.010606f, -0.013382f, -0.014014f, -0.012265f, -0.009037f, -0.006003f, -0.004773f, -0.005962f, -0.009009f,
-0.012368f, -0.014263f, -0.013644f, -0.010707f, -0.006851f, -0.003939f, -0.003444f, -0.005746f, -0.00969f, -0.013309f,
-0.014924f, -0.013672f, -0.010162f, -0.0062f, -0.003692f, -0.003898f, -0.006704f, -0.010677f, -0.013848f, -0.014623f,
-0.012629f, -0.008846f, -0.005152f, -0.003392f, -0.004414f, -0.007639f, -0.011377f, -0.013761f, -0.013564f, -0.010882f,
-0.007104f, -0.004108f, -0.003423f, -0.005391f, -0.009033f, -0.012596f, -0.014341f, -0.01343f, -0.010338f, -0.006576f,
-0.003953f, -0.003689f, -0.005783f, -0.009115f, -0.01199f, -0.012964f, -0.011654f, -0.008749f, -0.00574f, -0.004163f,
-0.00471f, -0.007071f, -0.010028f, -0.012099f, -0.012331f, -0.010646f, -0.007924f, -0.005539f, -0.004617f, -0.005532f,
-0.007761f, -0.010118f, -0.011446f, -0.011135f, -0.009355f, -0.007077f, -0.005357f, -0.004952f, -0.006062f, -0.007988f,
-0.00977f, -0.010603f, -0.010096f, -0.008597f, -0.006866f, -0.005686f, -0.00553f, -0.006389f, -0.007775f, -0.009024f,
-0.009617f, -0.009389f, -0.008569f, -0.007536f, -0.006812f, -0.006628f, -0.006861f, -0.0074f, -0.007851f, -0.007975f,
-0.00783f, -0.007463f, -0.00706f, -0.006768f, -0.006737f, -0.006928f, -0.007209f, -0.007553f, -0.007741f, -0.007752f,
-0.007618f, -0.007269f, -0.006862f, -0.006542f, -0.006442f, -0.00665f, -0.007104f, -0.007686f, -0.008153f, -0.008193f,
-0.007722f, -0.006834f, -0.005755f, -0.004991f, -0.004837f, -0.005356f, -0.006451f, -0.007557f, -0.008251f, -0.008256f,
-0.007482f, -0.006401f, -0.005512f, -0.005195f, -0.005609f, -0.006503f, -0.007371f, -0.007711f, -0.007356f, -0.006425f,
-0.005381f, -0.004766f, -0.00488f, -0.005711f, -0.006821f, -0.007652f, -0.007726f, -0.006943f, -0.005671f, -0.004447f,
-0.003878f, -0.004236f, -0.005321f, -0.006633f, -0.007573f, -0.00771f, -0.00699f, -0.005833f, -0.004736f, -0.004193f,
-0.004454f, -0.005217f, -0.006075f, -0.006537f, -0.006299f, -0.005542f, -0.004639f, -0.004063f, -0.004112f, -0.004759f,
-0.005704f, -0.00652f, -0.006794f, -0.006382f, -0.005521f, -0.004542f, -0.003873f, -0.003752f, -0.004143f, -0.004861f,
-0.005485f, -0.005808f, -0.005723f, -0.005277f, -0.004764f, -0.004311f, -0.004136f, -0.004233f, -0.004381f, -0.004565f,
-0.00461f, -0.00447f, -0.004315f, -0.004209f, -0.0042f, -0.004317f, -0.004516f, -0.004705f, -0.004818f, -0.004799f,
-0.00463f, -0.00436f, -0.004033f, -0.003725f, -0.003546f, -0.003533f, -0.003649f, -0.003912f, -0.004188f, -0.00431f,
-0.004295f, -0.004081f, -0.003744f, -0.003444f, -0.003227f, -0.003224f, -0.003415f, -0.003693f, -0.003945f, -0.004004f,
-0.003875f, -0.003638f, -0.003389f, -0.003236f, -0.003228f, -0.003301f, -0.003355f, -0.003329f, -0.003153f, -0.002903f,
-0.002728f, -0.002675f, -0.002792f, -0.003049f, -0.003279f, -0.003362f, -0.003271f, -0.00301f, -0.002739f, -0.002614f,
-0.002653f, -0.002852f, -0.003044f, -0.00308f, -0.00289f, -0.00252f, -0.002196f, -0.002031f, -0.002189f, -0.002588f,
-0.002951f, -0.003137f, -0.00291f, -0.002363f, -0.001765f, -0.001345f, -0.001368f, -0.001758f, -0.002345f, -0.002802f,
-0.002799f, -0.002355f, -0.001639f, -0.001036f, -0.000846f, -0.001205f, -0.002f, -0.002773f, -0.003168f, -0.002936f,
-0.002151f, -0.001252f, -0.000662f, -0.000727f, -0.0014f, -0.002265f, -0.00284f, -0.002748f, -0.001934f, -0.000726f,
0.000294f, 0.000616f, 0.00003f, -0.001237f, -0.002565f, -0.003299f, -0.003027f, -0.001846f, -0.000324f, 0.000849f,
0.001099f, 0.000309f, -0.001061f, -0.002369f, -0.002985f, -0.002548f, -0.001301f, 0.00015f, 0.001119f, 0.001152f,
0.00027f, -0.001084f, -0.002216f, -0.002609f, -0.002059f, -0.000848f, 0.000331f, 0.00095f, 0.000725f, -0.000171f,
-0.001196f, -0.00178f, -0.001526f, -0.000555f, 0.0007f, 0.001603f, 0.001707f, 0.000988f, -0.000361f, -0.00163f,
-0.002264f, -0.002062f, -0.001004f, 0.00031f, 0.00135f, 0.00178f, 0.001414f, 0.000578f, -0.000278f, -0.000743f,
-0.000643f, -0.000085f, 0.00065f, 0.001179f, 0.001285f, 0.000971f, 0.000447f, -0.00008f, -0.000373f, -0.000293f,
0.000023f, 0.000464f, 0.000817f, 0.000946f, 0.000876f, 0.000646f, 0.000433f, 0.000312f, 0.000366f, 0.00063f,
0.000987f, 0.001337f, 0.001531f, 0.001549f, 0.001336f, 0.000911f, 0.000488f, 0.000179f, 0.00017f, 0.000443f,
0.000884f, 0.001434f, 0.001766f, 0.001817f, 0.001642f, 0.00125f, 0.00093f, 0.000808f, 0.000929f, 0.001278f,
0.00164f, 0.001916f, 0.001921f, 0.00163f, 0.001295f, 0.001008f, 0.000993f, 0.001331f, 0.001782f, 0.002208f,
0.002368f, 0.002131f, 0.001638f, 0.001059f, 0.000654f, 0.00062f, 0.000987f, 0.001613f, 0.002247f, 0.002615f,
0.002573f, 0.002227f, 0.001768f, 0.001417f,
};

//R4.00 5153
const float TIR18[1024] = {
-0.005353f, -0.012462f, -0.012956f, -0.007749f, 0.001376f, 0.012674f, 0.022086f, 0.030595f, 0.038296f, 0.044829f,
0.046561f, 0.043839f, 0.043532f, 0.043464f, 0.047351f, 0.053469f, 0.065714f, 0.100345f, 0.178308f, 0.342868f,
0.598699f, 0.852824f, 0.955698f, 0.795437f, 0.37853f, -0.158454f, -0.638202f, -0.936082f, -1.011773f, -0.904615f,
-0.666591f, -0.369267f, -0.098662f, 0.078419f, 0.139261f, 0.136417f, 0.115414f, 0.09392f, 0.058992f, 0.006012f,
-0.038896f, -0.072214f, -0.092707f, -0.114605f, -0.1275f, -0.125258f, -0.122537f, -0.130861f, -0.158379f, -0.179267f,
-0.191423f, -0.195521f, -0.200332f, -0.201396f, -0.18433f, -0.164019f, -0.146897f, -0.145394f, -0.140635f, -0.128828f,
-0.11636f, -0.105277f, -0.09843f, -0.081637f, -0.071489f, -0.07337f, -0.093671f, -0.119362f, -0.138984f, -0.160344f,
-0.176973f, -0.190502f, -0.187136f, -0.176677f, -0.166925f, -0.15641f, -0.141575f, -0.115644f, -0.093181f, -0.075781f,
-0.065305f, -0.056638f, -0.053924f, -0.063075f, -0.07627f, -0.086076f, -0.087012f, -0.088444f, -0.091343f, -0.092137f,
-0.086958f, -0.079527f, -0.076555f, -0.07368f, -0.066243f, -0.055151f, -0.049079f, -0.048943f, -0.049044f, -0.047636f,
-0.050536f, -0.060392f, -0.0696f, -0.070883f, -0.067088f, -0.065101f, -0.064437f, -0.060423f, -0.054125f, -0.054504f,
-0.062408f, -0.069794f, -0.070175f, -0.070026f, -0.076451f, -0.08314f, -0.084438f, -0.082258f, -0.086187f, -0.090958f,
-0.084089f, -0.064139f, -0.04267f, -0.027964f, -0.010283f, 0.008953f, 0.017433f, 0.010436f, 0.003605f, 0.00927f,
0.016679f, 0.016403f, 0.015279f, 0.024639f, 0.036239f, 0.037456f, 0.035114f, 0.042083f, 0.053054f, 0.053829f,
0.045603f, 0.04216f, 0.044671f, 0.041595f, 0.034476f, 0.034769f, 0.044022f, 0.04887f, 0.045741f, 0.046075f,
0.052817f, 0.056108f, 0.049771f, 0.043023f, 0.043313f, 0.044399f, 0.042535f, 0.042712f, 0.050533f, 0.060791f,
0.064389f, 0.064855f, 0.066688f, 0.071709f, 0.07557f, 0.078425f, 0.085394f, 0.092134f, 0.095735f, 0.092416f,
0.089463f, 0.08966f, 0.090212f, 0.090558f, 0.088716f, 0.089103f, 0.086132f, 0.079771f, 0.070959f, 0.062914f,
0.057395f, 0.051037f, 0.048399f, 0.048851f, 0.054415f, 0.058761f, 0.06032f, 0.060164f, 0.057787f, 0.054499f,
0.048777f, 0.046466f, 0.047556f, 0.051565f, 0.055482f, 0.059244f, 0.065011f, 0.070374f, 0.074617f, 0.076086f,
0.078355f, 0.081514f, 0.084991f, 0.08873f, 0.09361f, 0.100701f, 0.106644f, 0.109162f, 0.107832f, 0.10564f,
0.104807f, 0.105092f, 0.105922f, 0.107677f, 0.11049f, 0.112847f, 0.112484f, 0.108704f, 0.102968f, 0.096771f,
0.090659f, 0.085239f, 0.08147f, 0.079749f, 0.079293f, 0.079495f, 0.081613f, 0.086306f, 0.091778f, 0.095531f,
0.097223f, 0.098716f, 0.099709f, 0.097987f, 0.092098f, 0.084697f, 0.078454f, 0.074051f, 0.071231f, 0.070787f,
0.073971f, 0.078955f, 0.083753f, 0.087187f, 0.090226f, 0.091659f, 0.090221f, 0.086489f, 0.081701f, 0.07719f,
0.070446f, 0.062188f, 0.053728f, 0.047356f, 0.04336f, 0.041882f, 0.045062f, 0.051442f, 0.058599f, 0.061775f,
0.06116f, 0.05805f, 0.053507f, 0.048101f, 0.042734f, 0.039865f, 0.037999f, 0.036851f, 0.035011f, 0.034612f,
0.035841f, 0.03654f, 0.03642f, 0.034682f, 0.033406f, 0.031014f, 0.027961f, 0.025536f, 0.025382f, 0.028258f,
0.031654f, 0.035788f, 0.039898f, 0.04353f, 0.045002f, 0.043782f, 0.041514f, 0.03884f, 0.036229f, 0.03322f,
0.03145f, 0.031381f, 0.031655f, 0.031012f, 0.029116f, 0.027136f, 0.024762f, 0.021613f, 0.018227f, 0.014919f,
0.011935f, 0.008286f, 0.004692f, 0.002322f, 0.001574f, 0.002025f, 0.002653f, 0.003711f, 0.004872f, 0.005489f,
0.004837f, 0.003322f, 0.001823f, 0.000515f, -0.000658f, -0.001623f, -0.001863f, -0.001786f, -0.001947f, -0.002662f,
-0.003409f, -0.003772f, -0.004107f, -0.004448f, -0.004949f, -0.005111f, -0.005725f, -0.006523f, -0.007396f, -0.007865f,
-0.007818f, -0.008186f, -0.008525f, -0.009063f, -0.009493f, -0.0103f, -0.011317f, -0.012142f, -0.012923f, -0.013652f,
-0.014924f, -0.015675f, -0.016226f, -0.016581f, -0.016948f, -0.017065f, -0.016501f, -0.016056f, -0.015834f, -0.015734f,
-0.015111f, -0.014279f, -0.013636f, -0.013157f, -0.012712f, -0.012167f, -0.012131f, -0.01207f, -0.011841f, -0.01122f,
-0.010757f, -0.010613f, -0.010536f, -0.010636f, -0.01089f, -0.01153f, -0.01193f, -0.012119f, -0.01199f, -0.012166f,
-0.012472f, -0.012877f, -0.013525f, -0.014195f, -0.014957f, -0.015247f, -0.015714f, -0.016116f, -0.016895f, -0.017664f,
-0.018406f, -0.01915f, -0.01955f, -0.019737f, -0.019409f, -0.019283f, -0.01931f, -0.01956f, -0.019681f, -0.019442f,
-0.019349f, -0.019172f, -0.019288f, -0.019147f, -0.019167f, -0.019104f, -0.018945f, -0.018376f, -0.017533f, -0.017016f,
-0.016796f, -0.016942f, -0.017046f, -0.01738f, -0.017645f, -0.017739f, -0.01762f, -0.017407f, -0.017637f, -0.017959f,
-0.018192f, -0.018207f, -0.018182f, -0.018172f, -0.01805f, -0.017915f, -0.017918f, -0.018264f, -0.018575f, -0.01834f,
-0.017794f, -0.017257f, -0.016817f, -0.016574f, -0.016378f, -0.016389f, -0.01639f, -0.016426f, -0.016203f, -0.016009f,
-0.016036f, -0.016016f, -0.016112f, -0.016017f, -0.016149f, -0.016205f, -0.016373f, -0.016475f, -0.016529f, -0.016699f,
-0.016692f, -0.016842f, -0.016768f, -0.017022f, -0.017231f, -0.017623f, -0.017942f, -0.018146f, -0.018394f, -0.018423f,
-0.018518f, -0.018497f, -0.018592f, -0.018582f, -0.01868f, -0.018833f, -0.0188f, -0.018883f, -0.018951f, -0.019138f,
-0.01916f, -0.019226f, -0.019364f, -0.019587f, -0.019727f, -0.019657f, -0.019731f, -0.019803f, -0.019831f, -0.019675f,
-0.01966f, -0.019856f, -0.020002f, -0.019856f, -0.019624f, -0.019546f, -0.019533f, -0.019365f, -0.019244f, -0.019312f,
-0.019686f, -0.01984f, -0.019764f, -0.019759f, -0.019962f, -0.020057f, -0.019943f, -0.019683f, -0.019822f, -0.01988f,
-0.019756f, -0.019464f, -0.019395f, -0.019447f, -0.019359f, -0.019119f, -0.019085f, -0.019387f, -0.019591f, -0.019576f,
-0.019581f, -0.019733f, -0.019819f, -0.019673f, -0.019431f, -0.019369f, -0.019559f, -0.019438f, -0.019156f, -0.018996f,
-0.018988f, -0.018984f, -0.018832f, -0.018697f, -0.018797f, -0.018925f, -0.018927f, -0.01881f, -0.018809f, -0.018957f,
-0.018901f, -0.018711f, -0.018611f, -0.018639f, -0.018787f, -0.018686f, -0.01854f, -0.018425f, -0.018355f, -0.018194f,
-0.017927f, -0.017793f, -0.017922f, -0.01802f, -0.018007f, -0.018f, -0.018061f, -0.018151f, -0.018099f, -0.01791f,
-0.017764f, -0.017729f, -0.017623f, -0.017386f, -0.017225f, -0.017121f, -0.017116f, -0.017024f, -0.016826f, -0.016727f,
-0.016882f, -0.017046f, -0.01701f, -0.01695f, -0.016956f, -0.016917f, -0.016727f, -0.016484f, -0.016394f, -0.016436f,
-0.016342f, -0.016107f, -0.015907f, -0.01586f, -0.015833f, -0.015638f, -0.015442f, -0.015506f, -0.015546f, -0.015561f,
-0.01546f, -0.015468f, -0.015594f, -0.015514f, -0.015279f, -0.015045f, -0.014937f, -0.014959f, -0.014965f, -0.014742f,
-0.01465f, -0.014564f, -0.014389f, -0.014067f, -0.013906f, -0.013926f, -0.013989f, -0.01389f, -0.01385f, -0.013881f,
-0.013956f, -0.013933f, -0.013772f, -0.013724f, -0.013675f, -0.013578f, -0.013381f, -0.013127f, -0.012992f, -0.012802f,
-0.012597f, -0.012338f, -0.012262f, -0.01236f, -0.01249f, -0.01252f, -0.012507f, -0.012574f, -0.012455f, -0.01229f,
-0.012005f, -0.011926f, -0.011879f, -0.011758f, -0.011663f, -0.011426f, -0.011329f, -0.011095f, -0.01103f, -0.010802f,
-0.010783f, -0.010764f, -0.010778f, -0.010782f, -0.010744f, -0.010862f, -0.010754f, -0.01067f, -0.010383f, -0.010329f,
-0.010216f, -0.010157f, -0.009989f, -0.009906f, -0.009795f, -0.009551f, -0.00939f, -0.009048f, -0.009128f, -0.009042f,
-0.00914f, -0.009096f, -0.009047f, -0.009028f, -0.008986f, -0.008957f, -0.008778f, -0.008814f, -0.00868f, -0.008579f,
-0.00834f, -0.008214f, -0.008036f, -0.007759f, -0.007577f, -0.007378f, -0.007435f, -0.007452f, -0.007598f, -0.007587f,
-0.007673f, -0.007602f, -0.007432f, -0.007295f, -0.007023f, -0.006976f, -0.006793f, -0.006803f, -0.006598f, -0.00649f,
-0.006392f, -0.00623f, -0.006138f, -0.005955f, -0.006051f, -0.005928f, -0.005954f, -0.005874f, -0.005862f, -0.005847f,
-0.005779f, -0.005686f, -0.005485f, -0.005414f, -0.005323f, -0.005362f, -0.00522f, -0.005066f, -0.0049f, -0.004686f,
-0.004445f, -0.004278f, -0.004331f, -0.004354f, -0.004374f, -0.004329f, -0.004325f, -0.004319f, -0.004216f, -0.004141f,
-0.003996f, -0.003984f, -0.003916f, -0.003819f, -0.003683f, -0.003544f, -0.003451f, -0.003137f, -0.003033f, -0.002787f,
-0.002827f, -0.002871f, -0.002977f, -0.003025f, -0.003042f, -0.003096f, -0.00293f, -0.002815f, -0.002605f, -0.002554f,
-0.002326f, -0.002145f, -0.001993f, -0.001887f, -0.001884f, -0.001743f, -0.001774f, -0.001683f, -0.001783f, -0.001691f,
-0.001635f, -0.001633f, -0.001636f, -0.001609f, -0.00144f, -0.00137f, -0.001239f, -0.001258f, -0.001155f, -0.001082f,
-0.000992f, -0.0008f, -0.000719f, -0.000353f, -0.000357f, -0.000215f, -0.000324f, -0.000336f, -0.00038f, -0.00041f,
-0.000425f, -0.000493f, -0.000375f, -0.000302f, -0.000224f, -0.000139f, -0.000023f, 0.000163f, 0.00025f, 0.00041f,
0.000559f, 0.000793f, 0.000887f, 0.000919f, 0.000863f, 0.000852f, 0.000761f, 0.000611f, 0.00056f, 0.000607f,
0.000676f, 0.000818f, 0.000825f, 0.001025f, 0.001108f, 0.001268f, 0.001322f, 0.001489f, 0.001624f, 0.001737f,
0.001765f, 0.001726f, 0.001724f, 0.001717f, 0.001705f, 0.001626f, 0.001616f, 0.001728f, 0.001825f, 0.001962f,
0.001886f, 0.002044f, 0.002019f, 0.002055f, 0.002004f, 0.002133f, 0.002423f, 0.002522f, 0.002709f, 0.002681f,
0.002863f, 0.002743f, 0.002676f, 0.002502f, 0.002402f, 0.002448f, 0.002425f, 0.00255f, 0.002494f, 0.002804f,
0.00288f, 0.003068f, 0.003073f, 0.00312f, 0.003351f, 0.003342f, 0.003501f, 0.003374f, 0.003498f, 0.00339f,
0.003281f, 0.003145f, 0.003108f, 0.003302f, 0.003309f, 0.003417f, 0.00326f, 0.00351f, 0.003476f, 0.003552f,
0.003622f, 0.003729f, 0.004035f, 0.003987f, 0.004087f, 0.00403f, 0.004054f, 0.004048f, 0.003807f, 0.003801f,
0.003703f, 0.003999f, 0.003903f, 0.004082f, 0.004051f, 0.004167f, 0.004206f, 0.004028f, 0.004087f, 0.004057f,
0.004454f, 0.004446f, 0.004597f, 0.004589f, 0.004623f, 0.004668f, 0.004439f, 0.004452f, 0.004261f, 0.004435f,
0.004246f, 0.004261f, 0.004333f, 0.004465f, 0.004666f, 0.004505f, 0.004726f, 0.00474f, 0.005084f, 0.005037f,
0.005016f, 0.00499f, 0.004941f, 0.004933f, 0.004589f, 0.004606f, 0.004485f, 0.004782f, 0.004787f, 0.004766f,
0.004885f, 0.004945f, 0.005094f, 0.00487f, 0.004962f, 0.005023f, 0.005248f, 0.005237f, 0.005159f, 0.005329f,
0.005313f, 0.005336f, 0.005023f, 0.004962f, 0.004908f, 0.004964f, 0.004975f, 0.00489f, 0.00502f, 0.005074f,
0.005152f, 0.005111f, 0.00515f, 0.005389f, 0.005458f, 0.005605f, 0.005412f, 0.005551f, 0.005517f, 0.005432f,
0.005269f, 0.00512f, 0.005177f, 0.005151f, 0.005138f, 0.005023f, 0.005117f, 0.005253f, 0.00523f, 0.005295f,
0.00523f, 0.005569f, 0.005623f, 0.005806f, 0.005698f, 0.00573f, 0.005665f, 0.005396f, 0.005231f, 0.005032f,
0.005162f, 0.005088f, 0.005213f, 0.005166f, 0.005301f, 0.005422f, 0.005333f, 0.005409f, 0.005336f, 0.005566f,
0.005553f, 0.005583f, 0.005548f, 0.005603f, 0.005717f, 0.005578f, 0.005452f, 0.005262f, 0.005297f, 0.005222f,
0.00511f, 0.005126f, 0.00516f, 0.005358f, 0.005203f, 0.005253f, 0.00526f, 0.005431f, 0.005578f, 0.005562f,
0.005667f, 0.005543f, 0.005608f, 0.005502f, 0.005351f, 0.005338f, 0.005315f, 0.005322f, 0.005152f, 0.005157f,
0.005176f, 0.005151f, 0.00509f, 0.00499f, 0.005084f, 0.005197f, 0.005385f, 0.005458f, 0.005515f, 0.00563f,
0.005557f, 0.005483f, 0.005119f, 0.005164f, 0.005061f, 0.005005f, 0.004963f, 0.004901f, 0.005055f, 0.00494f,
0.005204f, 0.005078f, 0.005272f, 0.005301f, 0.005275f, 0.005265f, 0.005121f, 0.005359f, 0.005141f, 0.005213f,
0.005023f, 0.005009f, 0.004982f, 0.004831f, 0.004909f, 0.004779f, 0.00494f, 0.004761f, 0.004764f, 0.004701f,
0.004772f, 0.004996f, 0.004937f, 0.005178f, 0.005084f, 0.005264f, 0.00511f, 0.005005f, 0.004869f, 0.004749f,
0.004753f, 0.004472f, 0.004528f, 0.004516f,
};

//R5.00 J8 223
const float TIR19[1024] = {
0.0f, 0.053693f, 0.103348f, 0.08051f, -0.042866f, -0.231993f, -0.41844f, -0.534737f, -0.52522f, -0.359683f,
-0.055408f, 0.322568f, 0.681433f, 0.927251f, 1.0f, 0.892893f, 0.6469f, 0.328904f, 0.012607f, -0.241003f,
-0.399844f, -0.465304f, -0.462665f, -0.423599f, -0.37471f, -0.332654f, -0.303404f, -0.28433f, -0.270711f, -0.262474f,
-0.26389f, -0.27844f, -0.303681f, -0.333741f, -0.363272f, -0.385856f, -0.394708f, -0.383665f, -0.352962f, -0.309453f,
-0.263112f, -0.222794f, -0.194432f, -0.181368f, -0.185091f, -0.203596f, -0.231034f, -0.258465f, -0.276827f, -0.280236f,
-0.265553f, -0.233941f, -0.189827f, -0.140856f, -0.095578f, -0.060718f, -0.040188f, -0.033685f, -0.039001f, -0.051813f,
-0.068318f, -0.085817f, -0.10341f, -0.121246f, -0.13855f, -0.154514f, -0.167027f, -0.175203f, -0.178512f, -0.177326f,
-0.17253f, -0.165506f, -0.157645f, -0.149772f, -0.141736f, -0.13312f, -0.123692f, -0.113563f, -0.103771f, -0.095337f,
-0.089014f, -0.08525f, -0.084171f, -0.084999f, -0.086176f, -0.086601f, -0.084772f, -0.080218f, -0.072819f, -0.062796f,
-0.050962f, -0.038138f, -0.025509f, -0.014304f, -0.005477f, 0.000624f, 0.003568f, 0.003819f, 0.002046f, -0.001439f,
-0.006166f, -0.011467f, -0.017307f, -0.02317f, -0.028593f, -0.033273f, -0.036606f, -0.037681f, -0.036935f, -0.034126f,
-0.030208f, -0.025702f, -0.021103f, -0.016528f, -0.011844f, -0.006299f, 0.000249f, 0.008525f, 0.018207f, 0.029497f,
0.041453f, 0.053567f, 0.06532f, 0.076237f, 0.086176f, 0.094995f, 0.10302f, 0.110378f, 0.117243f, 0.124375f,
0.131481f, 0.138833f, 0.14582f, 0.15228f, 0.157788f, 0.162001f, 0.164624f, 0.165722f, 0.165395f, 0.163681f,
0.161008f, 0.157677f, 0.1541f, 0.150352f, 0.14678f, 0.143325f, 0.140295f, 0.137582f, 0.135427f, 0.133754f,
0.132761f, 0.132559f, 0.133025f, 0.134196f, 0.136138f, 0.138586f, 0.141242f, 0.144183f, 0.147097f, 0.149929f,
0.152926f, 0.156007f, 0.159375f, 0.162962f, 0.166641f, 0.170112f, 0.173289f, 0.176076f, 0.178387f, 0.180183f,
0.181601f, 0.18253f, 0.182868f, 0.182838f, 0.181791f, 0.17985f, 0.176985f, 0.173327f, 0.169162f, 0.164536f,
0.159978f, 0.155146f, 0.150377f, 0.145323f, 0.140075f, 0.134653f, 0.129179f, 0.124227f, 0.119948f, 0.116514f,
0.114039f, 0.112611f, 0.111929f, 0.112012f, 0.112773f, 0.114248f, 0.116262f, 0.118997f, 0.12236f, 0.126099f,
0.130162f, 0.134339f, 0.13826f, 0.142063f, 0.145437f, 0.148753f, 0.151976f, 0.154843f, 0.157419f, 0.159462f,
0.160568f, 0.161041f, 0.160465f, 0.159175f, 0.157066f, 0.154338f, 0.150872f, 0.146857f, 0.142131f, 0.136855f,
0.130982f, 0.124751f, 0.118267f, 0.111668f, 0.10502f, 0.098453f, 0.09216f, 0.085954f, 0.080286f, 0.074898f,
0.070188f, 0.066152f, 0.062837f, 0.060172f, 0.057871f, 0.055971f, 0.054258f, 0.05269f, 0.051446f, 0.05051f,
0.050022f, 0.049911f, 0.049983f, 0.050034f, 0.049962f, 0.049692f, 0.049126f, 0.048342f, 0.047351f, 0.04625f,
0.045032f, 0.043538f, 0.041607f, 0.039231f, 0.036233f, 0.032825f, 0.029233f, 0.025687f, 0.022295f, 0.019022f,
0.015841f, 0.012636f, 0.009189f, 0.005616f, 0.002065f, -0.001319f, -0.004425f, -0.00687f, -0.008806f, -0.010244f,
-0.011441f, -0.012381f, -0.013271f, -0.014055f, -0.01457f, -0.014572f, -0.01414f, -0.013182f, -0.012004f, -0.010877f,
-0.010147f, -0.009666f, -0.009549f, -0.009053f, -0.00819f, -0.006523f, -0.004695f, -0.002749f, -0.001812f, -0.002083f,
-0.003845f, -0.006953f, -0.011242f, -0.01588f, -0.020295f, -0.023959f, -0.026979f, -0.029059f, -0.030954f, -0.032615f,
-0.034353f, -0.036112f, -0.037846f, -0.039499f, -0.04089f, -0.042243f, -0.043502f, -0.044806f, -0.046176f, -0.047242f,
-0.04833f, -0.048932f, -0.049165f, -0.048858f, -0.048192f, -0.047251f, -0.046267f, -0.045245f, -0.044362f, -0.043545f,
-0.042794f, -0.041931f, -0.041144f, -0.03999f, -0.038821f, -0.037731f, -0.036452f, -0.035287f, -0.034273f, -0.033359f,
-0.032672f, -0.032241f, -0.032057f, -0.032072f, -0.032368f, -0.032719f, -0.033111f, -0.033453f, -0.033847f, -0.03425f,
-0.034609f, -0.035005f, -0.03538f, -0.035752f, -0.035991f, -0.035943f, -0.035856f, -0.035545f, -0.035167f, -0.03462f,
-0.034203f, -0.033682f, -0.033159f, -0.032329f, -0.031536f, -0.030216f, -0.029108f, -0.027778f, -0.026587f, -0.025529f,
-0.024642f, -0.023878f, -0.02306f, -0.021954f, -0.020772f, -0.019447f, -0.018349f, -0.01742f, -0.016709f, -0.016423f,
-0.016257f, -0.016301f, -0.016345f, -0.016248f, -0.016238f, -0.016183f, -0.016175f, -0.016358f, -0.016551f, -0.017063f,
-0.017358f, -0.017599f, -0.017737f, -0.017592f, -0.01786f, -0.017735f, -0.018173f, -0.018375f, -0.018598f, -0.018468f,
-0.01822f, -0.01746f, -0.016552f, -0.015574f, -0.014678f, -0.013942f, -0.013427f, -0.013045f, -0.0127f, -0.012215f,
-0.0116f, -0.010771f, -0.009876f, -0.008996f, -0.008377f, -0.007691f, -0.007369f, -0.006969f, -0.006686f, -0.006322f,
-0.006016f, -0.005734f, -0.005631f, -0.005565f, -0.005747f, -0.005849f, -0.005977f, -0.005997f, -0.005813f, -0.005508f,
-0.005262f, -0.004913f, -0.004746f, -0.00468f, -0.004807f, -0.004906f, -0.005256f, -0.005381f, -0.005734f, -0.005843f,
-0.006188f, -0.006283f, -0.00652f, -0.006824f, -0.007056f, -0.007425f, -0.007874f, -0.008341f, -0.008915f, -0.009333f,
-0.009802f, -0.0103f, -0.010578f, -0.010823f, -0.011131f, -0.011363f, -0.011594f, -0.011962f, -0.012185f, -0.01244f,
-0.012822f, -0.012982f, -0.013181f, -0.013238f, -0.013503f, -0.013521f, -0.01353f, -0.013595f, -0.013545f, -0.013607f,
-0.013497f, -0.013376f, -0.01336f, -0.013366f, -0.013345f, -0.013161f, -0.013246f, -0.013072f, -0.013016f, -0.012998f,
-0.012973f, -0.012966f, -0.012886f, -0.012853f, -0.012751f, -0.01259f, -0.012505f, -0.012326f, -0.012372f, -0.012438f,
-0.012599f, -0.012734f, -0.012897f, -0.01294f, -0.012836f, -0.012609f, -0.012512f, -0.012329f, -0.012341f, -0.012553f,
-0.012815f, -0.012976f, -0.013303f, -0.013353f, -0.013411f, -0.013274f, -0.013227f, -0.013148f, -0.013142f, -0.013159f,
-0.013233f, -0.01326f, -0.013322f, -0.013167f, -0.013268f, -0.013192f, -0.01333f, -0.013484f, -0.013661f, -0.013622f,
-0.013678f, -0.013479f, -0.013376f, -0.013155f, -0.01311f, -0.01322f, -0.013376f, -0.013486f, -0.013677f, -0.013739f,
-0.013632f, -0.013519f, -0.013405f, -0.013409f, -0.013399f, -0.01346f, -0.013758f, -0.013704f, -0.013726f, -0.013604f,
-0.01344f, -0.013368f, -0.013477f, -0.013685f, -0.013945f, -0.014111f, -0.014372f, -0.014309f, -0.014117f, -0.013784f,
-0.013648f, -0.01362f, -0.013705f, -0.014007f, -0.014264f, -0.014471f, -0.014547f, -0.014394f, -0.014267f, -0.014091f,
-0.014032f, -0.014142f, -0.014212f, -0.014305f, -0.014449f, -0.014291f, -0.014136f, -0.01395f, -0.013964f, -0.014059f,
-0.014336f, -0.014606f, -0.014979f, -0.014936f, -0.014773f, -0.01436f, -0.014f, -0.013744f, -0.013599f, -0.013748f,
-0.01409f, -0.014359f, -0.014488f, -0.014506f, -0.014363f, -0.014131f, -0.01402f, -0.013809f, -0.014041f, -0.014058f,
-0.014184f, -0.01406f, -0.013843f, -0.013609f, -0.013256f, -0.013252f, -0.013321f, -0.01357f, -0.013948f, -0.014045f,
-0.014099f, -0.013867f, -0.01343f, -0.013021f, -0.012689f, -0.012679f, -0.012835f, -0.013106f, -0.013373f, -0.013437f,
-0.013235f, -0.012923f, -0.012666f, -0.012381f, -0.012298f, -0.012459f, -0.01258f, -0.012627f, -0.012648f, -0.012394f,
-0.012101f, -0.011772f, -0.011585f, -0.011661f, -0.01188f, -0.01201f, -0.01217f, -0.012064f, -0.011843f, -0.011395f,
-0.011121f, -0.010864f, -0.01095f, -0.011035f, -0.011198f, -0.011233f, -0.011099f, -0.0109f, -0.010507f, -0.010214f,
-0.010136f, -0.010156f, -0.010348f, -0.010435f, -0.01051f, -0.010348f, -0.010043f, -0.009612f, -0.009509f, -0.009431f,
-0.009512f, -0.009812f, -0.009872f, -0.009866f, -0.009616f, -0.009142f, -0.008648f, -0.008315f, -0.00813f, -0.00826f,
-0.008691f, -0.008865f, -0.009222f, -0.009007f, -0.008808f, -0.008356f, -0.007936f, -0.007677f, -0.007626f, -0.007676f,
-0.007849f, -0.007917f, -0.007713f, -0.00756f, -0.007227f, -0.00709f, -0.007006f, -0.007069f, -0.007283f, -0.007369f,
-0.007404f, -0.007216f, -0.006862f, -0.006436f, -0.006065f, -0.005927f, -0.005978f, -0.006063f, -0.006285f, -0.006218f,
-0.006271f, -0.006104f, -0.005919f, -0.005746f, -0.005708f, -0.00572f, -0.005746f, -0.005654f, -0.005456f, -0.005206f,
-0.004912f, -0.004538f, -0.004454f, -0.004591f, -0.004853f, -0.00508f, -0.005306f, -0.005265f, -0.004973f, -0.004583f,
-0.004152f, -0.003771f, -0.003613f, -0.003745f, -0.003896f, -0.00411f, -0.004262f, -0.004168f, -0.004047f, -0.003769f,
-0.003565f, -0.003432f, -0.0033f, -0.003312f, -0.003232f, -0.003227f, -0.003135f, -0.002981f, -0.002855f, -0.002745f,
-0.002763f, -0.002846f, -0.002872f, -0.002908f, -0.002787f, -0.002621f, -0.00237f, -0.002209f, -0.002017f, -0.001993f,
-0.00202f, -0.002073f, -0.002242f, -0.002141f, -0.002042f, -0.001889f, -0.001735f, -0.00159f, -0.001615f, -0.001461f,
-0.001639f, -0.001545f, -0.001577f, -0.001498f, -0.001371f, -0.001255f, -0.001146f, -0.001121f, -0.001103f, -0.001131f,
-0.001136f, -0.001052f, -0.00096f, -0.000666f, -0.00059f, -0.000448f, -0.000449f, -0.000476f, -0.000488f, -0.000571f,
-0.000641f, -0.00077f, -0.000703f, -0.000701f, -0.000462f, -0.000276f, -0.000161f, 0.000009f, 0.000142f, 0.000126f,
0.00016f, 0.000061f, -0.000124f, -0.000078f, -0.000044f, -0.000098f, 0.000086f, 0.000095f, 0.000209f, 0.000349f,
0.000257f, 0.000408f, 0.000436f, 0.000474f, 0.000574f, 0.000618f, 0.000737f, 0.000599f, 0.000612f, 0.000475f,
0.000412f, 0.000298f, 0.000392f, 0.000656f, 0.00086f, 0.001057f, 0.001029f, 0.001145f, 0.001024f, 0.000978f,
0.000749f, 0.000858f, 0.000886f, 0.000988f, 0.001048f, 0.001005f, 0.001001f, 0.000909f, 0.000887f, 0.001023f,
0.001119f, 0.001305f, 0.001445f, 0.001464f, 0.001409f, 0.001184f, 0.000912f, 0.000816f, 0.00073f, 0.000955f,
0.001285f, 0.001563f, 0.001857f, 0.001828f, 0.001658f, 0.001417f, 0.001074f, 0.000973f, 0.001017f, 0.001217f,
0.001433f, 0.001623f, 0.001759f, 0.001531f, 0.001439f, 0.001257f, 0.001142f, 0.001281f, 0.00152f, 0.001768f,
0.001897f, 0.001983f, 0.001704f, 0.001376f, 0.001202f, 0.001075f, 0.001274f, 0.001642f, 0.001909f, 0.002133f,
0.002215f, 0.001867f, 0.001598f, 0.001295f, 0.001138f, 0.001161f, 0.001553f, 0.001799f, 0.002064f, 0.002211f,
0.001901f, 0.001564f, 0.001318f, 0.001181f, 0.001323f, 0.001598f, 0.001953f, 0.002154f, 0.002158f, 0.001989f,
0.001556f, 0.001256f, 0.001184f, 0.001252f, 0.001612f, 0.001917f, 0.002263f, 0.002209f, 0.001953f, 0.001646f,
0.001301f, 0.001117f, 0.001266f, 0.001652f, 0.001973f, 0.002221f, 0.002194f, 0.001957f, 0.001463f, 0.001167f,
0.000964f, 0.001184f, 0.00158f, 0.002016f, 0.002328f, 0.002355f, 0.002046f, 0.00162f, 0.001218f, 0.000993f,
0.001038f, 0.001377f, 0.001877f, 0.002248f, 0.002405f, 0.002129f, 0.001705f, 0.00123f, 0.000981f, 0.000967f,
0.00124f, 0.001625f, 0.002049f, 0.002108f, 0.002067f, 0.001749f, 0.001387f, 0.001209f, 0.001209f, 0.001483f,
0.001719f, 0.001947f, 0.001909f, 0.001753f, 0.001301f, 0.001039f, 0.00098f, 0.001172f, 0.001587f, 0.002027f,
0.002304f, 0.00226f, 0.001967f, 0.001482f, 0.000988f, 0.000663f, 0.000736f, 0.001096f, 0.001576f, 0.00193f,
0.00206f, 0.001882f, 0.001588f, 0.001242f, 0.000955f, 0.001022f, 0.001355f, 0.001686f, 0.002008f, 0.002086f,
0.00184f, 0.001516f, 0.000989f, 0.00082f, 0.000722f, 0.00106f, 0.00143f, 0.001805f, 0.002122f, 0.001951f,
0.001736f, 0.001346f, 0.001048f, 0.000916f, 0.001028f, 0.001262f, 0.001496f, 0.001661f, 0.001595f, 0.001435f,
0.001229f, 0.001114f, 0.001217f, 0.001316f, 0.001608f, 0.00166f, 0.001767f, 0.001557f, 0.001283f, 0.000954f,
0.000847f, 0.000919f, 0.001075f, 0.00142f, 0.001661f, 0.001758f, 0.001712f, 0.001418f, 0.001217f, 0.000988f,
0.00104f, 0.001185f, 0.001457f, 0.001623f, 0.001732f, 0.001614f, 0.001452f, 0.001118f, 0.000935f, 0.00091f,
0.000994f, 0.001188f, 0.001544f, 0.001656f, 0.001711f, 0.00161f, 0.00145f, 0.001222f, 0.001133f, 0.001063f,
0.001161f, 0.001314f, 0.001378f, 0.001423f, 0.001411f, 0.001317f, 0.00128f, 0.001162f, 0.001222f, 0.001202f,
0.001274f, 0.001417f, 0.001447f, 0.001342f,
};
 
//const float TIR19[1024] = {
//0.0f, 0.004593f, -0.012355f, -0.036838f, -0.056687f, -0.052622f, -0.00964f, 0.061636f, 0.109545f, 0.068253f,
//-0.080585f, -0.282136f, -0.45279f, -0.522925f, -0.445755f, -0.208555f, 0.147615f, 0.535404f, 0.84988f, 1.0f,
//0.944994f, 0.707821f, 0.359235f, -0.013445f, -0.329085f, -0.532571f, -0.608219f, -0.578499f, -0.4875f, -0.378375f,
//-0.281348f, -0.210869f, -0.167608f, -0.143043f, -0.12819f, -0.121165f, -0.125567f, -0.14371f, -0.170971f, -0.199676f,
//-0.223994f, -0.237674f, -0.234827f, -0.210916f, -0.169113f, -0.119383f, -0.07356f, -0.040416f, -0.024257f, -0.026079f,
//-0.04495f, -0.07637f, -0.112346f, -0.14265f, -0.158411f, -0.15551f, -0.133273f, -0.095709f, -0.049668f, -0.004484f,
//0.030904f, 0.050853f, 0.053527f, 0.041879f, 0.020311f, -0.005216f, -0.030321f, -0.052529f, -0.071706f, -0.08883f,
//-0.103569f, -0.115534f, -0.122832f, -0.125189f, -0.122695f, -0.11638f, -0.107641f, -0.098202f, -0.089529f, -0.082243f,
//-0.075795f, -0.06946f, -0.062864f, -0.056093f, -0.050295f, -0.046427f, -0.045033f, -0.046256f, -0.049897f, -0.054786f,
//-0.059061f, -0.061666f, -0.061212f, -0.05766f, -0.051316f, -0.042781f, -0.033207f, -0.023561f, -0.015084f, -0.008902f,
//-0.005692f, -0.005388f, -0.008082f, -0.012875f, -0.018804f, -0.025482f, -0.032393f, -0.03887f, -0.045055f, -0.050493f,
//-0.05484f, -0.057964f, -0.059383f, -0.058304f, -0.055575f, -0.051095f, -0.046135f, -0.041259f, -0.036931f, -0.033119f,
//-0.029537f, -0.025246f, -0.020151f, -0.0135f, -0.005843f, 0.002975f, 0.011778f, 0.020075f, 0.027419f, 0.033467f,
//0.038276f, 0.041875f, 0.044803f, 0.04727f, 0.049504f, 0.05237f, 0.055399f, 0.058856f, 0.061958f, 0.064568f,
//0.066258f, 0.06675f, 0.065853f, 0.063797f, 0.060802f, 0.056972f, 0.052838f, 0.048705f, 0.044965f, 0.041575f,
//0.038828f, 0.036519f, 0.034913f, 0.033768f, 0.03329f, 0.0333f, 0.03397f, 0.035351f, 0.037228f, 0.039608f,
//0.04253f, 0.045657f, 0.048662f, 0.051695f, 0.054428f, 0.056875f, 0.059382f, 0.061859f, 0.064558f, 0.067378f,
//0.070169f, 0.072604f, 0.074646f, 0.076249f, 0.077374f, 0.078038f, 0.078445f, 0.078486f, 0.078072f, 0.0775f,
//0.076015f, 0.073866f, 0.071072f, 0.06783f, 0.064484f, 0.061047f, 0.058091f, 0.055109f, 0.052461f, 0.049673f,
//0.046853f, 0.044008f, 0.041268f, 0.039257f, 0.038031f, 0.037674f, 0.038204f, 0.039616f, 0.041475f, 0.043786f,
//0.046431f, 0.049454f, 0.052646f, 0.056242f, 0.060121f, 0.063997f, 0.067857f, 0.071503f, 0.074576f, 0.077344f,
//0.079507f, 0.08159f, 0.083557f, 0.08512f, 0.086407f, 0.08717f, 0.087007f, 0.086383f, 0.084856f, 0.082903f,
//0.080422f, 0.07767f, 0.0745f, 0.071142f, 0.067389f, 0.063435f, 0.059212f, 0.054988f, 0.050841f, 0.04688f,
//0.043121f, 0.039659f, 0.036653f, 0.033811f, 0.031623f, 0.029697f, 0.028463f, 0.027828f, 0.02778f, 0.028183f,
//0.028676f, 0.029329f, 0.029907f, 0.030405f, 0.031067f, 0.031871f, 0.03298f, 0.034288f, 0.035566f, 0.036608f,
//0.037352f, 0.037769f, 0.037803f, 0.037599f, 0.037197f, 0.03673f, 0.036187f, 0.035386f, 0.034169f, 0.032576f,
//0.03044f, 0.02806f, 0.025703f, 0.023602f, 0.021816f, 0.020241f, 0.018806f, 0.017353f, 0.015632f, 0.013815f,
//0.012077f, 0.010568f, 0.009375f, 0.00889f, 0.008841f, 0.009166f, 0.009539f, 0.009993f, 0.010303f, 0.010575f,
//0.011019f, 0.0119f, 0.01308f, 0.014638f, 0.016191f, 0.017454f, 0.018098f, 0.018397f, 0.018273f, 0.018638f,
//0.019395f, 0.020987f, 0.022562f, 0.024092f, 0.024309f, 0.023193f, 0.020607f, 0.016901f, 0.012379f, 0.008051f,
//0.004472f, 0.002084f, 0.000549f, 0.000072f, -0.000365f, -0.000687f, -0.00125f, -0.001934f, -0.002656f, -0.003339f,
//-0.003771f, -0.004243f, -0.004674f, -0.005223f, -0.005887f, -0.006223f, -0.00665f, -0.006566f, -0.006175f, -0.005315f,
//-0.004244f, -0.003068f, -0.002046f, -0.001138f, -0.000516f, -0.00004f, 0.000316f, 0.000778f, 0.001114f, 0.001853f,
//0.002533f, 0.00306f, 0.003772f, 0.004293f, 0.004616f, 0.004831f, 0.004803f, 0.004534f, 0.004061f, 0.003458f,
//0.00264f, 0.001885f, 0.001185f, 0.000622f, 0.000054f, -0.000478f, -0.000922f, -0.001385f, -0.001804f, -0.002203f,
//-0.002439f, -0.00236f, -0.002292f, -0.002017f, -0.001735f, -0.001324f, -0.001138f, -0.000865f, -0.000631f, -0.000076f,
//0.000363f, 0.001357f, 0.001983f, 0.00281f, 0.003396f, 0.003794f, 0.003993f, 0.004076f, 0.004261f, 0.004796f,
//0.005383f, 0.006096f, 0.006496f, 0.006701f, 0.006686f, 0.00624f, 0.00577f, 0.005166f, 0.004672f, 0.004425f,
//0.004115f, 0.003902f, 0.003661f, 0.003227f, 0.002838f, 0.002124f, 0.001745f, 0.001457f, 0.0013f, 0.001459f,
//0.001094f, 0.001212f, 0.000642f, 0.000409f, 0.00016f, 0.000329f, 0.00058f, 0.001363f, 0.002187f, 0.002974f,
//0.003566f, 0.003918f, 0.003998f, 0.00395f, 0.0039f, 0.004045f, 0.004343f, 0.004864f, 0.00541f, 0.005889f,
//0.006035f, 0.006277f, 0.006102f, 0.006082f, 0.005959f, 0.005973f, 0.005938f, 0.0059f, 0.005679f, 0.005461f,
//0.004999f, 0.0047f, 0.004413f, 0.004282f, 0.004395f, 0.004617f, 0.00473f, 0.004944f, 0.004916f, 0.004782f,
//0.004448f, 0.004198f, 0.003693f, 0.003511f, 0.003079f, 0.002975f, 0.002594f, 0.002535f, 0.002299f, 0.002f,
//0.001804f, 0.001456f, 0.001042f, 0.000641f, 0.000146f, -0.000131f, -0.000465f, -0.000819f, -0.000908f, -0.000986f,
//-0.001162f, -0.001257f, -0.001369f, -0.001653f, -0.001756f, -0.00191f, -0.002216f, -0.00225f, -0.002352f, -0.002304f,
//-0.002526f, -0.002455f, -0.002407f, -0.00245f, -0.002371f, -0.002449f, -0.002331f, -0.00223f, -0.002274f, -0.002344f,
//-0.002381f, -0.002233f, -0.002425f, -0.002295f, -0.002329f, -0.002406f, -0.002469f, -0.00255f, -0.002542f, -0.002597f,
//-0.002572f, -0.002491f, -0.002514f, -0.002429f, -0.00262f, -0.002808f, -0.003083f, -0.003295f, -0.003521f, -0.003588f,
//-0.003495f, -0.003288f, -0.003273f, -0.003169f, -0.003308f, -0.00366f, -0.004022f, -0.004225f, -0.004604f, -0.004626f,
//-0.004676f, -0.004512f, -0.004494f, -0.004453f, -0.004513f, -0.004597f, -0.004743f, -0.004821f, -0.004938f, -0.004799f,
//-0.004983f, -0.004946f, -0.005167f, -0.005382f, -0.0056f, -0.005552f, -0.005634f, -0.005423f, -0.005365f, -0.005187f,
//-0.005241f, -0.005465f, -0.005711f, -0.005874f, -0.006114f, -0.006181f, -0.006058f, -0.005958f, -0.005881f, -0.005957f,
//-0.006009f, -0.00614f, -0.006527f, -0.006461f, -0.006503f, -0.006385f, -0.006245f, -0.006236f, -0.006439f, -0.006728f,
//-0.00704f, -0.007208f, -0.007473f, -0.007343f, -0.007102f, -0.006748f, -0.00668f, -0.006746f, -0.00693f, -0.007337f,
//-0.007636f, -0.007845f, -0.007886f, -0.007675f, -0.007539f, -0.007376f, -0.007377f, -0.007575f, -0.0077f, -0.007838f,
//-0.008021f, -0.007839f, -0.007698f, -0.007548f, -0.007655f, -0.007837f, -0.008204f, -0.008515f, -0.008909f, -0.008782f,
//-0.008556f, -0.008092f, -0.007766f, -0.007608f, -0.007596f, -0.007915f, -0.008404f, -0.008736f, -0.008867f, -0.008864f,
//-0.008692f, -0.008455f, -0.008399f, -0.00824f, -0.008614f, -0.008685f, -0.008875f, -0.008756f, -0.008557f, -0.008373f,
//-0.008081f, -0.00823f, -0.008434f, -0.008812f, -0.009283f, -0.009369f, -0.009407f, -0.009126f, -0.008663f, -0.008307f,
//-0.00809f, -0.008265f, -0.008594f, -0.009001f, -0.009342f, -0.009407f, -0.00917f, -0.008854f, -0.008652f, -0.008447f,
//-0.0085f, -0.008819f, -0.009039f, -0.009143f, -0.009207f, -0.008951f, -0.008694f, -0.008434f, -0.008372f, -0.008611f,
//-0.008973f, -0.009176f, -0.009386f, -0.009266f, -0.009042f, -0.008597f, -0.008416f, -0.008276f, -0.008539f, -0.008754f,
//-0.00902f, -0.0091f, -0.008979f, -0.008805f, -0.008435f, -0.008235f, -0.008302f, -0.008461f, -0.008786f, -0.008938f,
//-0.009055f, -0.008889f, -0.008586f, -0.008186f, -0.008217f, -0.008261f, -0.008473f, -0.008897f, -0.008981f, -0.008982f,
//-0.008708f, -0.008222f, -0.007784f, -0.007586f, -0.007571f, -0.007903f, -0.008515f, -0.008734f, -0.009135f, -0.008827f,
//-0.008595f, -0.008114f, -0.00774f, -0.007597f, -0.007702f, -0.007891f, -0.008184f, -0.008306f, -0.008098f, -0.007981f,
//-0.007671f, -0.007628f, -0.007643f, -0.007815f, -0.008127f, -0.008243f, -0.008285f, -0.008069f, -0.007697f, -0.007296f,
//-0.007011f, -0.007021f, -0.007231f, -0.007433f, -0.007755f, -0.007692f, -0.007778f, -0.007599f, -0.007428f, -0.007292f,
//-0.007326f, -0.007407f, -0.007487f, -0.007415f, -0.00723f, -0.00701f, -0.006766f, -0.006458f, -0.006515f, -0.006801f,
//-0.007175f, -0.007448f, -0.007679f, -0.007575f, -0.007207f, -0.006786f, -0.006378f, -0.006078f, -0.006063f, -0.006364f,
//-0.006626f, -0.006913f, -0.007082f, -0.006946f, -0.006804f, -0.006503f, -0.00633f, -0.006257f, -0.006188f, -0.006284f,
//-0.00625f, -0.006302f, -0.00624f, -0.00611f, -0.006026f, -0.005966f, -0.006054f, -0.006196f, -0.006245f, -0.006297f,
//-0.006159f, -0.00599f, -0.005744f, -0.005632f, -0.005492f, -0.005556f, -0.005657f, -0.005763f, -0.005981f, -0.005853f,
//-0.005747f, -0.005593f, -0.005457f, -0.005344f, -0.005435f, -0.0053f, -0.005558f, -0.005459f, -0.005515f, -0.005432f,
//-0.005305f, -0.005203f, -0.005121f, -0.005139f, -0.005155f, -0.005214f, -0.005234f, -0.005145f, -0.005056f, -0.004744f,
//-0.004723f, -0.004619f, -0.004685f, -0.004761f, -0.004801f, -0.004911f, -0.004985f, -0.005114f, -0.004999f, -0.004977f,
//-0.004685f, -0.004496f, -0.004411f, -0.004266f, -0.004175f, -0.004259f, -0.004261f, -0.004408f, -0.004625f, -0.004541f,
//-0.004483f, -0.004534f, -0.004303f, -0.004304f, -0.00418f, -0.004039f, -0.00418f, -0.004013f, -0.004008f, -0.003984f,
//-0.003887f, -0.003863f, -0.003749f, -0.00394f, -0.003921f, -0.004075f, -0.004117f, -0.004212f, -0.004053f, -0.003726f,
//-0.003513f, -0.003333f, -0.003429f, -0.003332f, -0.003514f, -0.003574f, -0.003829f, -0.003657f, -0.003603f, -0.003471f,
//-0.003405f, -0.003461f, -0.003459f, -0.003555f, -0.003553f, -0.003369f, -0.003257f, -0.003053f, -0.002926f, -0.002949f,
//-0.003043f, -0.00331f, -0.003587f, -0.00362f, -0.003642f, -0.003307f, -0.002906f, -0.002622f, -0.002352f, -0.00248f,
//-0.002735f, -0.003022f, -0.003378f, -0.003404f, -0.003266f, -0.002975f, -0.002711f, -0.002513f, -0.002399f, -0.002709f,
//-0.002807f, -0.002991f, -0.003069f, -0.002845f, -0.002543f, -0.002273f, -0.002173f, -0.002126f, -0.002495f, -0.002855f,
//-0.002984f, -0.003042f, -0.002723f, -0.002264f, -0.001988f, -0.001794f, -0.001778f, -0.002245f, -0.002539f, -0.002827f,
//-0.002907f, -0.002777f, -0.002249f, -0.001971f, -0.001707f, -0.001608f, -0.002035f, -0.002417f, -0.002634f, -0.002698f,
//-0.002437f, -0.00207f, -0.001667f, -0.001494f, -0.001561f, -0.001803f, -0.002303f, -0.002572f, -0.002543f, -0.002368f,
//-0.00189f, -0.001548f, -0.001203f, -0.001358f, -0.001706f, -0.00205f, -0.002384f, -0.002487f, -0.002201f, -0.001694f,
//-0.00134f, -0.001114f, -0.001227f, -0.001549f, -0.002109f, -0.002355f, -0.002465f, -0.002084f, -0.001568f, -0.001084f,
//-0.000807f, -0.000884f, -0.001318f, -0.001809f, -0.002196f, -0.002327f, -0.00214f, -0.001655f, -0.001063f, -0.000705f,
//-0.000632f, -0.00105f, -0.00156f, -0.002046f, -0.002205f, -0.002082f, -0.00166f, -0.00118f, -0.000726f, -0.00075f,
//-0.000869f, -0.001277f, -0.001665f, -0.001785f, -0.001689f, -0.0013f, -0.001016f, -0.000782f, -0.00088f, -0.001088f,
//-0.001598f, -0.001813f, -0.001769f, -0.001453f, -0.000934f, -0.000464f, -0.000243f, -0.000406f, -0.000815f, -0.001372f,
//-0.001854f, -0.002077f, -0.001824f, -0.001297f, -0.000719f, -0.000369f, -0.000318f, -0.000611f, -0.000981f, -0.001349f,
//-0.001594f, -0.001405f, -0.000947f, -0.000565f, -0.000245f, -0.000244f, -0.000601f, -0.000982f, -0.001536f, -0.001601f,
//-0.001586f, -0.001085f, -0.000631f, -0.000238f, 0.000039f, -0.000272f, -0.000571f, -0.001017f, -0.001288f, -0.001335f,
//-0.001104f, -0.000776f, -0.0005f, -0.000342f, -0.000465f, -0.00067f, -0.00089f, -0.000973f, -0.000797f, -0.000654f,
//-0.000312f, -0.000293f, -0.000207f, -0.000489f, -0.000795f, -0.001117f, -0.001142f, -0.000966f, -0.000727f, -0.000312f,
//-0.000075f, -0.000031f, -0.000146f, -0.000519f, -0.000724f, -0.00093f, -0.000788f, -0.000568f, -0.000238f, -0.000077f,
//0.000001f, -0.000185f, -0.000385f, -0.000749f, -0.000886f, -0.000828f, -0.000661f, -0.000397f, 0.000012f, 0.000082f,
//0.000087f, -0.000079f, -0.000279f, -0.000523f, -0.000573f, -0.000597f, -0.000428f, -0.000226f, -0.000156f, -0.000116f,
//-0.000142f, -0.000255f, -0.000283f, -0.0004f,
//};

//****************************************************************************************************
public:
    float IR_Vis_L1[101] = {};
    float IR_Vis_L2[101] = {};
    float IR_Vis_R1[101] = {};
    float IR_Vis_R2[101] = {};

    float TIRFile_L[2048] = {};    
    float TIRFile_R[2048] = {};    

////R1.00 Default IR. Not used.
//float TIRFile_L[1024] = {
//0.001092f, 0.000651f, 0.000168f, -0.001426f, -0.005985f, -0.012783f, -0.021336f, -0.031383f, -0.031574f, -0.023176f,
//-0.01438f, -0.000028f, 0.086054f, 0.309884f, 0.480397f, 0.458541f, 0.367891f, 0.225462f, 0.068529f, 0.002825f,
//0.016023f, 0.072214f, 0.142697f, 0.170993f, 0.138628f, 0.070916f, 0.004249f, -0.027487f, -0.021912f, 0.006631f,
//0.033259f, 0.041151f, 0.030196f, 0.009715f, -0.009446f, -0.018807f, -0.019522f, -0.016483f, -0.016228f, -0.023085f,
//-0.036288f, -0.052437f, -0.067332f, -0.078943f, -0.08557f, -0.087104f, -0.084492f, -0.079373f, -0.073127f, -0.067695f,
//-0.062739f, -0.058256f, -0.053184f, -0.047927f, -0.043271f, -0.040784f, -0.04151f, -0.045209f, -0.050794f, -0.05645f,
//-0.060811f, -0.06309f, -0.063743f, -0.063824f, -0.064132f, -0.064939f, -0.066121f, -0.067352f, -0.067984f, -0.068102f,
//-0.067533f, -0.066361f, -0.064946f, -0.063427f, -0.062111f, -0.060981f, -0.060591f, -0.060496f, -0.060921f, -0.061402f,
//-0.061706f, -0.061751f, -0.06124f, -0.06065f, -0.059636f, -0.058549f, -0.057149f, -0.05528f, -0.053186f, -0.050657f,
//-0.048404f, -0.046255f, -0.044484f, -0.043122f, -0.042327f, -0.041944f, -0.042195f, -0.0429f, -0.043963f, -0.045439f,
//-0.047151f, -0.048953f, -0.050584f, -0.051788f, -0.05282f, -0.053258f, -0.053382f, -0.052879f, -0.05206f, -0.051101f,
//-0.049625f, -0.048075f, -0.046416f, -0.044563f, -0.042798f, -0.040819f, -0.038612f, -0.036185f, -0.033474f, -0.030538f,
//-0.027127f, -0.023784f, -0.020363f, -0.017012f, -0.013826f, -0.010789f, -0.008171f, -0.005949f, -0.003973f, -0.00226f,
//-0.000958f, -0.000071f, 0.000415f, 0.00085f, 0.000919f, 0.000832f, 0.00049f, 0.000186f, -0.000177f, -0.000528f,
//-0.000889f, -0.001072f, -0.001244f, -0.001415f, -0.001134f, -0.000998f, -0.000636f, -0.000248f, 0.000147f, 0.000786f,
//0.0013f, 0.001779f, 0.002448f, 0.003359f, 0.004301f, 0.005245f, 0.006275f, 0.00746f, 0.008642f, 0.009731f,
//0.011176f, 0.012307f, 0.013528f, 0.014598f, 0.015676f, 0.016437f, 0.017133f, 0.01765f, 0.017869f, 0.018368f,
//0.018598f, 0.018772f, 0.018805f, 0.018925f, 0.019004f, 0.019178f, 0.019575f, 0.020069f, 0.020349f, 0.020723f,
//0.021214f, 0.021779f, 0.022528f, 0.023257f, 0.024138f, 0.024949f, 0.025469f, 0.026269f, 0.027146f, 0.02786f,
//0.028709f, 0.029654f, 0.030531f, 0.031337f, 0.03194f, 0.032526f, 0.033245f, 0.03363f, 0.034208f, 0.03452f,
//0.034681f, 0.034793f, 0.034506f, 0.034243f, 0.034007f, 0.03362f, 0.033178f, 0.032695f, 0.031978f, 0.031177f,
//0.030405f, 0.029773f, 0.029202f, 0.028801f, 0.028304f, 0.027864f, 0.027335f, 0.026995f, 0.026919f, 0.026904f,
//0.026937f, 0.027207f, 0.027286f, 0.027407f, 0.027672f, 0.028096f, 0.028434f, 0.028651f, 0.029046f, 0.029303f,
//0.029411f, 0.02937f, 0.029382f, 0.029378f, 0.029309f, 0.029065f, 0.028816f, 0.028329f, 0.027524f, 0.026907f,
//0.025993f, 0.025216f, 0.024311f, 0.023465f, 0.022382f, 0.021179f, 0.020124f, 0.018966f, 0.018122f, 0.017107f,
//0.016187f, 0.015159f, 0.014288f, 0.013383f, 0.012327f, 0.01158f, 0.010631f, 0.009995f, 0.009238f, 0.008452f,
//0.007886f, 0.007103f, 0.006428f, 0.005878f, 0.005535f, 0.005065f, 0.004761f, 0.004388f, 0.00399f, 0.00391f,
//0.004332f, 0.004769f, 0.004953f, 0.005237f, 0.005175f, 0.004765f, 0.004619f, 0.004425f, 0.004503f, 0.004458f,
//0.004458f, 0.004376f, 0.004008f, 0.003726f, 0.003523f, 0.003378f, 0.003206f, 0.003099f, 0.003102f, 0.002943f,
//0.002837f, 0.002639f, 0.002471f, 0.002635f, 0.00251f, 0.002594f, 0.002551f, 0.00249f, 0.002247f, 0.002227f,
//0.002248f, 0.002277f, 0.00233f, 0.002308f, 0.002148f, 0.002085f, 0.00214f, 0.002143f, 0.002262f, 0.002426f,
//0.002329f, 0.00225f, 0.002154f, 0.002128f, 0.00192f, 0.001904f, 0.001985f, 0.001913f, 0.001775f, 0.001763f,
//0.001463f, 0.00121f, 0.00121f, 0.001223f, 0.001173f, 0.001098f, 0.001095f, 0.000859f, 0.000755f, 0.000915f,
//0.00094f, 0.001054f, 0.001069f, 0.001175f, 0.001039f, 0.000981f, 0.001187f, 0.001267f, 0.001542f, 0.001519f,
//0.001542f, 0.001525f, 0.001552f, 0.001717f, 0.001794f, 0.00196f, 0.001958f, 0.002088f, 0.002159f, 0.002026f,
//0.002131f, 0.002072f, 0.002091f, 0.002343f, 0.002308f, 0.002244f, 0.002202f, 0.002006f, 0.001975f, 0.002022f,
//0.002144f, 0.002246f, 0.002031f, 0.001926f, 0.001824f, 0.001832f, 0.001917f, 0.001822f, 0.001975f, 0.001899f,
//0.001818f, 0.001755f, 0.001738f, 0.001797f, 0.001725f, 0.001758f, 0.001813f, 0.001764f, 0.001682f, 0.001655f,
//0.001666f, 0.001606f, 0.001641f, 0.001582f, 0.001569f, 0.001497f, 0.001469f, 0.001366f, 0.001334f, 0.0013f,
//0.001189f, 0.001192f, 0.001116f, 0.000979f, 0.000924f, 0.000823f, 0.000785f, 0.000601f, 0.000573f, 0.000496f,
//0.00036f, 0.000244f, 0.000189f, 0.000004f, -0.00002f, -0.000151f, -0.000249f, -0.000345f, -0.000463f, -0.000571f,
//-0.000683f, -0.000732f, -0.000883f, -0.000926f, -0.001068f, -0.00114f, -0.00129f, -0.001283f, -0.001455f, -0.001484f,
//-0.001644f, -0.001696f, -0.001791f, -0.001862f, -0.001938f, -0.002049f, -0.002108f, -0.002238f, -0.002235f, -0.00237f,
//-0.002458f, -0.002503f, -0.002594f, -0.002653f, -0.002733f, -0.002801f, -0.002902f, -0.00289f, -0.003028f, -0.00308f,
//-0.003149f, -0.00319f, -0.003253f, -0.003315f, -0.003399f, -0.003465f, -0.003472f, -0.003544f, -0.003624f, -0.003664f,
//-0.003726f, -0.003764f, -0.003816f, -0.00385f, -0.004013f, -0.003866f, -0.004055f, -0.004093f, -0.004114f, -0.004135f,
//-0.004183f, -0.00422f, -0.004265f, -0.004359f, -0.004318f, -0.004405f, -0.004399f, -0.004472f, -0.004467f, -0.004548f,
//-0.004527f, -0.004597f, -0.004609f, -0.004649f, -0.004634f, -0.004727f, -0.004712f, -0.004736f, -0.004774f, -0.004785f,
//-0.004833f, -0.004819f, -0.004866f, -0.004882f, -0.004881f, -0.004911f, -0.004944f, -0.004923f, -0.004963f, -0.004966f,
//-0.004971f, -0.005031f, -0.005006f, -0.005002f, -0.005013f, -0.00507f, -0.005029f, -0.005038f, -0.005064f, -0.005058f,
//-0.005074f, -0.005054f, -0.005074f, -0.005093f, -0.005075f, -0.005065f, -0.005087f, -0.005031f, -0.005097f, -0.00508f,
//-0.005053f, -0.005086f, -0.005072f, -0.005042f, -0.005044f, -0.00508f, -0.005015f, -0.005051f, -0.005024f, -0.004997f,
//-0.005048f, -0.004983f, -0.004966f, -0.004999f, -0.004933f, -0.004971f, -0.004939f, -0.004899f, -0.004931f, -0.004895f,
//-0.004852f, -0.004904f, -0.004808f, -0.004848f, -0.004817f, -0.004779f, -0.004812f, -0.004752f, -0.004727f, -0.004747f,
//-0.004693f, -0.004684f, -0.004657f, -0.004654f, -0.004574f, -0.004616f, -0.004566f, -0.004575f, -0.004533f, -0.004482f,
//-0.004473f, -0.004434f, -0.00447f, -0.00437f, -0.004385f, -0.00437f, -0.004287f, -0.004347f, -0.00423f, -0.004233f,
//-0.004232f, -0.004194f, -0.004137f, -0.004125f, -0.004101f, -0.00407f, -0.004065f, -0.003984f, -0.00397f, -0.003943f,
//-0.00395f, -0.003874f, -0.00383f, -0.003865f, -0.003791f, -0.003748f, -0.003726f, -0.003724f, -0.003654f, -0.003627f,
//-0.003591f, -0.003595f, -0.003538f, -0.003461f, -0.003479f, -0.003448f, -0.003386f, -0.003347f, -0.003366f, -0.003321f,
//-0.003238f, -0.003236f, -0.003185f, -0.003188f, -0.003099f, -0.003107f, -0.003042f, -0.003038f, -0.002993f, -0.002919f,
//-0.002944f, -0.002847f, -0.002855f, -0.002827f, -0.002782f, -0.002708f, -0.002712f, -0.002696f, -0.002593f, -0.002625f,
//-0.002529f, -0.002544f, -0.002489f, -0.002461f, -0.002387f, -0.002432f, -0.002355f, -0.002322f, -0.002238f, -0.002267f,
//-0.002201f, -0.00217f, -0.002164f, -0.002113f, -0.002069f, -0.002017f, -0.00203f, -0.001929f, -0.001943f, -0.001908f,
//-0.001843f, -0.001833f, -0.001771f, -0.001778f, -0.001714f, -0.00167f, -0.00165f, -0.001642f, -0.001563f, -0.001563f,
//-0.001513f, -0.001486f, -0.001401f, -0.00143f, -0.001423f, -0.00134f, -0.00132f, -0.001274f, -0.001244f, -0.001214f,
//-0.001228f, -0.00111f, -0.001156f, -0.001133f, -0.001021f, -0.001031f, -0.000975f, -0.001012f, -0.00092f, -0.000888f,
//-0.00086f, -0.00089f, -0.000806f, -0.00077f, -0.000761f, -0.000708f, -0.000712f, -0.00066f, -0.000661f, -0.00057f,
//-0.000575f, -0.000587f, -0.000522f, -0.000479f, -0.000462f, -0.000437f, -0.00039f, -0.000432f, -0.00033f, -0.000322f,
//-0.000327f, -0.000257f, -0.00023f, -0.000222f, -0.000205f, -0.000189f, -0.000117f, -0.000155f, -0.000085f, -0.000058f,
//-0.000033f, -0.000015f, -0.000047f, 0.000046f, 0.000078f, 0.000038f, 0.0001f, 0.000109f, 0.000147f, 0.000172f,
//0.000174f, 0.000201f, 0.000246f, 0.000247f, 0.000268f, 0.000318f, 0.000273f, 0.000359f, 0.000357f, 0.000373f,
//0.000404f, 0.000419f, 0.000423f, 0.000469f, 0.000447f, 0.000502f, 0.000528f, 0.00054f, 0.000515f, 0.000562f,
//0.000635f, 0.000534f, 0.000647f, 0.000635f, 0.000656f, 0.000655f, 0.000686f, 0.00068f, 0.000727f, 0.000748f,
//0.000736f, 0.000773f, 0.000752f, 0.000809f, 0.000806f, 0.000777f, 0.000845f, 0.000855f, 0.00082f, 0.000884f,
//0.000891f, 0.000888f, 0.000931f, 0.000862f, 0.000963f, 0.00093f, 0.000963f, 0.000965f, 0.000964f, 0.000978f,
//0.000994f, 0.001052f, 0.000944f, 0.001062f, 0.000981f, 0.001073f, 0.001044f, 0.001062f, 0.001045f, 0.001124f,
//0.001059f, 0.001089f, 0.001083f, 0.001119f, 0.001152f, 0.001119f, 0.001081f, 0.001181f, 0.001123f, 0.001185f,
//0.001124f, 0.001188f, 0.001135f, 0.001205f, 0.001155f, 0.001205f, 0.001168f, 0.001188f, 0.001195f, 0.001193f,
//0.00122f, 0.001197f, 0.001226f, 0.001179f, 0.001252f, 0.00123f, 0.001224f, 0.001183f, 0.001276f, 0.00122f,
//0.001232f, 0.001243f, 0.001248f, 0.001221f, 0.001246f, 0.00124f, 0.001246f, 0.001239f, 0.001227f, 0.001294f,
//0.001224f, 0.001201f, 0.00124f, 0.001323f, 0.001187f, 0.001268f, 0.001244f, 0.00122f, 0.001249f, 0.001237f,
//0.001257f, 0.001225f, 0.00124f, 0.001215f, 0.001231f, 0.001269f, 0.00123f, 0.001197f, 0.001233f, 0.001211f,
//0.001254f, 0.001177f, 0.00123f, 0.001211f, 0.001234f, 0.001184f, 0.001194f, 0.001196f, 0.001195f, 0.001213f,
//0.001178f, 0.001171f, 0.001216f, 0.001144f, 0.00117f, 0.001174f, 0.001167f, 0.001156f, 0.001161f, 0.001104f,
//0.001162f, 0.001152f, 0.001165f, 0.001074f, 0.001142f, 0.001162f, 0.001055f, 0.001132f, 0.001092f, 0.00111f,
//0.001114f, 0.001043f, 0.001079f, 0.00111f, 0.001036f, 0.001066f, 0.001054f, 0.001055f, 0.001041f, 0.001023f,
//0.001056f, 0.001024f, 0.00099f, 0.001007f, 0.000989f, 0.001014f, 0.000976f, 0.000983f, 0.000991f, 0.000923f,
//0.000971f, 0.000953f, 0.000926f, 0.000932f, 0.000996f, 0.000845f, 0.000936f, 0.000892f, 0.000899f, 0.000902f,
//0.000869f, 0.000869f, 0.000873f, 0.000856f, 0.000845f, 0.000853f, 0.000823f, 0.000837f, 0.000803f, 0.000798f,
//0.000817f, 0.00082f, 0.000789f, 0.000733f, 0.000775f, 0.000795f, 0.000724f, 0.000746f, 0.000754f, 0.000705f,
//0.000768f, 0.000698f, 0.000702f, 0.000701f, 0.000678f, 0.000669f, 0.000692f, 0.000657f, 0.000682f, 0.000642f,
//0.000595f, 0.000672f, 0.000614f, 0.000636f, 0.000569f, 0.000623f, 0.000584f, 0.000593f, 0.000566f, 0.000555f,
//0.00054f, 0.000576f, 0.000537f, 0.000551f, 0.000521f, 0.000502f, 0.000498f, 0.000532f, 0.000473f, 0.000483f,
//0.000511f, 0.000423f, 0.000483f, 0.000441f, 0.000441f, 0.000447f, 0.00044f, 0.000392f, 0.000385f, 0.000407f,
//0.000416f, 0.000386f, 0.000347f, 0.000401f, 0.000325f, 0.000366f, 0.000324f, 0.000383f, 0.000307f, 0.000323f,
//0.000341f, 0.000295f, 0.0003f, 0.000286f, 0.000281f, 0.000269f, 0.000295f, 0.000267f, 0.000266f, 0.000237f,
//0.000227f, 0.000251f, 0.000225f, 0.000245f, 0.000207f, 0.000199f, 0.000205f, 0.000196f, 0.000191f, 0.000181f,
//0.000154f, 0.000208f, 0.000106f, 0.00019f, 0.000148f, 0.000104f, 0.000153f, 0.000121f, 0.000118f, 0.000101f,
//0.000137f, 0.000091f, 0.000069f, 0.000083f, 0.000122f, 0.00002f, 0.000111f, 0.00002f, 0.000095f, 0.000036f,
//0.000041f, 0.00006f, 0.000028f, 0.000034f, 0.000016f, 0.000007f, 0.000042f, 0.000029f, -0.000001f, -0.000034f,
//0.00006f, -0.000064f, -0.000022f, 0.000036f, -0.000061f, -0.000065f, -0.000027f, 0.000009f, -0.000094f, -0.000048f,
//-0.000058f, -0.000043f, -0.000067f, -0.000086f, -0.000072f, -0.000108f, -0.000054f, -0.000102f, -0.000103f, -0.000097f,
//-0.000116f, -0.000095f, -0.000104f, -0.000f
//};
//
////R1.00 1960 High
//float TIRFileB_L[2048] = {
//0.001374f, 0.001221f, 0.000542f, -0.001844f, -0.008481f, -0.019057f, -0.032557f, -0.047724f, -0.049229f, -0.033666f,
//-0.010334f, 0.022637f, 0.146343f, 0.465628f, 0.767336f, 0.799713f, 0.619332f, 0.263797f, -0.173559f, -0.49214f,
//-0.61452f, -0.546608f, -0.340235f, -0.114666f, 0.035044f, 0.084143f, 0.061469f, 0.026703f, 0.017401f, 0.041681f,
//0.077133f, 0.094801f, 0.081556f, 0.042751f, -0.004663f, -0.040469f, -0.05567f, -0.051695f, -0.038466f, -0.027748f,
//-0.025724f, -0.032266f, -0.042379f, -0.050943f, -0.052849f, -0.045567f, -0.029563f, -0.007995f, 0.014944f, 0.03402f,
//0.047043f, 0.053073f, 0.053784f, 0.050343f, 0.04351f, 0.032765f, 0.017612f, -0.001032f, -0.020811f, -0.038041f,
//-0.049387f, -0.052757f, -0.048608f, -0.039506f, -0.028708f, -0.018991f, -0.012082f, -0.008538f, -0.007593f, -0.008612f,
//-0.0105f, -0.012418f, -0.014094f, -0.01535f, -0.016433f, -0.017414f, -0.019078f, -0.021149f, -0.023858f, -0.026617f,
//-0.028884f, -0.030309f, -0.030399f, -0.029689f, -0.028054f, -0.026125f, -0.023963f, -0.021548f, -0.019257f, -0.016968f,
//-0.015553f, -0.015018f, -0.015653f, -0.01743f, -0.020349f, -0.02399f, -0.028281f, -0.032765f, -0.03704f, -0.040954f,
//-0.044221f, -0.046622f, -0.047869f, -0.047704f, -0.046563f, -0.044278f, -0.041413f, -0.037953f, -0.034484f, -0.03152f,
//-0.028814f, -0.026844f, -0.025605f, -0.024884f, -0.024818f, -0.024903f, -0.024835f, -0.024407f, -0.023419f, -0.021889f,
//-0.019564f, -0.017146f, -0.014757f, -0.012735f, -0.01134f, -0.010611f, -0.010824f, -0.011911f, -0.013518f, -0.015388f,
//-0.017465f, -0.019631f, -0.021773f, -0.023392f, -0.02474f, -0.025659f, -0.026321f, -0.026492f, -0.026323f, -0.025846f,
//-0.025194f, -0.024247f, -0.023244f, -0.022311f, -0.020964f, -0.019826f, -0.018611f, -0.017521f, -0.016623f, -0.015633f,
//-0.014905f, -0.014396f, -0.013801f, -0.012925f, -0.011938f, -0.010927f, -0.009847f, -0.00862f, -0.007432f, -0.006462f,
//-0.005213f, -0.004377f, -0.003619f, -0.003158f, -0.00281f, -0.002894f, -0.003142f, -0.003583f, -0.004311f, -0.00459f,
//-0.00486f, -0.004957f, -0.004988f, -0.004727f, -0.004306f, -0.003624f, -0.002539f, -0.001212f, -0.000131f, 0.000882f,
//0.001868f, 0.002806f, 0.003846f, 0.004794f, 0.005822f, 0.006699f, 0.007091f, 0.007619f, 0.008239f, 0.008696f,
//0.009299f, 0.010082f, 0.010859f, 0.011557f, 0.011964f, 0.012242f, 0.012642f, 0.012688f, 0.012933f, 0.012956f,
//0.012815f, 0.012646f, 0.012068f, 0.011526f, 0.011166f, 0.01085f, 0.01066f, 0.010608f, 0.010433f, 0.010213f,
//0.010087f, 0.010235f, 0.010608f, 0.011312f, 0.011996f, 0.012702f, 0.013208f, 0.013782f, 0.014594f, 0.015463f,
//0.01632f, 0.017355f, 0.018074f, 0.018622f, 0.019158f, 0.019787f, 0.020268f, 0.020498f, 0.020824f, 0.02097f,
//0.020875f, 0.020528f, 0.020202f, 0.019929f, 0.019694f, 0.019361f, 0.019093f, 0.018635f, 0.017813f, 0.017204f,
//0.01639f, 0.015832f, 0.015319f, 0.015034f, 0.014622f, 0.014103f, 0.013781f, 0.01343f, 0.013515f, 0.013534f,
//0.013666f, 0.01365f, 0.013728f, 0.013718f, 0.01343f, 0.013383f, 0.013099f, 0.01312f, 0.013044f, 0.012888f,
//0.01294f, 0.012737f, 0.012559f, 0.012491f, 0.012686f, 0.012769f, 0.012982f, 0.013071f, 0.013013f, 0.013224f,
//0.014075f, 0.015076f, 0.015714f, 0.016204f, 0.016009f, 0.015011f, 0.013995f, 0.01291f, 0.012272f, 0.011783f,
//0.011574f, 0.011465f, 0.011101f, 0.01079f, 0.010593f, 0.010514f, 0.010447f, 0.010462f, 0.010617f, 0.010581f,
//0.01051f, 0.010256f, 0.009948f, 0.010019f, 0.009843f, 0.009871f, 0.009779f, 0.009621f, 0.009191f, 0.008948f,
//0.008815f, 0.00876f, 0.008782f, 0.008736f, 0.008485f, 0.008272f, 0.008201f, 0.008116f, 0.008185f, 0.008352f,
//0.008211f, 0.007972f, 0.007643f, 0.007369f, 0.006901f, 0.006654f, 0.006632f, 0.00654f, 0.006376f, 0.006346f,
//0.00599f, 0.005597f, 0.005505f, 0.005546f, 0.005584f, 0.005595f, 0.005668f, 0.005435f, 0.005251f, 0.005384f,
//0.005445f, 0.005605f, 0.005642f, 0.005726f, 0.005478f, 0.005204f, 0.005231f, 0.005205f, 0.005439f, 0.005374f,
//0.005271f, 0.005071f, 0.004888f, 0.004892f, 0.004862f, 0.004958f, 0.00488f, 0.004916f, 0.004894f, 0.004595f,
//0.004508f, 0.004277f, 0.004133f, 0.00433f, 0.004296f, 0.004176f, 0.004038f, 0.003694f, 0.003505f, 0.003481f,
//0.003643f, 0.003863f, 0.003705f, 0.003544f, 0.003351f, 0.003287f, 0.003374f, 0.003303f, 0.003505f, 0.003489f,
//0.003396f, 0.003273f, 0.003189f, 0.003216f, 0.003124f, 0.003138f, 0.003211f, 0.003172f, 0.003054f, 0.002969f,
//0.002939f, 0.002847f, 0.002865f, 0.002803f, 0.002781f, 0.002695f, 0.002646f, 0.002515f, 0.002455f, 0.002418f,
//0.002303f, 0.002318f, 0.002273f, 0.00214f, 0.002083f, 0.001989f, 0.001973f, 0.001803f, 0.001789f, 0.00176f,
//0.001665f, 0.001575f, 0.001559f, 0.001406f, 0.00142f, 0.001346f, 0.001296f, 0.001249f, 0.001175f, 0.001103f,
//0.001025f, 0.001026f, 0.000921f, 0.000922f, 0.000824f, 0.000785f, 0.000659f, 0.000704f, 0.000574f, 0.000577f,
//0.000443f, 0.000408f, 0.000342f, 0.000302f, 0.00026f, 0.000173f, 0.000133f, 0.000015f, 0.000041f, -0.000067f,
//-0.000152f, -0.000185f, -0.000259f, -0.000302f, -0.000367f, -0.000424f, -0.000522f, -0.000493f, -0.000616f, -0.000675f,
//-0.000746f, -0.000782f, -0.000834f, -0.000892f, -0.00098f, -0.00106f, -0.001063f, -0.001124f, -0.001211f, -0.00126f,
//-0.00133f, -0.001372f, -0.001427f, -0.001462f, -0.001656f, -0.001508f, -0.001685f, -0.001756f, -0.001793f, -0.001812f,
//-0.001858f, -0.001899f, -0.001955f, -0.00208f, -0.002059f, -0.002157f, -0.002164f, -0.002252f, -0.002262f, -0.002363f,
//-0.002359f, -0.002444f, -0.002477f, -0.002537f, -0.002532f, -0.002646f, -0.002659f, -0.002697f, -0.002755f, -0.002787f,
//-0.002861f, -0.002868f, -0.002933f, -0.002974f, -0.002989f, -0.003036f, -0.003097f, -0.003095f, -0.003153f, -0.003182f,
//-0.003207f, -0.003301f, -0.00331f, -0.003319f, -0.003344f, -0.003433f, -0.00342f, -0.003443f, -0.003494f, -0.003515f,
//-0.003559f, -0.003562f, -0.003605f, -0.003657f, -0.003669f, -0.003677f, -0.003723f, -0.003682f, -0.003771f, -0.003795f,
//-0.003794f, -0.003856f, -0.003876f, -0.003864f, -0.003881f, -0.003949f, -0.003908f, -0.003965f, -0.003966f, -0.003956f,
//-0.004038f, -0.004004f, -0.003999f, -0.00406f, -0.004019f, -0.004083f, -0.004087f, -0.004065f, -0.004125f, -0.004123f,
//-0.004096f, -0.004178f, -0.004106f, -0.004163f, -0.004164f, -0.004145f, -0.004208f, -0.004177f, -0.004165f, -0.004211f,
//-0.004182f, -0.004192f, -0.004187f, -0.00421f, -0.004144f, -0.004208f, -0.004192f, -0.004233f, -0.004222f, -0.004185f,
//-0.004187f, -0.004164f, -0.004233f, -0.004158f, -0.004187f, -0.004203f, -0.004136f, -0.004221f, -0.004127f, -0.004135f,
//-0.004162f, -0.004155f, -0.004114f, -0.004117f, -0.004116f, -0.004108f, -0.004132f, -0.004068f, -0.004061f, -0.004051f,
//-0.004088f, -0.004036f, -0.003997f, -0.004057f, -0.004012f, -0.003977f, -0.003967f, -0.003988f, -0.003938f, -0.00392f,
//-0.003898f, -0.003926f, -0.003894f, -0.003821f, -0.00385f, -0.003848f, -0.003803f, -0.003771f, -0.003815f, -0.003802f,
//-0.003726f, -0.003726f, -0.003685f, -0.003707f, -0.00363f, -0.003647f, -0.003598f, -0.003611f, -0.003587f, -0.003518f,
//-0.003558f, -0.003475f, -0.003493f, -0.003489f, -0.003463f, -0.003391f, -0.0034f, -0.003406f, -0.003308f, -0.003347f,
//-0.003261f, -0.003286f, -0.00325f, -0.003235f, -0.003164f, -0.003226f, -0.003173f, -0.003145f, -0.003052f, -0.003083f,
//-0.003031f, -0.003006f, -0.003018f, -0.002985f, -0.002946f, -0.002892f, -0.002914f, -0.002817f, -0.002831f, -0.002815f,
//-0.002757f, -0.002752f, -0.002696f, -0.002714f, -0.002662f, -0.002617f, -0.0026f, -0.002608f, -0.002536f, -0.002538f,
//-0.002496f, -0.002471f, -0.002378f, -0.002408f, -0.002429f, -0.002359f, -0.002336f, -0.002286f, -0.002251f, -0.002222f,
//-0.002251f, -0.002134f, -0.002178f, -0.002178f, -0.00206f, -0.002055f, -0.001995f, -0.002044f, -0.001964f, -0.001924f,
//-0.001892f, -0.001939f, -0.001868f, -0.001824f, -0.001812f, -0.001756f, -0.001761f, -0.001714f, -0.00172f, -0.001622f,
//-0.001616f, -0.001642f, -0.001587f, -0.001534f, -0.001509f, -0.001483f, -0.001432f, -0.001486f, -0.00139f, -0.001369f,
//-0.001379f, -0.001308f, -0.001267f, -0.001255f, -0.001245f, -0.001239f, -0.001162f, -0.001199f, -0.001131f, -0.00109f,
//-0.001054f, -0.001032f, -0.001078f, -0.00099f, -0.000937f, -0.000978f, -0.000922f, -0.000907f, -0.000864f, -0.000828f,
//-0.000822f, -0.000796f, -0.000743f, -0.000736f, -0.000716f, -0.000659f, -0.000708f, -0.000624f, -0.000612f, -0.000594f,
//-0.000558f, -0.000536f, -0.000532f, -0.000482f, -0.000502f, -0.000445f, -0.000402f, -0.000378f, -0.000409f, -0.000368f,
//-0.000273f, -0.000375f, -0.000268f, -0.000262f, -0.000234f, -0.000233f, -0.0002f, -0.000204f, -0.000149f, -0.00011f,
//-0.000116f, -0.000075f, -0.000097f, -0.000038f, -0.000029f, -0.000066f, 0.000004f, 0.000035f, 0.000002f, 0.000072f,
//0.0001f, 0.000105f, 0.000159f, 0.000083f, 0.000184f, 0.000166f, 0.000206f, 0.000216f, 0.000216f, 0.000231f,
//0.000253f, 0.000334f, 0.000223f, 0.000338f, 0.000265f, 0.000365f, 0.000357f, 0.000385f, 0.000371f, 0.000466f,
//0.000411f, 0.000434f, 0.000428f, 0.00047f, 0.000525f, 0.000503f, 0.00045f, 0.000555f, 0.000513f, 0.000585f,
//0.00053f, 0.000598f, 0.00055f, 0.000628f, 0.000589f, 0.000646f, 0.000617f, 0.000638f, 0.000653f, 0.00066f,
//0.0007f, 0.000688f, 0.000725f, 0.000678f, 0.000758f, 0.000755f, 0.000753f, 0.000702f, 0.000803f, 0.000765f,
//0.000778f, 0.000797f, 0.000813f, 0.000788f, 0.000817f, 0.000821f, 0.000835f, 0.000836f, 0.000828f, 0.000914f,
//0.000857f, 0.000818f, 0.000854f, 0.000975f, 0.00085f, 0.000924f, 0.000913f, 0.000885f, 0.000917f, 0.000915f,
//0.000948f, 0.000924f, 0.000942f, 0.000921f, 0.00094f, 0.001f, 0.000977f, 0.000936f, 0.00097f, 0.000955f,
//0.001013f, 0.000939f, 0.000992f, 9.869999E-04f, 0.001024f, 0.000979f, 0.000983f, 0.00099f, 0.000997f, 0.00103f,
//0.001004f, 0.000995f, 0.001053f, 0.000984f, 0.001004f, 0.001019f, 0.001023f, 0.001019f, 0.001031f, 0.000969f,
//0.00103f, 0.001041f, 0.001074f, 0.000976f, 0.001037f, 0.001081f, 0.000969f, 0.001039f, 0.001011f, 0.001037f,
//0.001056f, 0.000981f, 0.00101f, 0.001061f, 0.000994f, 0.001021f, 0.001019f, 0.001028f, 0.001021f, 0.001003f,
//0.001045f, 0.001023f, 0.000982f, 0.000996f, 0.000982f, 0.001019f, 0.000993f, 0.001004f, 0.001024f, 0.000952f,
//0.000998f, 0.000993f, 0.000967f, 0.000975f, 0.001065f, 0.00091f, 9.860001E-04f, 0.000951f, 0.000961f, 0.000975f,
//0.000947f, 0.000947f, 0.000957f, 0.000948f, 0.000939f, 0.000952f, 0.000925f, 0.000942f, 0.000909f, 0.0009f,
//0.000927f, 0.000948f, 0.000925f, 0.000852f, 0.000887f, 0.000926f, 0.00086f, 0.000877f, 0.000897f, 0.000849f,
//0.000923f, 0.000861f, 0.000856f, 0.000853f, 0.000828f, 0.000816f, 0.000847f, 0.000823f, 0.000857f, 0.000822f,
//0.00076f, 0.000841f, 0.000797f, 0.000823f, 0.000751f, 0.000804f, 0.000773f, 0.000785f, 0.000759f, 0.000744f,
//0.000725f, 0.000771f, 0.000744f, 0.000763f, 0.000736f, 0.000708f, 0.000697f, 0.00074f, 0.000685f, 0.00069f,
//0.00073f, 0.000638f, 0.000692f, 0.000658f, 0.000657f, 0.00067f, 0.000671f, 0.000618f, 0.000597f, 0.000621f,
//0.000648f, 0.000629f, 0.000582f, 0.000639f, 0.000563f, 0.000598f, 0.000559f, 0.000629f, 0.000559f, 0.000564f,
//0.000589f, 0.000541f, 0.000537f, 0.000519f, 0.000512f, 0.000501f, 0.000537f, 0.00052f, 0.000521f, 0.000488f,
//0.000468f, 0.000493f, 0.000472f, 0.000498f, 0.00046f, 0.000443f, 0.000446f, 0.000439f, 0.000435f, 0.000426f,
//0.000394f, 0.000457f, 0.000351f, 0.000432f, 0.000404f, 0.000349f, 0.000396f, 0.00037f, 0.000367f, 0.000348f,
//0.000391f, 0.000349f, 0.000312f, 0.000318f, 0.000372f, 0.000265f, 0.000353f, 0.000265f, 0.00034f, 0.00029f,
//0.000286f, 0.000309f, 0.000277f, 0.000278f, 0.000255f, 0.000238f, 0.00028f, 0.000279f, 0.000245f, 0.000193f,
//0.000294f, 0.000169f, 0.000191f, 0.000267f, 0.000174f, 0.000148f, 0.000186f, 0.000248f, 0.000145f, 0.000176f,
//0.000169f, 0.00019f, 0.000167f, 0.000138f, 0.000146f, 0.000103f, 0.000162f, 0.00012f, 0.000113f, 0.000118f,
//0.000099f, 0.000122f, 0.00012f, 0.00000f
//};
//
////R1.00 1960 LOW
//float TIRFile_R[1024] = {
//0.001092f, 0.000651f, 0.000168f, -0.001426f, -0.005985f, -0.012783f, -0.021336f, -0.031383f, -0.031574f, -0.023176f,
//-0.01438f, -0.000028f, 0.086054f, 0.309884f, 0.480397f, 0.458541f, 0.367891f, 0.225462f, 0.068529f, 0.002825f,
//0.016023f, 0.072214f, 0.142697f, 0.170993f, 0.138628f, 0.070916f, 0.004249f, -0.027487f, -0.021912f, 0.006631f,
//0.033259f, 0.041151f, 0.030196f, 0.009715f, -0.009446f, -0.018807f, -0.019522f, -0.016483f, -0.016228f, -0.023085f,
//-0.036288f, -0.052437f, -0.067332f, -0.078943f, -0.08557f, -0.087104f, -0.084492f, -0.079373f, -0.073127f, -0.067695f,
//-0.062739f, -0.058256f, -0.053184f, -0.047927f, -0.043271f, -0.040784f, -0.04151f, -0.045209f, -0.050794f, -0.05645f,
//-0.060811f, -0.06309f, -0.063743f, -0.063824f, -0.064132f, -0.064939f, -0.066121f, -0.067352f, -0.067984f, -0.068102f,
//-0.067533f, -0.066361f, -0.064946f, -0.063427f, -0.062111f, -0.060981f, -0.060591f, -0.060496f, -0.060921f, -0.061402f,
//-0.061706f, -0.061751f, -0.06124f, -0.06065f, -0.059636f, -0.058549f, -0.057149f, -0.05528f, -0.053186f, -0.050657f,
//-0.048404f, -0.046255f, -0.044484f, -0.043122f, -0.042327f, -0.041944f, -0.042195f, -0.0429f, -0.043963f, -0.045439f,
//-0.047151f, -0.048953f, -0.050584f, -0.051788f, -0.05282f, -0.053258f, -0.053382f, -0.052879f, -0.05206f, -0.051101f,
//-0.049625f, -0.048075f, -0.046416f, -0.044563f, -0.042798f, -0.040819f, -0.038612f, -0.036185f, -0.033474f, -0.030538f,
//-0.027127f, -0.023784f, -0.020363f, -0.017012f, -0.013826f, -0.010789f, -0.008171f, -0.005949f, -0.003973f, -0.00226f,
//-0.000958f, -0.000071f, 0.000415f, 0.00085f, 0.000919f, 0.000832f, 0.00049f, 0.000186f, -0.000177f, -0.000528f,
//-0.000889f, -0.001072f, -0.001244f, -0.001415f, -0.001134f, -0.000998f, -0.000636f, -0.000248f, 0.000147f, 0.000786f,
//0.0013f, 0.001779f, 0.002448f, 0.003359f, 0.004301f, 0.005245f, 0.006275f, 0.00746f, 0.008642f, 0.009731f,
//0.011176f, 0.012307f, 0.013528f, 0.014598f, 0.015676f, 0.016437f, 0.017133f, 0.01765f, 0.017869f, 0.018368f,
//0.018598f, 0.018772f, 0.018805f, 0.018925f, 0.019004f, 0.019178f, 0.019575f, 0.020069f, 0.020349f, 0.020723f,
//0.021214f, 0.021779f, 0.022528f, 0.023257f, 0.024138f, 0.024949f, 0.025469f, 0.026269f, 0.027146f, 0.02786f,
//0.028709f, 0.029654f, 0.030531f, 0.031337f, 0.03194f, 0.032526f, 0.033245f, 0.03363f, 0.034208f, 0.03452f,
//0.034681f, 0.034793f, 0.034506f, 0.034243f, 0.034007f, 0.03362f, 0.033178f, 0.032695f, 0.031978f, 0.031177f,
//0.030405f, 0.029773f, 0.029202f, 0.028801f, 0.028304f, 0.027864f, 0.027335f, 0.026995f, 0.026919f, 0.026904f,
//0.026937f, 0.027207f, 0.027286f, 0.027407f, 0.027672f, 0.028096f, 0.028434f, 0.028651f, 0.029046f, 0.029303f,
//0.029411f, 0.02937f, 0.029382f, 0.029378f, 0.029309f, 0.029065f, 0.028816f, 0.028329f, 0.027524f, 0.026907f,
//0.025993f, 0.025216f, 0.024311f, 0.023465f, 0.022382f, 0.021179f, 0.020124f, 0.018966f, 0.018122f, 0.017107f,
//0.016187f, 0.015159f, 0.014288f, 0.013383f, 0.012327f, 0.01158f, 0.010631f, 0.009995f, 0.009238f, 0.008452f,
//0.007886f, 0.007103f, 0.006428f, 0.005878f, 0.005535f, 0.005065f, 0.004761f, 0.004388f, 0.00399f, 0.00391f,
//0.004332f, 0.004769f, 0.004953f, 0.005237f, 0.005175f, 0.004765f, 0.004619f, 0.004425f, 0.004503f, 0.004458f,
//0.004458f, 0.004376f, 0.004008f, 0.003726f, 0.003523f, 0.003378f, 0.003206f, 0.003099f, 0.003102f, 0.002943f,
//0.002837f, 0.002639f, 0.002471f, 0.002635f, 0.00251f, 0.002594f, 0.002551f, 0.00249f, 0.002247f, 0.002227f,
//0.002248f, 0.002277f, 0.00233f, 0.002308f, 0.002148f, 0.002085f, 0.00214f, 0.002143f, 0.002262f, 0.002426f,
//0.002329f, 0.00225f, 0.002154f, 0.002128f, 0.00192f, 0.001904f, 0.001985f, 0.001913f, 0.001775f, 0.001763f,
//0.001463f, 0.00121f, 0.00121f, 0.001223f, 0.001173f, 0.001098f, 0.001095f, 0.000859f, 0.000755f, 0.000915f,
//0.00094f, 0.001054f, 0.001069f, 0.001175f, 0.001039f, 0.000981f, 0.001187f, 0.001267f, 0.001542f, 0.001519f,
//0.001542f, 0.001525f, 0.001552f, 0.001717f, 0.001794f, 0.00196f, 0.001958f, 0.002088f, 0.002159f, 0.002026f,
//0.002131f, 0.002072f, 0.002091f, 0.002343f, 0.002308f, 0.002244f, 0.002202f, 0.002006f, 0.001975f, 0.002022f,
//0.002144f, 0.002246f, 0.002031f, 0.001926f, 0.001824f, 0.001832f, 0.001917f, 0.001822f, 0.001975f, 0.001899f,
//0.001818f, 0.001755f, 0.001738f, 0.001797f, 0.001725f, 0.001758f, 0.001813f, 0.001764f, 0.001682f, 0.001655f,
//0.001666f, 0.001606f, 0.001641f, 0.001582f, 0.001569f, 0.001497f, 0.001469f, 0.001366f, 0.001334f, 0.0013f,
//0.001189f, 0.001192f, 0.001116f, 0.000979f, 0.000924f, 0.000823f, 0.000785f, 0.000601f, 0.000573f, 0.000496f,
//0.00036f, 0.000244f, 0.000189f, 0.000004f, -0.00002f, -0.000151f, -0.000249f, -0.000345f, -0.000463f, -0.000571f,
//-0.000683f, -0.000732f, -0.000883f, -0.000926f, -0.001068f, -0.00114f, -0.00129f, -0.001283f, -0.001455f, -0.001484f,
//-0.001644f, -0.001696f, -0.001791f, -0.001862f, -0.001938f, -0.002049f, -0.002108f, -0.002238f, -0.002235f, -0.00237f,
//-0.002458f, -0.002503f, -0.002594f, -0.002653f, -0.002733f, -0.002801f, -0.002902f, -0.00289f, -0.003028f, -0.00308f,
//-0.003149f, -0.00319f, -0.003253f, -0.003315f, -0.003399f, -0.003465f, -0.003472f, -0.003544f, -0.003624f, -0.003664f,
//-0.003726f, -0.003764f, -0.003816f, -0.00385f, -0.004013f, -0.003866f, -0.004055f, -0.004093f, -0.004114f, -0.004135f,
//-0.004183f, -0.00422f, -0.004265f, -0.004359f, -0.004318f, -0.004405f, -0.004399f, -0.004472f, -0.004467f, -0.004548f,
//-0.004527f, -0.004597f, -0.004609f, -0.004649f, -0.004634f, -0.004727f, -0.004712f, -0.004736f, -0.004774f, -0.004785f,
//-0.004833f, -0.004819f, -0.004866f, -0.004882f, -0.004881f, -0.004911f, -0.004944f, -0.004923f, -0.004963f, -0.004966f,
//-0.004971f, -0.005031f, -0.005006f, -0.005002f, -0.005013f, -0.00507f, -0.005029f, -0.005038f, -0.005064f, -0.005058f,
//-0.005074f, -0.005054f, -0.005074f, -0.005093f, -0.005075f, -0.005065f, -0.005087f, -0.005031f, -0.005097f, -0.00508f,
//-0.005053f, -0.005086f, -0.005072f, -0.005042f, -0.005044f, -0.00508f, -0.005015f, -0.005051f, -0.005024f, -0.004997f,
//-0.005048f, -0.004983f, -0.004966f, -0.004999f, -0.004933f, -0.004971f, -0.004939f, -0.004899f, -0.004931f, -0.004895f,
//-0.004852f, -0.004904f, -0.004808f, -0.004848f, -0.004817f, -0.004779f, -0.004812f, -0.004752f, -0.004727f, -0.004747f,
//-0.004693f, -0.004684f, -0.004657f, -0.004654f, -0.004574f, -0.004616f, -0.004566f, -0.004575f, -0.004533f, -0.004482f,
//-0.004473f, -0.004434f, -0.00447f, -0.00437f, -0.004385f, -0.00437f, -0.004287f, -0.004347f, -0.00423f, -0.004233f,
//-0.004232f, -0.004194f, -0.004137f, -0.004125f, -0.004101f, -0.00407f, -0.004065f, -0.003984f, -0.00397f, -0.003943f,
//-0.00395f, -0.003874f, -0.00383f, -0.003865f, -0.003791f, -0.003748f, -0.003726f, -0.003724f, -0.003654f, -0.003627f,
//-0.003591f, -0.003595f, -0.003538f, -0.003461f, -0.003479f, -0.003448f, -0.003386f, -0.003347f, -0.003366f, -0.003321f,
//-0.003238f, -0.003236f, -0.003185f, -0.003188f, -0.003099f, -0.003107f, -0.003042f, -0.003038f, -0.002993f, -0.002919f,
//-0.002944f, -0.002847f, -0.002855f, -0.002827f, -0.002782f, -0.002708f, -0.002712f, -0.002696f, -0.002593f, -0.002625f,
//-0.002529f, -0.002544f, -0.002489f, -0.002461f, -0.002387f, -0.002432f, -0.002355f, -0.002322f, -0.002238f, -0.002267f,
//-0.002201f, -0.00217f, -0.002164f, -0.002113f, -0.002069f, -0.002017f, -0.00203f, -0.001929f, -0.001943f, -0.001908f,
//-0.001843f, -0.001833f, -0.001771f, -0.001778f, -0.001714f, -0.00167f, -0.00165f, -0.001642f, -0.001563f, -0.001563f,
//-0.001513f, -0.001486f, -0.001401f, -0.00143f, -0.001423f, -0.00134f, -0.00132f, -0.001274f, -0.001244f, -0.001214f,
//-0.001228f, -0.00111f, -0.001156f, -0.001133f, -0.001021f, -0.001031f, -0.000975f, -0.001012f, -0.00092f, -0.000888f,
//-0.00086f, -0.00089f, -0.000806f, -0.00077f, -0.000761f, -0.000708f, -0.000712f, -0.00066f, -0.000661f, -0.00057f,
//-0.000575f, -0.000587f, -0.000522f, -0.000479f, -0.000462f, -0.000437f, -0.00039f, -0.000432f, -0.00033f, -0.000322f,
//-0.000327f, -0.000257f, -0.00023f, -0.000222f, -0.000205f, -0.000189f, -0.000117f, -0.000155f, -0.000085f, -0.000058f,
//-0.000033f, -0.000015f, -0.000047f, 0.000046f, 0.000078f, 0.000038f, 0.0001f, 0.000109f, 0.000147f, 0.000172f,
//0.000174f, 0.000201f, 0.000246f, 0.000247f, 0.000268f, 0.000318f, 0.000273f, 0.000359f, 0.000357f, 0.000373f,
//0.000404f, 0.000419f, 0.000423f, 0.000469f, 0.000447f, 0.000502f, 0.000528f, 0.00054f, 0.000515f, 0.000562f,
//0.000635f, 0.000534f, 0.000647f, 0.000635f, 0.000656f, 0.000655f, 0.000686f, 0.00068f, 0.000727f, 0.000748f,
//0.000736f, 0.000773f, 0.000752f, 0.000809f, 0.000806f, 0.000777f, 0.000845f, 0.000855f, 0.00082f, 0.000884f,
//0.000891f, 0.000888f, 0.000931f, 0.000862f, 0.000963f, 0.00093f, 0.000963f, 0.000965f, 0.000964f, 0.000978f,
//0.000994f, 0.001052f, 0.000944f, 0.001062f, 0.000981f, 0.001073f, 0.001044f, 0.001062f, 0.001045f, 0.001124f,
//0.001059f, 0.001089f, 0.001083f, 0.001119f, 0.001152f, 0.001119f, 0.001081f, 0.001181f, 0.001123f, 0.001185f,
//0.001124f, 0.001188f, 0.001135f, 0.001205f, 0.001155f, 0.001205f, 0.001168f, 0.001188f, 0.001195f, 0.001193f,
//0.00122f, 0.001197f, 0.001226f, 0.001179f, 0.001252f, 0.00123f, 0.001224f, 0.001183f, 0.001276f, 0.00122f,
//0.001232f, 0.001243f, 0.001248f, 0.001221f, 0.001246f, 0.00124f, 0.001246f, 0.001239f, 0.001227f, 0.001294f,
//0.001224f, 0.001201f, 0.00124f, 0.001323f, 0.001187f, 0.001268f, 0.001244f, 0.00122f, 0.001249f, 0.001237f,
//0.001257f, 0.001225f, 0.00124f, 0.001215f, 0.001231f, 0.001269f, 0.00123f, 0.001197f, 0.001233f, 0.001211f,
//0.001254f, 0.001177f, 0.00123f, 0.001211f, 0.001234f, 0.001184f, 0.001194f, 0.001196f, 0.001195f, 0.001213f,
//0.001178f, 0.001171f, 0.001216f, 0.001144f, 0.00117f, 0.001174f, 0.001167f, 0.001156f, 0.001161f, 0.001104f,
//0.001162f, 0.001152f, 0.001165f, 0.001074f, 0.001142f, 0.001162f, 0.001055f, 0.001132f, 0.001092f, 0.00111f,
//0.001114f, 0.001043f, 0.001079f, 0.00111f, 0.001036f, 0.001066f, 0.001054f, 0.001055f, 0.001041f, 0.001023f,
//0.001056f, 0.001024f, 0.00099f, 0.001007f, 0.000989f, 0.001014f, 0.000976f, 0.000983f, 0.000991f, 0.000923f,
//0.000971f, 0.000953f, 0.000926f, 0.000932f, 0.000996f, 0.000845f, 0.000936f, 0.000892f, 0.000899f, 0.000902f,
//0.000869f, 0.000869f, 0.000873f, 0.000856f, 0.000845f, 0.000853f, 0.000823f, 0.000837f, 0.000803f, 0.000798f,
//0.000817f, 0.00082f, 0.000789f, 0.000733f, 0.000775f, 0.000795f, 0.000724f, 0.000746f, 0.000754f, 0.000705f,
//0.000768f, 0.000698f, 0.000702f, 0.000701f, 0.000678f, 0.000669f, 0.000692f, 0.000657f, 0.000682f, 0.000642f,
//0.000595f, 0.000672f, 0.000614f, 0.000636f, 0.000569f, 0.000623f, 0.000584f, 0.000593f, 0.000566f, 0.000555f,
//0.00054f, 0.000576f, 0.000537f, 0.000551f, 0.000521f, 0.000502f, 0.000498f, 0.000532f, 0.000473f, 0.000483f,
//0.000511f, 0.000423f, 0.000483f, 0.000441f, 0.000441f, 0.000447f, 0.00044f, 0.000392f, 0.000385f, 0.000407f,
//0.000416f, 0.000386f, 0.000347f, 0.000401f, 0.000325f, 0.000366f, 0.000324f, 0.000383f, 0.000307f, 0.000323f,
//0.000341f, 0.000295f, 0.0003f, 0.000286f, 0.000281f, 0.000269f, 0.000295f, 0.000267f, 0.000266f, 0.000237f,
//0.000227f, 0.000251f, 0.000225f, 0.000245f, 0.000207f, 0.000199f, 0.000205f, 0.000196f, 0.000191f, 0.000181f,
//0.000154f, 0.000208f, 0.000106f, 0.00019f, 0.000148f, 0.000104f, 0.000153f, 0.000121f, 0.000118f, 0.000101f,
//0.000137f, 0.000091f, 0.000069f, 0.000083f, 0.000122f, 0.00002f, 0.000111f, 0.00002f, 0.000095f, 0.000036f,
//0.000041f, 0.00006f, 0.000028f, 0.000034f, 0.000016f, 0.000007f, 0.000042f, 0.000029f, -0.000001f, -0.000034f,
//0.00006f, -0.000064f, -0.000022f, 0.000036f, -0.000061f, -0.000065f, -0.000027f, 0.000009f, -0.000094f, -0.000048f,
//-0.000058f, -0.000043f, -0.000067f, -0.000086f, -0.000072f, -0.000108f, -0.000054f, -0.000102f, -0.000103f, -0.000097f,
//-0.000116f, -0.000095f, -0.000104f, -0.000f
//};
//
////R1.00 1960 High
//float TIRFileB_R[1024] = {
//0.001374f, 0.001221f, 0.000542f, -0.001844f, -0.008481f, -0.019057f, -0.032557f, -0.047724f, -0.049229f, -0.033666f,
//-0.010334f, 0.022637f, 0.146343f, 0.465628f, 0.767336f, 0.799713f, 0.619332f, 0.263797f, -0.173559f, -0.49214f,
//-0.61452f, -0.546608f, -0.340235f, -0.114666f, 0.035044f, 0.084143f, 0.061469f, 0.026703f, 0.017401f, 0.041681f,
//0.077133f, 0.094801f, 0.081556f, 0.042751f, -0.004663f, -0.040469f, -0.05567f, -0.051695f, -0.038466f, -0.027748f,
//-0.025724f, -0.032266f, -0.042379f, -0.050943f, -0.052849f, -0.045567f, -0.029563f, -0.007995f, 0.014944f, 0.03402f,
//0.047043f, 0.053073f, 0.053784f, 0.050343f, 0.04351f, 0.032765f, 0.017612f, -0.001032f, -0.020811f, -0.038041f,
//-0.049387f, -0.052757f, -0.048608f, -0.039506f, -0.028708f, -0.018991f, -0.012082f, -0.008538f, -0.007593f, -0.008612f,
//-0.0105f, -0.012418f, -0.014094f, -0.01535f, -0.016433f, -0.017414f, -0.019078f, -0.021149f, -0.023858f, -0.026617f,
//-0.028884f, -0.030309f, -0.030399f, -0.029689f, -0.028054f, -0.026125f, -0.023963f, -0.021548f, -0.019257f, -0.016968f,
//-0.015553f, -0.015018f, -0.015653f, -0.01743f, -0.020349f, -0.02399f, -0.028281f, -0.032765f, -0.03704f, -0.040954f,
//-0.044221f, -0.046622f, -0.047869f, -0.047704f, -0.046563f, -0.044278f, -0.041413f, -0.037953f, -0.034484f, -0.03152f,
//-0.028814f, -0.026844f, -0.025605f, -0.024884f, -0.024818f, -0.024903f, -0.024835f, -0.024407f, -0.023419f, -0.021889f,
//-0.019564f, -0.017146f, -0.014757f, -0.012735f, -0.01134f, -0.010611f, -0.010824f, -0.011911f, -0.013518f, -0.015388f,
//-0.017465f, -0.019631f, -0.021773f, -0.023392f, -0.02474f, -0.025659f, -0.026321f, -0.026492f, -0.026323f, -0.025846f,
//-0.025194f, -0.024247f, -0.023244f, -0.022311f, -0.020964f, -0.019826f, -0.018611f, -0.017521f, -0.016623f, -0.015633f,
//-0.014905f, -0.014396f, -0.013801f, -0.012925f, -0.011938f, -0.010927f, -0.009847f, -0.00862f, -0.007432f, -0.006462f,
//-0.005213f, -0.004377f, -0.003619f, -0.003158f, -0.00281f, -0.002894f, -0.003142f, -0.003583f, -0.004311f, -0.00459f,
//-0.00486f, -0.004957f, -0.004988f, -0.004727f, -0.004306f, -0.003624f, -0.002539f, -0.001212f, -0.000131f, 0.000882f,
//0.001868f, 0.002806f, 0.003846f, 0.004794f, 0.005822f, 0.006699f, 0.007091f, 0.007619f, 0.008239f, 0.008696f,
//0.009299f, 0.010082f, 0.010859f, 0.011557f, 0.011964f, 0.012242f, 0.012642f, 0.012688f, 0.012933f, 0.012956f,
//0.012815f, 0.012646f, 0.012068f, 0.011526f, 0.011166f, 0.01085f, 0.01066f, 0.010608f, 0.010433f, 0.010213f,
//0.010087f, 0.010235f, 0.010608f, 0.011312f, 0.011996f, 0.012702f, 0.013208f, 0.013782f, 0.014594f, 0.015463f,
//0.01632f, 0.017355f, 0.018074f, 0.018622f, 0.019158f, 0.019787f, 0.020268f, 0.020498f, 0.020824f, 0.02097f,
//0.020875f, 0.020528f, 0.020202f, 0.019929f, 0.019694f, 0.019361f, 0.019093f, 0.018635f, 0.017813f, 0.017204f,
//0.01639f, 0.015832f, 0.015319f, 0.015034f, 0.014622f, 0.014103f, 0.013781f, 0.01343f, 0.013515f, 0.013534f,
//0.013666f, 0.01365f, 0.013728f, 0.013718f, 0.01343f, 0.013383f, 0.013099f, 0.01312f, 0.013044f, 0.012888f,
//0.01294f, 0.012737f, 0.012559f, 0.012491f, 0.012686f, 0.012769f, 0.012982f, 0.013071f, 0.013013f, 0.013224f,
//0.014075f, 0.015076f, 0.015714f, 0.016204f, 0.016009f, 0.015011f, 0.013995f, 0.01291f, 0.012272f, 0.011783f,
//0.011574f, 0.011465f, 0.011101f, 0.01079f, 0.010593f, 0.010514f, 0.010447f, 0.010462f, 0.010617f, 0.010581f,
//0.01051f, 0.010256f, 0.009948f, 0.010019f, 0.009843f, 0.009871f, 0.009779f, 0.009621f, 0.009191f, 0.008948f,
//0.008815f, 0.00876f, 0.008782f, 0.008736f, 0.008485f, 0.008272f, 0.008201f, 0.008116f, 0.008185f, 0.008352f,
//0.008211f, 0.007972f, 0.007643f, 0.007369f, 0.006901f, 0.006654f, 0.006632f, 0.00654f, 0.006376f, 0.006346f,
//0.00599f, 0.005597f, 0.005505f, 0.005546f, 0.005584f, 0.005595f, 0.005668f, 0.005435f, 0.005251f, 0.005384f,
//0.005445f, 0.005605f, 0.005642f, 0.005726f, 0.005478f, 0.005204f, 0.005231f, 0.005205f, 0.005439f, 0.005374f,
//0.005271f, 0.005071f, 0.004888f, 0.004892f, 0.004862f, 0.004958f, 0.00488f, 0.004916f, 0.004894f, 0.004595f,
//0.004508f, 0.004277f, 0.004133f, 0.00433f, 0.004296f, 0.004176f, 0.004038f, 0.003694f, 0.003505f, 0.003481f,
//0.003643f, 0.003863f, 0.003705f, 0.003544f, 0.003351f, 0.003287f, 0.003374f, 0.003303f, 0.003505f, 0.003489f,
//0.003396f, 0.003273f, 0.003189f, 0.003216f, 0.003124f, 0.003138f, 0.003211f, 0.003172f, 0.003054f, 0.002969f,
//0.002939f, 0.002847f, 0.002865f, 0.002803f, 0.002781f, 0.002695f, 0.002646f, 0.002515f, 0.002455f, 0.002418f,
//0.002303f, 0.002318f, 0.002273f, 0.00214f, 0.002083f, 0.001989f, 0.001973f, 0.001803f, 0.001789f, 0.00176f,
//0.001665f, 0.001575f, 0.001559f, 0.001406f, 0.00142f, 0.001346f, 0.001296f, 0.001249f, 0.001175f, 0.001103f,
//0.001025f, 0.001026f, 0.000921f, 0.000922f, 0.000824f, 0.000785f, 0.000659f, 0.000704f, 0.000574f, 0.000577f,
//0.000443f, 0.000408f, 0.000342f, 0.000302f, 0.00026f, 0.000173f, 0.000133f, 0.000015f, 0.000041f, -0.000067f,
//-0.000152f, -0.000185f, -0.000259f, -0.000302f, -0.000367f, -0.000424f, -0.000522f, -0.000493f, -0.000616f, -0.000675f,
//-0.000746f, -0.000782f, -0.000834f, -0.000892f, -0.00098f, -0.00106f, -0.001063f, -0.001124f, -0.001211f, -0.00126f,
//-0.00133f, -0.001372f, -0.001427f, -0.001462f, -0.001656f, -0.001508f, -0.001685f, -0.001756f, -0.001793f, -0.001812f,
//-0.001858f, -0.001899f, -0.001955f, -0.00208f, -0.002059f, -0.002157f, -0.002164f, -0.002252f, -0.002262f, -0.002363f,
//-0.002359f, -0.002444f, -0.002477f, -0.002537f, -0.002532f, -0.002646f, -0.002659f, -0.002697f, -0.002755f, -0.002787f,
//-0.002861f, -0.002868f, -0.002933f, -0.002974f, -0.002989f, -0.003036f, -0.003097f, -0.003095f, -0.003153f, -0.003182f,
//-0.003207f, -0.003301f, -0.00331f, -0.003319f, -0.003344f, -0.003433f, -0.00342f, -0.003443f, -0.003494f, -0.003515f,
//-0.003559f, -0.003562f, -0.003605f, -0.003657f, -0.003669f, -0.003677f, -0.003723f, -0.003682f, -0.003771f, -0.003795f,
//-0.003794f, -0.003856f, -0.003876f, -0.003864f, -0.003881f, -0.003949f, -0.003908f, -0.003965f, -0.003966f, -0.003956f,
//-0.004038f, -0.004004f, -0.003999f, -0.00406f, -0.004019f, -0.004083f, -0.004087f, -0.004065f, -0.004125f, -0.004123f,
//-0.004096f, -0.004178f, -0.004106f, -0.004163f, -0.004164f, -0.004145f, -0.004208f, -0.004177f, -0.004165f, -0.004211f,
//-0.004182f, -0.004192f, -0.004187f, -0.00421f, -0.004144f, -0.004208f, -0.004192f, -0.004233f, -0.004222f, -0.004185f,
//-0.004187f, -0.004164f, -0.004233f, -0.004158f, -0.004187f, -0.004203f, -0.004136f, -0.004221f, -0.004127f, -0.004135f,
//-0.004162f, -0.004155f, -0.004114f, -0.004117f, -0.004116f, -0.004108f, -0.004132f, -0.004068f, -0.004061f, -0.004051f,
//-0.004088f, -0.004036f, -0.003997f, -0.004057f, -0.004012f, -0.003977f, -0.003967f, -0.003988f, -0.003938f, -0.00392f,
//-0.003898f, -0.003926f, -0.003894f, -0.003821f, -0.00385f, -0.003848f, -0.003803f, -0.003771f, -0.003815f, -0.003802f,
//-0.003726f, -0.003726f, -0.003685f, -0.003707f, -0.00363f, -0.003647f, -0.003598f, -0.003611f, -0.003587f, -0.003518f,
//-0.003558f, -0.003475f, -0.003493f, -0.003489f, -0.003463f, -0.003391f, -0.0034f, -0.003406f, -0.003308f, -0.003347f,
//-0.003261f, -0.003286f, -0.00325f, -0.003235f, -0.003164f, -0.003226f, -0.003173f, -0.003145f, -0.003052f, -0.003083f,
//-0.003031f, -0.003006f, -0.003018f, -0.002985f, -0.002946f, -0.002892f, -0.002914f, -0.002817f, -0.002831f, -0.002815f,
//-0.002757f, -0.002752f, -0.002696f, -0.002714f, -0.002662f, -0.002617f, -0.0026f, -0.002608f, -0.002536f, -0.002538f,
//-0.002496f, -0.002471f, -0.002378f, -0.002408f, -0.002429f, -0.002359f, -0.002336f, -0.002286f, -0.002251f, -0.002222f,
//-0.002251f, -0.002134f, -0.002178f, -0.002178f, -0.00206f, -0.002055f, -0.001995f, -0.002044f, -0.001964f, -0.001924f,
//-0.001892f, -0.001939f, -0.001868f, -0.001824f, -0.001812f, -0.001756f, -0.001761f, -0.001714f, -0.00172f, -0.001622f,
//-0.001616f, -0.001642f, -0.001587f, -0.001534f, -0.001509f, -0.001483f, -0.001432f, -0.001486f, -0.00139f, -0.001369f,
//-0.001379f, -0.001308f, -0.001267f, -0.001255f, -0.001245f, -0.001239f, -0.001162f, -0.001199f, -0.001131f, -0.00109f,
//-0.001054f, -0.001032f, -0.001078f, -0.00099f, -0.000937f, -0.000978f, -0.000922f, -0.000907f, -0.000864f, -0.000828f,
//-0.000822f, -0.000796f, -0.000743f, -0.000736f, -0.000716f, -0.000659f, -0.000708f, -0.000624f, -0.000612f, -0.000594f,
//-0.000558f, -0.000536f, -0.000532f, -0.000482f, -0.000502f, -0.000445f, -0.000402f, -0.000378f, -0.000409f, -0.000368f,
//-0.000273f, -0.000375f, -0.000268f, -0.000262f, -0.000234f, -0.000233f, -0.0002f, -0.000204f, -0.000149f, -0.00011f,
//-0.000116f, -0.000075f, -0.000097f, -0.000038f, -0.000029f, -0.000066f, 0.000004f, 0.000035f, 0.000002f, 0.000072f,
//0.0001f, 0.000105f, 0.000159f, 0.000083f, 0.000184f, 0.000166f, 0.000206f, 0.000216f, 0.000216f, 0.000231f,
//0.000253f, 0.000334f, 0.000223f, 0.000338f, 0.000265f, 0.000365f, 0.000357f, 0.000385f, 0.000371f, 0.000466f,
//0.000411f, 0.000434f, 0.000428f, 0.00047f, 0.000525f, 0.000503f, 0.00045f, 0.000555f, 0.000513f, 0.000585f,
//0.00053f, 0.000598f, 0.00055f, 0.000628f, 0.000589f, 0.000646f, 0.000617f, 0.000638f, 0.000653f, 0.00066f,
//0.0007f, 0.000688f, 0.000725f, 0.000678f, 0.000758f, 0.000755f, 0.000753f, 0.000702f, 0.000803f, 0.000765f,
//0.000778f, 0.000797f, 0.000813f, 0.000788f, 0.000817f, 0.000821f, 0.000835f, 0.000836f, 0.000828f, 0.000914f,
//0.000857f, 0.000818f, 0.000854f, 0.000975f, 0.00085f, 0.000924f, 0.000913f, 0.000885f, 0.000917f, 0.000915f,
//0.000948f, 0.000924f, 0.000942f, 0.000921f, 0.00094f, 0.001f, 0.000977f, 0.000936f, 0.00097f, 0.000955f,
//0.001013f, 0.000939f, 0.000992f, 9.869999E-04f, 0.001024f, 0.000979f, 0.000983f, 0.00099f, 0.000997f, 0.00103f,
//0.001004f, 0.000995f, 0.001053f, 0.000984f, 0.001004f, 0.001019f, 0.001023f, 0.001019f, 0.001031f, 0.000969f,
//0.00103f, 0.001041f, 0.001074f, 0.000976f, 0.001037f, 0.001081f, 0.000969f, 0.001039f, 0.001011f, 0.001037f,
//0.001056f, 0.000981f, 0.00101f, 0.001061f, 0.000994f, 0.001021f, 0.001019f, 0.001028f, 0.001021f, 0.001003f,
//0.001045f, 0.001023f, 0.000982f, 0.000996f, 0.000982f, 0.001019f, 0.000993f, 0.001004f, 0.001024f, 0.000952f,
//0.000998f, 0.000993f, 0.000967f, 0.000975f, 0.001065f, 0.00091f, 9.860001E-04f, 0.000951f, 0.000961f, 0.000975f,
//0.000947f, 0.000947f, 0.000957f, 0.000948f, 0.000939f, 0.000952f, 0.000925f, 0.000942f, 0.000909f, 0.0009f,
//0.000927f, 0.000948f, 0.000925f, 0.000852f, 0.000887f, 0.000926f, 0.00086f, 0.000877f, 0.000897f, 0.000849f,
//0.000923f, 0.000861f, 0.000856f, 0.000853f, 0.000828f, 0.000816f, 0.000847f, 0.000823f, 0.000857f, 0.000822f,
//0.00076f, 0.000841f, 0.000797f, 0.000823f, 0.000751f, 0.000804f, 0.000773f, 0.000785f, 0.000759f, 0.000744f,
//0.000725f, 0.000771f, 0.000744f, 0.000763f, 0.000736f, 0.000708f, 0.000697f, 0.00074f, 0.000685f, 0.00069f,
//0.00073f, 0.000638f, 0.000692f, 0.000658f, 0.000657f, 0.00067f, 0.000671f, 0.000618f, 0.000597f, 0.000621f,
//0.000648f, 0.000629f, 0.000582f, 0.000639f, 0.000563f, 0.000598f, 0.000559f, 0.000629f, 0.000559f, 0.000564f,
//0.000589f, 0.000541f, 0.000537f, 0.000519f, 0.000512f, 0.000501f, 0.000537f, 0.00052f, 0.000521f, 0.000488f,
//0.000468f, 0.000493f, 0.000472f, 0.000498f, 0.00046f, 0.000443f, 0.000446f, 0.000439f, 0.000435f, 0.000426f,
//0.000394f, 0.000457f, 0.000351f, 0.000432f, 0.000404f, 0.000349f, 0.000396f, 0.00037f, 0.000367f, 0.000348f,
//0.000391f, 0.000349f, 0.000312f, 0.000318f, 0.000372f, 0.000265f, 0.000353f, 0.000265f, 0.00034f, 0.00029f,
//0.000286f, 0.000309f, 0.000277f, 0.000278f, 0.000255f, 0.000238f, 0.00028f, 0.000279f, 0.000245f, 0.000193f,
//0.000294f, 0.000169f, 0.000191f, 0.000267f, 0.000174f, 0.000148f, 0.000186f, 0.000248f, 0.000145f, 0.000176f,
//0.000169f, 0.00019f, 0.000167f, 0.000138f, 0.000146f, 0.000103f, 0.000162f, 0.00012f, 0.000113f, 0.000118f,
//0.000099f, 0.000122f, 0.00012f, 0.00000f
//};


//***************************************************************
// NOT USED YET - 128 sample Amp IRS  
//***************************************************************
/*
//DWOOD
const float miniAmp_01[128] = {
0.0f, 0.29546f, 0.896184f, 1.0f, 0.419778f, -0.165687f, -0.361772f, -0.237863f,
-0.031639f, 0.08147f, 0.06684f, -0.012403f, -0.078477f, -0.094718f, -0.071472f, -0.039686f,
-0.022632f, -0.024527f, -0.036052f, -0.046014f, -0.049116f, -0.04664f, -0.042729f, -0.040537f,
-0.040717f, -0.042139f, -0.043386f, -0.043751f, -0.043335f, -0.042615f, -0.041974f, -0.041519f,
-0.041145f, -0.040703f, -0.040112f, -0.039376f, -0.038542f, -0.037652f, -0.036726f, -0.03576f,
-0.034748f, -0.033687f, -0.032579f, -0.031431f, -0.030252f, -0.029047f, -0.027821f, -0.026578f,
-0.025324f, -0.024062f, -0.022796f, -0.02153f, -0.02027f, -0.019018f, -0.017778f, -0.016555f,
-0.015351f, -0.01417f, -0.013015f, -0.011887f, -0.010791f, -0.009727f, -0.008698f, -0.007706f,
-0.006753f, -0.005839f, -0.004966f, -0.004135f, -0.003347f, -0.002602f, -0.0019f, -0.001242f,
-0.000627f, -0.000056f, 0.000472f, 0.000957f, 0.001401f, 0.001804f, 0.002166f, 0.002489f,
0.002775f, 0.003023f, 0.003236f, 0.003415f, 0.003562f, 0.003677f, 0.003763f, 0.00382f,
0.003852f, 0.003858f, 0.003841f, 0.003803f, 0.003745f, 0.003669f, 0.003576f, 0.003469f,
0.003347f, 0.003214f, 0.003071f, 0.002918f, 0.002758f, 0.002591f, 0.00242f, 0.002245f,
0.002067f, 0.001888f, 0.001709f, 0.001529f, 0.001352f, 0.001177f, 0.001005f, 0.000837f,
0.000673f, 0.000515f, 0.000362f, 0.000215f, 0.000075f, -0.000058f, -0.000184f, -0.000302f,
-0.000413f, -0.000516f, -0.000611f, -0.000698f, -0.000777f, -0.000849f, -0.000912f, -0.000968f,
    };

    //DLXCL
    const float miniAmp_02[128] = {
   0.0f, 1.0f, 0.475635f, -0.237669f, -0.291379f, -0.209161f, -0.128355f, -0.073293f,
   -0.040242f, -0.021586f, -0.011412f, -0.005977f, -0.003111f, -0.001613f, -0.000834f, -0.00043f,
   -0.000222f, -0.000114f, -0.000059f, -0.00003f, -0.000016f, -0.000008f, -0.000004f, -0.000002f,
   -0.000001f, -0.000001f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
   0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    };

    //DrvA57E
    const float miniAmp_03[128] = {
0.0f, 0.279013f, 0.820036f, 1.0f, 0.769633f, 0.497905f, 0.293539f, 0.145467f,
0.024102f, -0.075606f, -0.152907f, -0.205722f, -0.236931f, -0.249869f, -0.24887f, -0.237312f,
-0.218518f, -0.195081f, -0.169324f, -0.14297f, -0.117393f, -0.093511f, -0.071954f, -0.05305f,
-0.036937f, -0.023576f, -0.012824f, -0.004452f, 0.001808f, 0.006249f, 0.009165f, 0.010838f,
0.01153f, 0.011475f, 0.010878f, 0.009911f, 0.00872f, 0.007418f, 0.006094f, 0.004816f,
0.003628f, 0.002561f, 0.001633f, 0.000848f, 0.000206f, -0.000302f, -0.000687f, -0.000962f,
-0.001144f, -0.001247f, -0.001286f, -0.001274f, -0.001225f, -0.001148f, -0.001053f, -0.000948f,
-0.000838f, -0.00073f, -0.000625f, -0.000527f, -0.000438f, -0.000358f, -0.000287f, -0.000227f,
-0.000175f, -0.000133f, -0.000098f, -0.00007f, -0.000048f, -0.000031f, -0.000019f, -0.00001f,
-0.000004f, 0.0f, 0.000002f, 0.000003f, 0.000003f, 0.000002f, 0.000001f, -0.000001f,
-0.000002f, -0.000003f, -0.000004f, -0.000005f, -0.000006f, -0.000006f, -0.000007f, -0.000007f,
-0.000007f, -0.000007f, -0.000007f, -0.000006f, -0.000006f, -0.000005f, -0.000005f, -0.000005f,
-0.000004f, -0.000004f, -0.000003f, -0.000003f, -0.000003f, -0.000002f, -0.000002f, -0.000002f,
-0.000001f, -0.000001f, -0.000001f, -0.000001f, -0.000001f, -0.000001f, -0.000001f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
    };

    //EVH100
    const float miniAmp_04[128] = {
0.0f, 0.319539f, 0.917159f, 1.0f, 0.555527f, 0.174912f, -0.007153f, -0.083417f,
-0.127959f, -0.159433f, -0.177613f, -0.184022f, -0.182698f, -0.177053f, -0.169031f, -0.159673f,
-0.149644f, -0.139417f, -0.129313f, -0.119528f, -0.110177f, -0.10132f, -0.092987f, -0.085182f,
-0.077898f, -0.071118f, -0.06482f, -0.05898f, -0.053572f, -0.048568f, -0.043944f, -0.039675f,
-0.035737f, -0.032107f, -0.028764f, -0.025688f, -0.022859f, -0.02026f, -0.017875f, -0.015688f,
-0.013685f, -0.011852f, -0.010176f, -0.008647f, -0.007253f, -0.005983f, -0.004829f, -0.003782f,
-0.002834f, -0.001977f, -0.001203f, -0.000507f, 0.000117f, 0.000676f, 0.001174f, 0.001617f,
0.002009f, 0.002354f, 0.002656f, 0.002918f, 0.003145f, 0.003339f, 0.003502f, 0.003638f,
0.003749f, 0.003838f, 0.003906f, 0.003955f, 0.003988f, 0.004005f, 0.004008f, 0.003999f,
0.003979f, 0.00395f, 0.003911f, 0.003865f, 0.003812f, 0.003753f, 0.003689f, 0.00362f,
0.003548f, 0.003472f, 0.003394f, 0.003313f, 0.00323f, 0.003147f, 0.003062f, 0.002977f,
0.002891f, 0.002805f, 0.002719f, 0.002634f, 0.002549f, 0.002465f, 0.002381f, 0.002299f,
0.002218f, 0.002138f, 0.00206f, 0.001983f, 0.001907f, 0.001833f, 0.00176f, 0.00169f,
0.00162f, 0.001553f, 0.001487f, 0.001422f, 0.00136f, 0.001299f, 0.001239f, 0.001182f,
0.001126f, 0.001071f, 0.001019f, 0.000968f, 0.000918f, 0.00087f, 0.000823f, 0.000778f,
0.000735f, 0.000692f, 0.000652f, 0.000612f, 0.000574f, 0.000537f, 0.000502f, 0.000467f,
    };

        //Reverend Red
        const float miniAmp_05[128] = {
0.0f, 0.138567f, 0.52079f, 0.892021f, 1.0f, 0.866217f, 0.605888f, 0.325216f,
0.088007f, -0.082442f, -0.189091f, -0.246747f, -0.272151f, -0.278973f, -0.276381f, -0.269555f,
-0.260912f, -0.251298f, -0.240865f, -0.229586f, -0.217477f, -0.204664f, -0.191355f, -0.177792f,
-0.164218f, -0.150841f, -0.137833f, -0.125325f, -0.113413f, -0.102162f, -0.091616f, -0.081799f,
-0.072721f, -0.06438f, -0.056764f, -0.049853f, -0.043621f, -0.038035f, -0.033059f, -0.028656f,
-0.024784f, -0.021403f, -0.018471f, -0.015948f, -0.013793f, -0.011968f, -0.010437f, -0.009166f,
-0.008121f, -0.007273f, -0.006595f, -0.00606f, -0.005646f, -0.005332f, -0.0051f, -0.004933f,
-0.004818f, -0.00474f, -0.00469f, -0.004659f, -0.004638f, -0.004621f, -0.004603f, -0.004579f,
-0.004547f, -0.004504f, -0.004448f, -0.004378f, -0.004294f, -0.004195f, -0.004082f, -0.003955f,
-0.003814f, -0.003662f, -0.003498f, -0.003324f, -0.003142f, -0.002951f, -0.002754f, -0.002552f,
-0.002346f, -0.002136f, -0.001924f, -0.001712f, -0.001499f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f, 0.0f,
};
*/






};
