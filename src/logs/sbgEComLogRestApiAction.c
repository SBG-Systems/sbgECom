// sbgCommonLib headers
#include <sbgCommon.h>
#include <streamBuffer/sbgStreamBuffer.h>

// Local headers
#include "sbgEComLogRestApiAction.h"

//----------------------------------------------------------------------//
//- Public methods                                                     -//
//----------------------------------------------------------------------//

void sbgEComLogRestApiActionConstruct(SbgEComLogRestApiAction *pLogData)
{
    assert(pLogData);

    memset(pLogData, 0, sizeof(*pLogData));
}

SbgErrorCode sbgEComLogRestApiActionReadFromStream(SbgEComLogRestApiAction *pLogData, SbgStreamBuffer *pStreamBuffer)
{
    SbgErrorCode                         errorCode;

    assert(pLogData);
    assert(pStreamBuffer);

    pLogData->timeStamp     = sbgStreamBufferReadUint32LE(pStreamBuffer);
    pLogData->statusCode    = sbgStreamBufferReadUint16LE(pStreamBuffer);

    errorCode = sbgStreamBufferGetLastError(pStreamBuffer);

    if (errorCode == SBG_NO_ERROR)
    {
        const char                          *pString;
        const char                          *pEnd;
        size_t                               stringSize;

        pString = sbgStreamBufferGetCursor(pStreamBuffer);
        pEnd    = memchr(pString, '\0', sbgStreamBufferGetSpace(pStreamBuffer));

        if (pEnd)
        {
            stringSize = pEnd - pString + 1;

            if (stringSize <= sizeof(pLogData->endpoint))
            {
                errorCode = sbgStreamBufferReadBuffer(pStreamBuffer, pLogData->endpoint, stringSize);
            }
            else
            {
                errorCode = SBG_BUFFER_OVERFLOW;
                SBG_LOG_ERROR(errorCode, "invalid endpoint size, maximum: %zu, actual: %zu", sizeof(pLogData->endpoint), stringSize);
            }
        }
        else
        {
            errorCode = SBG_INVALID_FRAME;
            SBG_LOG_ERROR(errorCode, "unable to find endpoint end");
        }

        if (errorCode == SBG_NO_ERROR)
        {
            pString = sbgStreamBufferGetCursor(pStreamBuffer);
            pEnd    = memchr(pString, '\0', sbgStreamBufferGetSpace(pStreamBuffer));

            if (pEnd)
            {
                stringSize = pEnd - pString + 1;

                if (stringSize <= sizeof(pLogData->content))
                {
                    errorCode = sbgStreamBufferReadBuffer(pStreamBuffer, pLogData->content, stringSize);
                }
                else
                {
                    errorCode = SBG_BUFFER_OVERFLOW;
                    SBG_LOG_ERROR(errorCode, "invalid content size, maximum: %zu, actual: %zu", sizeof(pLogData->content), stringSize);
                }
            }
            else
            {
                errorCode = SBG_INVALID_FRAME;
                SBG_LOG_ERROR(errorCode, "unable to find content end");
            }
        }
    }

    return errorCode;
}

SbgErrorCode sbgEComLogRestApiActionWriteToStream(const SbgEComLogRestApiAction *pLogData, SbgStreamBuffer *pStreamBuffer)
{
    SbgErrorCode                         errorCode;

    assert(pLogData);
    assert(pStreamBuffer);

    sbgStreamBufferWriteUint32LE(pStreamBuffer, pLogData->timeStamp);
    sbgStreamBufferWriteUint16LE(pStreamBuffer, pLogData->statusCode);

    errorCode = sbgStreamBufferGetLastError(pStreamBuffer);

    if (errorCode == SBG_NO_ERROR)
    {
        size_t                               stringSize;

        stringSize = strlen(pLogData->endpoint) + 1;

        if (stringSize <= sizeof(pLogData->endpoint))
        {
            errorCode = sbgStreamBufferWriteBuffer(pStreamBuffer, pLogData->endpoint, stringSize);
        }
        else
        {
            errorCode = SBG_BUFFER_OVERFLOW;
            SBG_LOG_ERROR(errorCode, "invalid endpoint size, maximum: %zu, actual: %zu", sizeof(pLogData->endpoint), stringSize);
        }

        if (errorCode == SBG_NO_ERROR)
        {
            stringSize = strlen(pLogData->content) + 1;

            if (stringSize <= sizeof(pLogData->content))
            {
                errorCode = sbgStreamBufferWriteBuffer(pStreamBuffer, pLogData->content, stringSize);
            }
            else
            {
                errorCode = SBG_BUFFER_OVERFLOW;
                SBG_LOG_ERROR(errorCode, "invalid content size, maximum: %zu, actual: %zu", sizeof(pLogData->content), stringSize);
            }
        }
    }

    return errorCode;
}
