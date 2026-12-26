#include "../Identifiers/Resources.hpp"
#include "AnimDirectory.hpp"
#include "../../bware/inc/bChunk.hpp"

class CAnimCandidateData;
extern CAnimCandidateData* TheAnimCandidateData;
#pragma bss_seg(".bss$094")
AnimDirectory* TheAnimDirectory;
#pragma bss_seg(MW_ZERO_SECTION)

void LoadSceneCandidateData(bChunk* chunk)
{
    TheAnimCandidateData = reinterpret_cast<CAnimCandidateData*>(chunk->GetData());
}
void UnloadSceneCandidateData(bChunk* chunk) { TheAnimCandidateData = 0; }
void LoadSceneLoadData(bChunk* chunk)
{
    TheAnimDirectory = reinterpret_cast<AnimDirectory*>(chunk->GetData());
}
void UnloadSceneLoadData(bChunk* chunk) { TheAnimDirectory = 0; }
int LoaderAnimDirectoryData(bChunk* chunk)
{
    if (chunk->GetID() == WORLD_CHUNK_ANIMATION_DIRECTORY) {
        bChunk* childChunk = chunk->GetFirstChunk();
        bChunk* last = chunk->GetLastChunk();
        for (; childChunk != last; childChunk = childChunk->GetNext()) {
            switch (childChunk->GetID()) {
            case WORLD_CHUNK_SCENE_LOAD_DATA: LoadSceneLoadData(childChunk); break;
            case WORLD_CHUNK_SCENE_CANDIDATES: LoadSceneCandidateData(childChunk); break;
            }
        }
        return 1;
    }
    return 0;
}
int UnloaderAnimDirectoryData(bChunk* chunk)
{
    if (chunk->GetID() == WORLD_CHUNK_ANIMATION_DIRECTORY) {
        bChunk* childChunk = chunk->GetFirstChunk();
        bChunk* last = chunk->GetLastChunk();
        for (; childChunk != last; childChunk = childChunk->GetNext()) {
            switch (childChunk->GetID()) {
            case WORLD_CHUNK_SCENE_LOAD_DATA: UnloadSceneLoadData(childChunk); break;
            case WORLD_CHUNK_SCENE_CANDIDATES: UnloadSceneCandidateData(childChunk); break;
            }
        }
        return 1;
    }
    return 0;
}
