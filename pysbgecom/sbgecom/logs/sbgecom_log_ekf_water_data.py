# -*- coding: utf-8 -*-
#
# ---------------------------------------------------------------------------------------
# *																						* |
# * file				sbgecom_log_ekf_water_data.py									* |
# * ingroup				logs															* |
# * author				SBG Systems														* |
# * date				August 28, 2026													* |
# *																						* |
# * brief				Parse EKF water data logs.										* |
# * description			python 3.*														* |
# *																						* |
# * copyright			Copyright (C) 2026, SBG Systems SAS. All rights reserved.		* |
# * beginlicense		The MIT license													* |
# *																						* |
# * Permission is hereby granted, free of charge, to any person obtaining a copy		* |
# * of this software and associated documentation files (the "Software"), to deal		* |
# * in the Software without restriction, including without limitation the rights		* |
# * to use, copy, modify, merge, publish, distribute, sublicense, and/or sell			* |
# * copies of the Software, and to permit persons to whom the Software is				* |
# * furnished to do so, subject to the following conditions:							* |
# *																						* |
# * The above copyright notice and this permission notice shall be included in all		* |
# * copies or substantial portions of the Software.										* |
# *																						* |
# * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR			* |
# * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,			* |
# * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE			* |
# * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER				* |
# * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM,		* |
# * OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE		* |
# * SOFTWARE.																			* |
# *																						* |
# * endlicense																			* |
# *																						* |
# ---------------------------------------------------------------------------------------

# Standard library
from dataclasses import dataclass, field
import struct

# Third party
import numpy as np

# Local application
from . import SbgEComLog

@dataclass
class SbgEComLogEkfWaterData(SbgEComLog):
	"""
	Data class that stores data for the SBG_ECOM_LOG_EKF_WATER_DATA message.
	"""

	name									= "ekfWaterData"							# Log name.

	"""
	Class members.
	"""
	time_stamp:							int = 0																		# Time in us since the sensor power up.
	velocity:							np.ndarray = field(default_factory=lambda: np.zeros(3, dtype=np.float32))	# North, East, Down water velocity, in m.s^-1.
	velocity_std_dev:					np.ndarray = field(default_factory=lambda: np.zeros(3, dtype=np.float32))	# North, East, Down water velocity standard deviation, in m.s^-1.

	def read(self, payload: bytearray):
		"""
		Parse data for the SBG_ECOM_LOG_EKF_WATER_DATA message and fill the corresponding object.

		Args:
			payload (bytearray):			Data payload.
		"""
		unpacked_data					= struct.unpack('<I3f3f', payload)
		self.time_stamp					= unpacked_data[0]
		self.velocity					= np.array(unpacked_data[1:4], dtype=np.float32)
		self.velocity_std_dev			= np.array(unpacked_data[4:7], dtype=np.float32)

	def write(self, buffer: bytearray):
		"""
		Write data for the SBG_ECOM_LOG_EKF_WATER_DATA message to the output stream buffer from the provided object.

		Args:
			buffer (bytearray):				Output stream buffer to write the log to.
		"""
		packed_data = struct.pack(
			'<I3f3f',
			self.time_stamp,
			self.velocity[0],
			self.velocity[1],
			self.velocity[2],
			self.velocity_std_dev[0],
			self.velocity_std_dev[1],
			self.velocity_std_dev[2]
		)

		buffer.extend(packed_data)

	def get_values(self) -> str:
		"""
		Return formatted values shared by file and console outputs.

		Returns:
			str:							Formatted values.
		"""
		data = (
			f"{self.velocity[0]:>12.6f}"
			f"{self.velocity[1]:>12.6f}"
			f"{self.velocity[2]:>12.6f}"
			f"{self.velocity_std_dev[0]:>12.6f}"
			f"{self.velocity_std_dev[1]:>12.6f}"
			f"{self.velocity_std_dev[2]:>12.6f}"
		)

		return data

	def write_header_to_file(self, context, file):
		"""
		Write the data header to the file.

		Args:
			context (LoggerContext):		Logger context and settings.
			file (file):					Output file to write data into.
		"""
		if file:
			file.write(
				f"{context.get_time_col_title():>12}{'velocityN':>12}{'velocityE':>12}{'velocityD':>12}{'velocityStdN':>12}{'velocityStdE':>12}{'velocityStdD':>12}\n"
				f"{context.get_time_unit():>12}{'(m.s^-1)':>12}{'(m.s^-1)':>12}{'(m.s^-1)':>12}{'(m.s^-1)':>12}{'(m.s^-1)':>12}{'(m.s^-1)':>12}\n"
			)
			file.flush()

	def write_to_file(self, context, file):
		"""
		Write the data log to the file.

		Args:
			context (LoggerContext):		Logger context and settings.
			file (file):					Output file to write data into.
		"""
		if file:
			file.write(
				f"{context.fmt_time(self.time_stamp):>12}"
				f"{self.get_values()}\n"
			)
			file.flush()

	def write_to_console(self, context):
		"""
		Write the data log to the console.

		Args:
			context (LoggerContext):		Logger context and settings.
		"""
		print(
			f"{self.get_name():>13}:"
			f"{self.get_values()}"
		)
