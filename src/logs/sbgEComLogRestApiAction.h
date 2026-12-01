/*!
 * \file            sbgEComLogRestApiAction.h
 * \ingroup         binaryLogs
 * \author          SBG Systems
 * \date            July 09, 2026
 *
 * \brief           REST API actions related logs.
 *
 * \copyright       Copyright (C) 2007-2026, SBG Systems SAS. All rights reserved.
 * \beginlicense    The MIT license
 *
 * Permission is hereby granted, free of charge, to any person obtaining a copy
 * of this software and associated documentation files (the "Software"), to deal
 * in the Software without restriction, including without limitation the rights
 * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell
 * copies of the Software, and to permit persons to whom the Software is
 * furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in all
 * copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,
 * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE
 * SOFTWARE.
 *
 * \endlicense
 */

#ifndef SBG_ECOM_LOG_REST_API_ACTION_H
#define SBG_ECOM_LOG_REST_API_ACTION_H

// sbgCommonLib headers
#include <sbgCommon.h>
#include <streamBuffer/sbgStreamBuffer.h>

#ifdef __cplusplus
extern "C" {
#endif

//----------------------------------------------------------------------//
//- Constant definitions                                               -//
//----------------------------------------------------------------------//

#define SBG_ECOM_REST_API_ACTION_MAX_ENDPOINT_SIZE                  (256)                   /*!< Maximum endpoint size in bytes that can be stored. */
#define SBG_ECOM_REST_API_ACTION_MAX_CONTENT_SIZE                   (3824)                  /*!< Maximum content size in bytes that can be stored. */

//----------------------------------------------------------------------//
//- Log structure definitions                                          -//
//----------------------------------------------------------------------//

/*!
 * Structure that stores data for the SBG_ECOM_LOG_REST_API_ACTION message.
 */
typedef struct _SbgEComLogRestApiAction
{
    uint32_t         timeStamp;                                                             /*!< Time in us since the sensor power up. */
    uint16_t         statusCode;                                                            /*!< Status code. */
    char             endpoint[SBG_ECOM_REST_API_ACTION_MAX_ENDPOINT_SIZE];                  /*!< Endpoint, null-terminated. */
    char             content[SBG_ECOM_REST_API_ACTION_MAX_CONTENT_SIZE];                    /*!< Content, null-terminated. */
} SbgEComLogRestApiAction;

//----------------------------------------------------------------------//
//- Public methods                                                     -//
//----------------------------------------------------------------------//

/*!
 * Construct an empty / zero initialized instance.
 *
 * \param[in]   pLogData                    Log instance.
 */
void sbgEComLogRestApiActionConstruct(SbgEComLogRestApiAction *pLogData);

/*!
 * Parse data for the SBG_ECOM_LOG_REST_API_ACTION message and fill the corresponding structure.
 *
 * \param[in]   pLogData                    Log structure instance to fill.
 * \param[in]   pStreamBuffer               Input stream buffer to read the log from.
 * \return                                  SBG_NO_ERROR if a valid log has been read from the stream buffer.
 */
SbgErrorCode sbgEComLogRestApiActionReadFromStream(SbgEComLogRestApiAction *pLogData, SbgStreamBuffer *pStreamBuffer);

/*!
 * Write data for the SBG_ECOM_LOG_REST_API_ACTION message to the output stream buffer from the provided structure.
 *
 * \param[in]   pLogData                    Log structure instance to write.
 * \param[out]  pStreamBuffer               Output stream buffer to write the log to.
 * \return                                  SBG_NO_ERROR if the log has been written to the stream buffer.
 */
SbgErrorCode sbgEComLogRestApiActionWriteToStream(const SbgEComLogRestApiAction *pLogData, SbgStreamBuffer *pStreamBuffer);

#ifdef __cplusplus
}
#endif

#endif // SBG_ECOM_LOG_REST_API_ACTION_H
