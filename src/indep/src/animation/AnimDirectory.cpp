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
void UnloadSceneCandidateData(bChunk*) { TheAnimCandidateData = 0; }
void LoadSceneLoadData(bChunk* chunk)
{
    TheAnimDirectory = reinterpret_cast<AnimDirectory*>(chunk->GetData());
}
void UnloadSceneLoadData(bChunk*) { TheAnimDirectory = 0; }
int LoaderAnimDirectoryData(bChunk* chunk)
{
    if (chunk->GetID() == 0x80037050u) {
        bChunk* sub = chunk->GetFirstChunk();
        bChunk* last = chunk->GetLastChunk();
        for (; sub != last; sub = sub->GetNext()) {
            switch (sub->GetID()) {
            case 0x37060: LoadSceneLoadData(sub); break;
            case 0x37070: LoadSceneCandidateData(sub); break;
            }
        }
        return 1;
    }
    return 0;
}
int UnloaderAnimDirectoryData(bChunk* chunk)
{
    if (chunk->GetID() == 0x80037050u) {
        bChunk* sub = chunk->GetFirstChunk();
        bChunk* last = chunk->GetLastChunk();
        for (; sub != last; sub = sub->GetNext()) {
            switch (sub->GetID()) {
            case 0x37060: UnloadSceneLoadData(sub); break;
            case 0x37070: UnloadSceneCandidateData(sub); break;
            }
        }
        return 1;
    }
    return 0;
}
