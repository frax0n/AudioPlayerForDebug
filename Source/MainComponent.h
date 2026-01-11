#pragma once

#include <JuceHeader.h>
//==============================================================================
/*
    This component lives inside our window, and this is where you should put all
    your controls and content.
*/
class MainComponent  : public juce::Component,
    public juce::ChangeListener
{
public:

    
    //==============================================================================
    MainComponent();
    ~MainComponent() override;

    //==============================================================================
    void paint (juce::Graphics&) override;
    void resized() override;

private:

    enum TransportState {
        Stopped,
        Starting,
        Playing,
        Stopping
    };
    juce::AudioFormatManager formatManager;
    std::unique_ptr<juce::AudioFormatReaderSource> readerSource;
    juce::AudioTransportSource transportSource;
    TransportState state;

    juce::TextButton openButton;
    juce::TextButton playButton;
    juce::TextButton stopButton;

    std::unique_ptr<juce::FileChooser> chooser;
    // 🔹 Functions to handle button actions
    void openButtonClicked();
    void playButtonClicked();
    void stopButtonClicked();
    void changeListenerCallback(juce::ChangeBroadcaster* source) override;

    void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate);
    void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill);
    void MainComponent::releaseResources();
    //::unique_ptr<juce::AudioDeviceSelectorComponent> deviceSelector;

    void changeState(TransportState newState);
    //==============================================================================
    // Your private member variables go here...


    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (MainComponent)
};
