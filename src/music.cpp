#include <iostream>
#include "music.h"
#include "resources.h"

using namespace std;

Music::Music() : music(nullptr) {}

Music::Music(string file) : music(nullptr) {
    Open(file);
}

Music::~Music() {}

void Music::Play(int times) {
    if (music == nullptr) {
        cerr << "Erro: Música não carregada!" << endl;
        return;
    }
    
    // Diminui o volume da música em 50%
    Mix_VolumeMusic(MIX_MAX_VOLUME / 2);
    
    Mix_PlayMusic(music.get(), times);
}

void Music::Stop(int msToStop) {
    Mix_FadeOutMusic(msToStop);
}

void Music::Open(string file) {
    music = Resources::GetMusic(file);
    if (music == nullptr) {
        cerr << "Erro ao carregar música: " << Mix_GetError() << endl;
    }
}

bool Music::IsOpen() {
    return music != nullptr;
}   