#include <stdio.h>
#include <stdlib.h>
#include <inttypes.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <getopt.h>
#include "opened_md5_algorithm.h"

#define READ_DATA_SIZE	1024 * 1024 * 10
#define MD5_SIZE		16
#define MD5_STR_LEN		(MD5_SIZE * 2)

char *fileName = NULL;

// function declare
int calculate_string_md5(unsigned char *dest_str, unsigned int dest_len, char *md5_str);
int calculate_file_md5(const char *file_path, char *md5_str);
void demo_opened_md5_algorithm();


/**
 * Usage Information
 * @param name Program Name
 */
void usage(const char *name) {
    printf("---------------------------------------------------------\n");
    printf("Program path or file is illegal, Please checked.\n");
    printf("%s -f [parse file ]\n", name);
    printf("   -f :parse file. must specify the full path.\n");
    printf("----------------------------------------------------------\n");
}

/**
 * Parse Command Line
 * @param argc argc
 * @param argv argv
 */
void parser_commandline(int argc, char *argv[]) {
    int opt;
    int dumpConfig = 0;
    int optionIndex = 0;
    char shortOpts[] = "f:";
    struct option longOpts[] = {
        {"dump-config", 0, &dumpConfig, 1},
        {NULL, 0, NULL, 0}
    };

    while((opt = getopt_long(argc, argv, shortOpts, longOpts, &optionIndex)) != -1) {
        switch (opt) {
        case 0:
            break;
        case 'f':
            fileName = optarg;
            break;
        default:
            usage(argv[0]);
            exit(EXIT_FAILURE);
        }
    }
    if (NULL == fileName) {
        usage(argv[0]);
        exit(EXIT_FAILURE);
    }
    printf("success to get file: \"%s\".\n", fileName);
}


int main(int argc, char *argv[]) {
	parser_commandline(argc, argv);
    //demo_openssl(argv[1]);
    demo_opened_md5_algorithm();
    return EXIT_SUCCESS;
}

void demo_opened_md5_algorithm() {
    int ret;
	char md5_str[MD5_STR_LEN + 1];
	const char *test_str = "nokymali@163.com";

	// test file md5
	ret = calculate_file_md5(fileName, md5_str);
	if (0 == ret) {
		printf("[file - %s] md5 value:\n", fileName);
		printf("%s\n", md5_str);
	}

	// test string md5 
	calculate_string_md5((unsigned char *)test_str, strlen(test_str), md5_str);
	printf("[string - %s] md5 value:\n", test_str);
	printf("%s\n", md5_str);
}

/**
 * compute the value of a string
 * @param  dest_str
 * @param  dest_len
 * @param  md5_str
 */
int calculate_string_md5(unsigned char *dest_str, unsigned int dest_len, char *md5_str) {
	int i;
	unsigned char md5_value[MD5_SIZE];
	MD5_CTX md5;

	// init md5
	OpenedMD5Init(&md5);

	OpenedMD5Update(&md5, dest_str, dest_len);

	OpenedMD5Final(&md5, md5_value);

	// convert md5 value to md5 string
	for(i = 0; i < MD5_SIZE; i++) {
		snprintf(md5_str + i*2, 2+1, "%02x", md5_value[i]);
	}

	return 0;
}

/**
 * compute the value of a file
 * @param  file_path
 * @param  md5_str
 * @return 0: ok, -1: fail
 */
int calculate_file_md5(const char *file_path, char *md5_str) {
	int i;
	int fd;
	int ret;
	//unsigned char data[READ_DATA_SIZE];
	unsigned char md5_value[MD5_SIZE];
	MD5_CTX md5;
    u_char *data = (u_char *)calloc(READ_DATA_SIZE, sizeof(u_char *));
    if (NULL == data) {
        fprintf(stderr, "Fail to Allocated Read Buffer.\n");
        return -1;
    }

	fd = open(file_path, O_RDONLY);
	if (-1 == fd) {
		perror("open");
		return -1;
	}

	// init md5
	OpenedMD5Init(&md5);

	while (1) {
		ret = read(fd, data, READ_DATA_SIZE);
		if (-1 == ret) {
			perror("read");
			close(fd);
			return -1;
		}

		OpenedMD5Update(&md5, data, ret);
		if (0 == ret || ret < READ_DATA_SIZE) {
			break;
		}
	}

	close(fd);
    free(data);
    data = NULL;
	OpenedMD5Final(&md5, md5_value);
	// convert md5 value to md5 string
	for(i = 0; i < MD5_SIZE; i++) {
		snprintf(md5_str + i*2, 2+1, "%02x", md5_value[i]);
	}

	return 0;
}