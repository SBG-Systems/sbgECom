// sbgCommonLib headers
#include <sbgCommon.h>
#include <streamBuffer/sbgStreamBuffer.h>

// Project headers
#include <defs/sbgEComDefsAiding.h>

// Local headers
#include "sbgEComLogUsbl.h"

//----------------------------------------------------------------------//
//- Private definitions for status field                               -//
//----------------------------------------------------------------------//

#define SBG_ECOM_LOG_USBL_TIME_TYPE_SHIFT           (3u)                    /*!< Shift used to extract the USBL time type part. */

//----------------------------------------------------------------------//
//- Public methods                                                     -//
//----------------------------------------------------------------------//

SbgErrorCode sbgEComLogUsblReadFromStream(SbgEComLogUsbl *pLogData, SbgStreamBuffer *pStreamBuffer)
{
    assert(pStreamBuffer);
    assert(pLogData);

    pLogData->timeStamp         = sbgStreamBufferReadUint32LE(pStreamBuffer);
    pLogData->status            = sbgStreamBufferReadUint16LE(pStreamBuffer);

    pLogData->latitude          = sbgStreamBufferReadDoubleLE(pStreamBuffer);
    pLogData->longitude         = sbgStreamBufferReadDoubleLE(pStreamBuffer);

    pLogData->depth             = sbgStreamBufferReadFloatLE(pStreamBuffer);

    pLogData->latitudeAccuracy  = sbgStreamBufferReadFloatLE(pStreamBuffer);
    pLogData->longitudeAccuracy = sbgStreamBufferReadFloatLE(pStreamBuffer);
    pLogData->depthAccuracy     = sbgStreamBufferReadFloatLE(pStreamBuffer);

    pLogData->informationAge    = sbgStreamBufferReadUint32LE(pStreamBuffer);

    return sbgStreamBufferGetLastError(pStreamBuffer);
}

SbgErrorCode sbgEComLogUsblWriteToStream(const SbgEComLogUsbl *pLogData, SbgStreamBuffer *pStreamBuffer)
{
    assert(pStreamBuffer);
    assert(pLogData);

    sbgStreamBufferWriteUint32LE(pStreamBuffer, pLogData->timeStamp);
    sbgStreamBufferWriteUint16LE(pStreamBuffer, pLogData->status);

    sbgStreamBufferWriteDoubleLE(pStreamBuffer, pLogData->latitude);
    sbgStreamBufferWriteDoubleLE(pStreamBuffer, pLogData->longitude);

    sbgStreamBufferWriteFloatLE(pStreamBuffer,  pLogData->depth);

    sbgStreamBufferWriteFloatLE(pStreamBuffer,  pLogData->latitudeAccuracy);
    sbgStreamBufferWriteFloatLE(pStreamBuffer,  pLogData->longitudeAccuracy);
    sbgStreamBufferWriteFloatLE(pStreamBuffer,  pLogData->depthAccuracy);

    sbgStreamBufferWriteUint32LE(pStreamBuffer, pLogData->informationAge);

    return sbgStreamBufferGetLastError(pStreamBuffer);
}

//----------------------------------------------------------------------//
//- Public setters/getters                                             -//
//----------------------------------------------------------------------//

void sbgEComLogUsblSetTimeType(SbgEComLogUsbl *pLogData, SbgEComAidingTimeType timeType)
{
    assert(pLogData);
    assert(timeType <= SBG_ECOM_AIDING_TIME_TYPE_MASK);

    pLogData->status &= ~(SBG_ECOM_AIDING_TIME_TYPE_MASK << SBG_ECOM_LOG_USBL_TIME_TYPE_SHIFT);
    pLogData->status |= ((uint16_t)timeType & SBG_ECOM_AIDING_TIME_TYPE_MASK) << SBG_ECOM_LOG_USBL_TIME_TYPE_SHIFT;
}

SbgEComAidingTimeType sbgEComLogUsblGetTimeType(const SbgEComLogUsbl *pLogData)
{
    assert(pLogData);

    return (SbgEComAidingTimeType)((pLogData->status >> SBG_ECOM_LOG_USBL_TIME_TYPE_SHIFT) & SBG_ECOM_AIDING_TIME_TYPE_MASK);
}

//----------------------------------------------------------------------//
//- DEPRECATED - Used for backward compatibility                       -//
//----------------------------------------------------------------------//

SbgErrorCode sbgEComBinaryLogParseUsblData(SbgStreamBuffer *pStreamBuffer, SbgEComLogUsbl *pLogData)
{
    return sbgEComLogUsblReadFromStream(pLogData, pStreamBuffer);
}

SbgErrorCode sbgEComBinaryLogWriteUsblData(SbgStreamBuffer *pStreamBuffer, const SbgEComLogUsbl *pLogData)
{
    return sbgEComLogUsblWriteToStream(pLogData, pStreamBuffer);
}
