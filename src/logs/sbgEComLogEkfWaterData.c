// sbgCommonLib headers
#include <sbgCommon.h>

// Local headers
#include "sbgEComLogEkfWaterData.h"

//----------------------------------------------------------------------//
//- Public methods                                                     -//
//----------------------------------------------------------------------//

void sbgEComLogEkfWaterDataConstruct(SbgEComLogEkfWaterData *pLogData)
{
    assert(pLogData);

    memset(pLogData, 0, sizeof(*pLogData));
}

SbgErrorCode sbgEComLogEkfWaterDataReadFromStream(SbgEComLogEkfWaterData *pLogData, SbgStreamBuffer *pStreamBuffer)
{
    assert(pLogData);
    assert(pStreamBuffer);

    pLogData->timeStamp             = sbgStreamBufferReadUint32LE(pStreamBuffer);

    pLogData->velocity[0]           = sbgStreamBufferReadFloatLE(pStreamBuffer);
    pLogData->velocity[1]           = sbgStreamBufferReadFloatLE(pStreamBuffer);
    pLogData->velocity[2]           = sbgStreamBufferReadFloatLE(pStreamBuffer);

    pLogData->velocityStdDev[0]     = sbgStreamBufferReadFloatLE(pStreamBuffer);
    pLogData->velocityStdDev[1]     = sbgStreamBufferReadFloatLE(pStreamBuffer);
    pLogData->velocityStdDev[2]     = sbgStreamBufferReadFloatLE(pStreamBuffer);

    return sbgStreamBufferGetLastError(pStreamBuffer);
}

SbgErrorCode sbgEComLogEkfWaterDataWriteToStream(const SbgEComLogEkfWaterData *pLogData, SbgStreamBuffer *pStreamBuffer)
{
    assert(pLogData);
    assert(pStreamBuffer);

    sbgStreamBufferWriteUint32LE(pStreamBuffer, pLogData->timeStamp);

    sbgStreamBufferWriteFloatLE(pStreamBuffer,  pLogData->velocity[0]);
    sbgStreamBufferWriteFloatLE(pStreamBuffer,  pLogData->velocity[1]);
    sbgStreamBufferWriteFloatLE(pStreamBuffer,  pLogData->velocity[2]);

    sbgStreamBufferWriteFloatLE(pStreamBuffer,  pLogData->velocityStdDev[0]);
    sbgStreamBufferWriteFloatLE(pStreamBuffer,  pLogData->velocityStdDev[1]);
    sbgStreamBufferWriteFloatLE(pStreamBuffer,  pLogData->velocityStdDev[2]);

    return sbgStreamBufferGetLastError(pStreamBuffer);
}
