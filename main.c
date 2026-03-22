#include <stdio.h>
#include "dotenv/libdotenv.h"
#include "misc.h"
#include "rc.h"
#include "log.h"

int main(int argc, char const *argv[])
{
	printf("\n");
	const LogSettings logSettings = {
		.interval = Never,
		.minimumConsoleLogLevel = Debug,
		.minimumFileLogLevel = None
	};

	SetupLogs(logSettings);
	const int env_exists = env_load("./.env", false);
	if (env_exists != 0) {
		LogEvent(Fatal, 32, "Could not find .env file");
		abort();
	}

	char* key = (char *) getenv("KEY");
	const uint32 groupedValueSize = (uint32) (strlen(key) / 8) + 2;

	uint64*  groupedValue = malloc(sizeof(uint64) * groupedValueSize);
	GroupCharacters_U64((uint8*) key, groupedValue);
	const ControlBlock controlBlock = {
		.version = 0x10,
		.wordSize = 64,
		.rounds = 20,
		.keySize = 64,
		.p_key = groupedValue
	};

	Generate_S_Table(controlBlock);

	CloseLog();
	printf("\n");
	return 0;
}
