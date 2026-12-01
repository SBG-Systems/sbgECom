# -*- coding: utf-8 -*-
#
# ---------------------------------------------------------------------------------------
# *																						* |
# * file				sbgecom_log_rest_api_action.py									* |
# * ingroup				logs															* |
# * author				SBG Systems														* |
# * date				28 July 2026													* |
# *																						* |
# * brief				REST API actions related logs.									* |
# * description			python 3.*														* |
# *																						* |
# * copyright			Copyright (C) 2007-2026, SBG Systems SAS. All rights reserved.	* |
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
from dataclasses import dataclass
import struct

# Local application
from . import SbgEComLog

@dataclass
class SbgEComLogRestApiAction(SbgEComLog):
	"""
	Data class that stores data for the SBG_ECOM_LOG_REST_API_ACTION message.
	"""

	MAX_ENDPOINT_SIZE						= 256								# Maximum endpoint size in bytes that can be stored.
	MAX_CONTENT_SIZE						= 3824								# Maximum content size in bytes that can be stored.

	name									= "restApiAction"					# Log name.

	"""
	Class members.
	"""
	time_stamp:							int = None								# Time in us since the sensor power up.
	status_code:						int = None								# Status code.
	endpoint:							str = None								# Endpoint.
	content:							str = None								# Content.

	def read(self, payload: bytearray):
		"""
		Parse data for the SBG_ECOM_LOG_REST_API_ACTION message and fill the corresponding object.

		Args:
			payload (bytearray):			Data payload.
		"""
		offset = 0

		#
		# Header
		#
		header_format = '<IH'
		header_size = struct.calcsize(header_format)

		self.time_stamp, self.status_code = struct.unpack(header_format, payload[offset:offset + header_size])
		offset += header_size

		#
		# Endpoint
		#
		endpoint_end = payload.find(b'\x00', offset)

		if endpoint_end == -1:
			raise ValueError("unable to find endpoint end")

		endpoint_size = endpoint_end - offset + 1

		if endpoint_size > self.MAX_ENDPOINT_SIZE:
			raise ValueError(f"invalid endpoint size, maximum: {self.MAX_ENDPOINT_SIZE}, actual: {endpoint_size}")

		self.endpoint = payload[offset:endpoint_end].decode('utf-8')
		offset = endpoint_end + 1

		#
		# Content
		#
		content_end = payload.find(b'\x00', offset)

		if content_end == -1:
			raise ValueError("unable to find content end")

		content_size = content_end - offset + 1

		if content_size > self.MAX_CONTENT_SIZE:
			raise ValueError(f"invalid content size, maximum: {self.MAX_CONTENT_SIZE}, actual: {content_size}")

		self.content = payload[offset:content_end].decode('utf-8')

	def write(self, buffer: bytearray):
		"""
		Write data for the SBG_ECOM_LOG_REST_API_ACTION message to the output stream buffer from the provided object.

		Args:
			buffer (bytearray):				Output stream buffer to write the log to.
		"""
		packed_data = struct.pack(
			'<IH',
			self.time_stamp,
			self.status_code
		)

		buffer.extend(packed_data)

		endpoint_data = self.endpoint.encode('utf-8')

		endpoint_size = len(endpoint_data) + 1

		if endpoint_size > self.MAX_ENDPOINT_SIZE:
			raise ValueError(f"invalid endpoint size, maximum: {self.MAX_ENDPOINT_SIZE}, actual: {endpoint_size}")

		content_data = self.content.encode('utf-8')

		content_size = len(content_data) + 1

		if content_size > self.MAX_CONTENT_SIZE:
			raise ValueError(f"invalid content size, maximum: {self.MAX_CONTENT_SIZE}, actual: {content_size}")

		buffer.extend(endpoint_data + b'\x00')
		buffer.extend(content_data + b'\x00')

	@staticmethod
	def escape(text: str) -> str:
		return (
			text.replace("\n", "\\n")
				.replace("\r", "\\r")
				.replace("\t", "\\t")
		)

	def get_values(self) -> str:
		"""
		Return formatted values shared by file and console outputs.

		Returns:
			str:							Formatted values.
		"""
		data = (
			f"{self.status_code:>12}"
			f"{self.endpoint:>50}"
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
				f"{context.get_time_col_title():>12}{'statusCode':>12}{'endpoint':>12}{'content':>12}\n"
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
				f"{self.get_values()}"
				f"{self.escape(self.content):>100}\n"
			)
			file.flush()

	def write_to_console(self, context):
		"""
		Write the data log to the console.

		Args:
			context (LoggerContext):		Logger context and settings.
		"""
		print(
			f"{self.get_name():>12}:"
			f"{self.get_values()}"
		)
