#pragma once
struct EncodedIntegerParameters;
// Shared actual region encoding owner; integration boundary has0 source credit.
EncodedIntegerParameters* GetRegionStageParameters();

unsigned int EqualEncodedRegionStages(unsigned int first, unsigned int second);
unsigned int EqualEncodedTrackStages(unsigned int first, unsigned int second);
unsigned int EncodeTrackStage(unsigned int first, unsigned int second);
unsigned int AddEncodedRegionStages(unsigned int first, unsigned int second);
unsigned int DecodeRegionStage(unsigned int first, unsigned int second);
unsigned int AddEncodedTrackStages(unsigned int first, unsigned int second);
unsigned int DecodeTrackStage(unsigned int first, unsigned int second);
unsigned int EncodeRegionStage(unsigned int first, unsigned int second);

unsigned int LessEncodedRegionStages(unsigned int first, unsigned int second);
unsigned int MultiplyEncodedRegionStages(unsigned int first, unsigned int second);
unsigned int ApplyRegionStageCommand(unsigned int command, unsigned int value);
unsigned int EncodeRegionStagePointer(unsigned int first, unsigned int second);
