#include "MainComponent.h"


//==============================================================================
MainComponent::MainComponent()
    : state(Stopped)
{
    setSize(600, 400);

    formatManager.registerBasicFormats();
    transportSource.addChangeListener(this);

    addAndMakeVisible(&openButton);
    openButton.setButtonText("Open...");
    openButton.onClick = [this] { openButtonClicked(); };

    addAndMakeVisible(&playButton);
    playButton.setButtonText("Play");
    playButton.onClick = [this] { playButtonClicked(); };
    playButton.setColour(juce::TextButton::buttonColourId, juce::Colours::green);
    playButton.setEnabled(false);

    addAndMakeVisible(&stopButton);
    stopButton.setButtonText("Stop");
    stopButton.onClick = [this] { stopButtonClicked(); };
    stopButton.setColour(juce::TextButton::buttonColourId, juce::Colours::red);
    stopButton.setEnabled(false);
   // addAndMakeVisible(deviceSelector);
   // deviceSelector.reset(new juce::AudioDeviceSelectorComponent(
   //     deviceManager, 0, 2, 0, 2, false, false, true, false
   // ));
   //
 
}
MainComponent::~MainComponent()
{
}


void MainComponent::changeListenerCallback (juce::ChangeBroadcaster* source) {
    if (source == &transportSource)
    {
        if (transportSource.isPlaying())
            changeState(Playing);
        else
            changeState(Stopped);
    }
}

void MainComponent::changeState(TransportState newState)
{
    if (state != newState)
    {
        state = newState;
        switch (state)
        {
        case Stopped: // [3]
            stopButton.setEnabled(false);
            playButton.setEnabled(true);
            transportSource.setPosition(0.0);
            break;
        case Starting: // [4]
            playButton.setEnabled(false);
            transportSource.start();
            break;
        case Playing: // [5]
            stopButton.setEnabled(true);
            break;
        case Stopping: // [6]
            transportSource.stop();
            break;
        }
    }
}


void MainComponent::prepareToPlay(int samplesPerBlockExpected, double sampleRate)
{
    transportSource.prepareToPlay(samplesPerBlockExpected, sampleRate);
}

void MainComponent::getNextAudioBlock(const juce::AudioSourceChannelInfo& bufferToFill)
{
    if (readerSource.get() == nullptr)
    {
        bufferToFill.clearActiveBufferRegion();
        return;
    }

    transportSource.getNextAudioBlock(bufferToFill);
}

void MainComponent::releaseResources()
{
    transportSource.releaseResources();
}

void MainComponent::openButtonClicked()
{
    chooser = std::make_unique<juce::FileChooser>("Select a Wave file to play...",
        juce::File{},
        "*.wav"); // [7]
    auto chooserFlags = juce::FileBrowserComponent::openMode
        | juce::FileBrowserComponent::canSelectFiles;
    chooser->launchAsync(chooserFlags, [this](const juce::FileChooser& fc) // [8]
        {
            auto file = fc.getResult();
            if (file != juce::File{}) // [9]
            {
                auto* reader = formatManager.createReaderFor(file); // [10]
                if (reader != nullptr)
                {
                    auto newSource = std::make_unique<juce::AudioFormatReaderSource>(reader, true); // [11]
                    transportSource.setSource(newSource.get(), 0, nullptr, reader->sampleRate); // [12]
                    playButton.setEnabled(true); // [13]
                    readerSource.reset(newSource.release()); // [14]
                }
            }
        });
}

void MainComponent::playButtonClicked()
{
    changeState(Starting);
}

void MainComponent::stopButtonClicked()
{
    changeState(Stopping);
}
//================================
// 
// ==============================================
void MainComponent::paint(juce::Graphics& g)
{
    // (Our component is opaque, so we must completely fill the background with a solid colour)
}

void MainComponent::resized()
{
    auto area = getLocalBounds().reduced(20);
    auto buttonHeight = 40;

    openButton.setBounds(area.removeFromTop(buttonHeight).removeFromLeft(120));
    area.removeFromTop(10);
    playButton.setBounds(area.removeFromTop(buttonHeight).removeFromLeft(120));
    area.removeFromTop(10);
    stopButton.setBounds(area.removeFromTop(buttonHeight).removeFromLeft(120));
}
