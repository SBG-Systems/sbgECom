// STL headers
#include <iostream>
#include <iomanip>

// sbgCommonLib headers
#include <sbgCommon.h>

// sbgECom headers
#include <sbgEComLib.h>

// Project headers
#include <loggerManager/loggerEntry.h>
#include <loggerManager/loggerContext.h>

// Local headers
#include "loggerEntryEkfWaterData.h"

namespace sbg
{

//----------------------------------------------------------------------//
//- CLoggerEntryEkfWaterData                                           -//
//----------------------------------------------------------------------//

std::string CLoggerEntryEkfWaterData::getName() const
{
	return "ekfWaterData";
}

void CLoggerEntryEkfWaterData::writeHeaderToFile(const CLoggerContext &context)
{
	m_outFile	<< context.getTimeColTitle()	<< "\tvelocityN\tvelocityE\tvelocityD\tvelocityStdN\tvelocityStdE\tvelocityStdD\n";
	m_outFile	<< context.getTimeUnit()		<< "\t(m.s^-1)\t(m.s^-1)\t(m.s^-1)\t(m.s^-1)\t(m.s^-1)\t(m.s^-1)\n";
}

void CLoggerEntryEkfWaterData::writeDataToFile(const CLoggerContext &context, const SbgEComLogUnion &logData)
{
	const SbgEComLogEkfWaterData			&data = logData.ekfWaterData;

	m_outFile	<< context.fmtTime(data.timeStamp)									<< "\t"
				<< data.velocity[0]													<< "\t"
				<< data.velocity[1]													<< "\t"
				<< data.velocity[2]													<< "\t"
				<< data.velocityStdDev[0]											<< "\t"
				<< data.velocityStdDev[1]											<< "\t"
				<< data.velocityStdDev[2]											<< "\n";
}

void CLoggerEntryEkfWaterData::writeDataToConsole(const CLoggerContext &context, const SbgEComLogUnion &logData)
{
	const SbgEComLogEkfWaterData			&data = logData.ekfWaterData;

	std::cout	<< std::setw(12) << getName()										<< ": "
				<< std::setw(12) << data.velocity[0]
				<< std::setw(12) << data.velocity[1]
				<< std::setw(12) << data.velocity[2]
				<< std::setw(12) << data.velocityStdDev[0]
				<< std::setw(12) << data.velocityStdDev[1]
				<< std::setw(12) << data.velocityStdDev[2]							<< "\n";
}

}; // Namespace sbg
