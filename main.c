#include <cJSON.h>
#include <curl/curl.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct {
	char part_of_speech[16];
	char definition[8192];
} Meaning;

typedef struct {
	char word[512];
	char phonetic[512];
	size_t meanings_count;
	Meaning meanings[4];
} Output;

typedef struct {
	char *data;
	size_t size;
} Memory;

static size_t write_callback(void *contents, size_t size, size_t nmemb, void *userp) {
	size_t realsize = size * nmemb;
	Memory *mem = (Memory *)userp;
	char *ptr = realloc(mem->data, mem->size + realsize + 1);
	if (ptr == NULL) {
		// Out of memory
		fprintf(stderr, "Not enough memory (realloc returned NULL)\n");
		return 0;
	}
	mem->data = ptr;
	memcpy(&(mem->data[mem->size]), contents, realsize);
	mem->size += realsize;
	mem->data[mem->size] = 0; // Null-terminate
	return realsize;
}

int main(int argc, char **argv) {
	if (argc != 2) {
		sprintf(stderr, "Just input the word you want the definition of.\n");
		sprintf(stdout, "Just input the word you want the definition of.\n");
		return 1;
	}
    if(strcmp(argv[1], "-h") == 0) {
        printf("Usage: meaning WORD\n\t WORD - the word to lookup definition of.\n");
        return 0;
    }
	CURL *curl;
	CURLcode res;
	Memory chunk = {0};
	char url[1024] = {0};
	snprintf(url, sizeof(url), "https://api.dictionaryapi.dev/api/v2/entries/en/%s", argv[1]);
	curl_global_init(CURL_GLOBAL_DEFAULT);
	curl = curl_easy_init();
	if (curl) {
		curl_easy_setopt(curl, CURLOPT_URL, url);
		curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
		curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
		curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void *)&chunk);
		res = curl_easy_perform(curl);
		if (res != CURLE_OK) {
			fprintf(stderr, "curl_easy_perform() failed: %s\n", curl_easy_strerror(res));
		} else {
			cJSON *raw_root = cJSON_Parse(chunk.data);
			if (!raw_root) {
				fprintf(stderr, "Error parsing JSON: %s\n", cJSON_GetErrorPtr());
				return 1;
			}

			cJSON *root = NULL;
			cJSON_ArrayForEach(root, raw_root) {
				Output output = {0};
				cJSON *word = cJSON_GetObjectItemCaseSensitive(root, "word");
				if (cJSON_IsString(word) && (word->valuestring != NULL)) {
					sprintf(output.word, "%s", word->valuestring);
				}
				cJSON *phonetic = cJSON_GetObjectItemCaseSensitive(root, "phonetic");
				if (cJSON_IsString(phonetic) && (phonetic->valuestring != NULL)) {
					sprintf(output.phonetic, "%s", phonetic->valuestring);
				}
				cJSON *meanings = cJSON_GetObjectItemCaseSensitive(root, "meanings");
				if (cJSON_IsArray(meanings)) {
					cJSON *meaning = NULL;
					size_t index = 0;
					cJSON_ArrayForEach(meaning, meanings) {
						cJSON *type = cJSON_GetObjectItemCaseSensitive(meaning, "partOfSpeech");
						cJSON *definitions = cJSON_GetObjectItemCaseSensitive(meaning, "definitions");
						if (cJSON_IsString(type)) {
							sprintf(output.meanings[index].part_of_speech, "%s", type->valuestring);
						}
						cJSON *definition = NULL;
						cJSON_ArrayForEach(definition, definitions) {
							cJSON *explanation = cJSON_GetObjectItemCaseSensitive(definition, "definition");
							if (cJSON_IsString(explanation)) {
								sprintf(output.meanings[index].definition, "%s", explanation->valuestring);
							}
						}
						++index;
					}
					output.meanings_count = index;
				}
				printf("Word: %s\n", output.word);
				printf("Phonetic: %s\n", output.phonetic);
				for (size_t i = 0; i < output.meanings_count; ++i) {
					printf("Meaning:\n");
					printf("\tPart of speech: %s\n", output.meanings[i].part_of_speech);
					printf("\tDefinition: %s\n", output.meanings[i].definition);
					printf("\n");
				}
			}
			cJSON_Delete(raw_root);
		}
		curl_easy_cleanup(curl);
		free(chunk.data);
	}
	curl_global_cleanup();
	return 0;
}
