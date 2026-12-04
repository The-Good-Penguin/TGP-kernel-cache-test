#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

//#include <linux/acpi.h>

#define ACPI_NONSTRING __attribute__((__nonstring__))
#define ACPI_NAMESEG_SIZE 4
#define ACPI_OEM_ID_SIZE 6
#define ACPI_OEM_TABLE_ID_SIZE 8

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

/*
#include <acpi/actbl.h>
#include <acpi/actbl2.h>
*/

#define ACPI_SIG_BCHE "BCHE"

struct acpi_table_header {
	char signature[ACPI_NAMESEG_SIZE] ACPI_NONSTRING;
	u32 length;
	u8 revision;
	u8 checksum;
	char oem_id[ACPI_OEM_ID_SIZE] ACPI_NONSTRING;
	char oem_table_id[ACPI_OEM_TABLE_ID_SIZE] ACPI_NONSTRING;
	u32 oem_revision;
	char asl_compiler_id[ACPI_NAMESEG_SIZE] ACPI_NONSTRING;
	u32 asl_compiler_revision;
};

struct acpi_table_bche {
	struct acpi_table_header header;	
	u32 entry_count;
	u32 checksum;
	u32 entry_data_sz;
	u8 entries[];
};


int main(int argc, char* argv[]) {
	if (argc != 3) {
		return 1;	
	}
	
	FILE *in = fopen(argv[1], "r");
	
	fseek(in, 0, SEEK_END);
	
	size_t entry_data_sz = ftell(in)-sizeof(uint32_t);
	if (entry_data_sz > 64*1024*1024) {
		// arbitrary limit, expect actual tables to be << 1MB
		fclose(in);
		return -1;
	}
	fseek(in, 0, SEEK_SET);
		
	uint32_t total_sz = sizeof(struct acpi_table_bche) + entry_data_sz;
	struct acpi_table_bche *table = (struct acpi_table_bche*)malloc(total_sz);	
	
	struct acpi_table_header hdr = {
		.signature=ACPI_SIG_BCHE,
		.length=total_sz,
		.revision=1,
		.oem_id="BCACHE",
		.oem_table_id="BCACHE",
		.oem_revision=1,
		.asl_compiler_id="NONE",
		.asl_compiler_revision=0
	};
	 
	memcpy(&table->header, &hdr, sizeof(struct acpi_table_header));
		
	fread(&table->entry_count, 1, sizeof(uint32_t), in);
	printf("have %u entries in %zu bytes\n", table->entry_count, entry_data_sz);
	table->entry_data_sz = entry_data_sz;
	fread(table->entries, 1, entry_data_sz, in);
	
	uint8_t chksum = 0;
	
	for (int i = 0; i < total_sz; i++) {
		chksum += *((uint8_t*)(table) + i);	
	}
	table->header.checksum = 0-chksum;
	
	FILE *out = fopen(argv[2], "w");
	fwrite(table, 1, total_sz, out);
	
	fclose(in);
	fclose(out);	
	return 0;
}
