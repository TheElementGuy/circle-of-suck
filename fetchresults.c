#include <curl/curl.h>
#include <cjson/cJSON.h>
#include "fetchresults.h"
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>

int fetch_results_for_team(const char* team, const char* league) {

	char url[400] = "https://api.api-ninjas.com/v1/soccermatches?league=";
	strcat(url, league);
	strcat(url, "&team=");
	strcat(url, team);
	strcat(url, "&status=final");

	CURLcode result;
	CURL *curl;
	struct curl_slist *slist1;

	char* buffer = NULL;
	size_t len = 0;

	FILE* fkp = fopen("rsc/key.txt", "rb");

	if (fkp) {
		fseek(fkp, 0, SEEK_END);
		len = ftell(fkp);
		fseek(fkp, 0, SEEK_SET);
		buffer = malloc(len);
		if (!buffer) {
			return -407;
		}
		fread(buffer, 1, len, fkp);
		fclose(fkp);
	}

	if (!buffer) {
		return -408;
	}

	char key[400] = API_HEADER;

	strncat(key, buffer, len);
	key[22 + len] = '\0';

	slist1 = NULL;
	slist1 = curl_slist_append(slist1, key);

	curl = curl_easy_init();
	curl_easy_setopt(curl, CURLOPT_BUFFERSIZE, 102400L);
	curl_easy_setopt(curl, CURLOPT_URL, url);
	curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 1L);
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, slist1);
	curl_easy_setopt(curl, CURLOPT_USERAGENT, "curl/8.22.0");
	curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 50L);
	curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_2);
	curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE, 1L);

	char save_fn[400] = "rsc/raw/team/";

	strcat(save_fn, team);
	strcat(save_fn, ".txt");

	FILE* fp = fopen(save_fn, "w");

	/* Here is a list of options the curl code used that cannot get generated
	   as source easily. You may choose to either not use them or implement
	   them yourself.

	CURLOPT_WRITEDATA was set to an object pointer
	CURLOPT_WRITEFUNCTION was set to a function pointer
	CURLOPT_READDATA was set to an object pointer
	CURLOPT_READFUNCTION was set to a function pointer
	CURLOPT_SEEKDATA was set to an object pointer
	CURLOPT_SEEKFUNCTION was set to a function pointer
	CURLOPT_HEADERFUNCTION was set to a function pointer
	CURLOPT_HEADERDATA was set to an object pointer
	CURLOPT_ERRORBUFFER was set to an object pointer
	CURLOPT_STDERR was set to an object pointer

	*/

	curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

	result = curl_easy_perform(curl);

	curl_easy_cleanup(curl);
	curl = NULL;
	curl_slist_free_all(slist1);
	slist1 = NULL;

	fclose(fp);

	return (int)result;

}

int fetch_cup_results_for_team(const char* team, const char* cup) {

	char url[400] = "https://api.api-ninjas.com/v1/soccermatches?league=";
	strcat(url, cup);
	strcat(url, "&team=");
	strcat(url, team);
	strcat(url, "&status=final");

	CURLcode result;
	CURL *curl;
	struct curl_slist *slist1;

	char* buffer = NULL;
	size_t len = 0;

	FILE* fkp = fopen("rsc/key.txt", "rb");

	if (fkp) {
		fseek(fkp, 0, SEEK_END);
		len = ftell(fkp);
		fseek(fkp, 0, SEEK_SET);
		buffer = malloc(len);
		if (!buffer) {
			return -407;
		}
		fread(buffer, 1, len, fkp);
		fclose(fkp);
	}

	if (!buffer) {
		return -408;
	}

	char key[400] = API_HEADER;

	strncat(key, buffer, len);
	key[22 + len] = '\0';

	slist1 = NULL;
	slist1 = curl_slist_append(slist1, key);

	curl = curl_easy_init();
	curl_easy_setopt(curl, CURLOPT_BUFFERSIZE, 102400L);
	curl_easy_setopt(curl, CURLOPT_URL, url);
	curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 1L);
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, slist1);
	curl_easy_setopt(curl, CURLOPT_USERAGENT, "curl/8.22.0");
	curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 50L);
	curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_2);
	curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE, 1L);

	char save_fn[400] = "rsc/raw_";

	strcat(save_fn, cup);
	strcat(save_fn, "/team/");
	strcat(save_fn, team);
	strcat(save_fn, ".txt");

#ifdef __unix
	char path_to_mkdir[100] = "rsc";
	mkdir(path_to_mkdir, 0775);
	strcat(path_to_mkdir, "/raw_");
	strcat(path_to_mkdir, cup);
	mkdir(path_to_mkdir, 0775);
	strcat(path_to_mkdir, "/team");
	mkdir(path_to_mkdir, 0775);
#endif

	FILE* fp = fopen(save_fn, "w");

	/* Here is a list of options the curl code used that cannot get generated
	   as source easily. You may choose to either not use them or implement
	   them yourself.

	CURLOPT_WRITEDATA was set to an object pointer
	CURLOPT_WRITEFUNCTION was set to a function pointer
	CURLOPT_READDATA was set to an object pointer
	CURLOPT_READFUNCTION was set to a function pointer
	CURLOPT_SEEKDATA was set to an object pointer
	CURLOPT_SEEKFUNCTION was set to a function pointer
	CURLOPT_HEADERFUNCTION was set to a function pointer
	CURLOPT_HEADERDATA was set to an object pointer
	CURLOPT_ERRORBUFFER was set to an object pointer
	CURLOPT_STDERR was set to an object pointer

	*/

	curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

	result = curl_easy_perform(curl);

	curl_easy_cleanup(curl);
	curl = NULL;
	curl_slist_free_all(slist1);
	slist1 = NULL;

	fclose(fp);

	return (int)result;

}

int populate_directory(const char* league) {
	char url[400] = "https://api.api-ninjas.com/v1/soccerclubs?league=";
	strcat(url, league);

	CURLcode result;
	CURL *curl;
	struct curl_slist *slist1;

	char* buffer = NULL;
	size_t len;

	FILE* fkp = fopen("rsc/key.txt", "rb");

	if (fkp) {
		fseek(fkp, 0, SEEK_END);
		len = ftell(fkp);
		fseek(fkp, 0, SEEK_SET);
		buffer = malloc(len);
		if (!buffer) {
			return -407;
		}
		fread(buffer, 1, len, fkp);
		fclose(fkp);
	}

	if (!buffer) {
		return -408;
	}

	char key[400] = API_HEADER;

	strncat(key, buffer, len);
	key[22 + len] = '\0';

	slist1 = NULL;
	slist1 = curl_slist_append(slist1, key);

	curl = curl_easy_init();
	curl_easy_setopt(curl, CURLOPT_BUFFERSIZE, 102400L);
	curl_easy_setopt(curl, CURLOPT_URL, url);
	curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 1L);
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, slist1);
	curl_easy_setopt(curl, CURLOPT_USERAGENT, "curl/8.22.0");
	curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 50L);
	curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_2);
	curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE, 1L);

	char save_fn[400] = "rsc/raw/dir/";

	strcat(save_fn, league);
	strcat(save_fn, ".txt");

	FILE* fp = fopen(save_fn, "w");

	/* Here is a list of options the curl code used that cannot get generated
	   as source easily. You may choose to either not use them or implement
	   them yourself.

	CURLOPT_WRITEDATA was set to an object pointer
	CURLOPT_WRITEFUNCTION was set to a function pointer
	CURLOPT_READDATA was set to an object pointer
	CURLOPT_READFUNCTION was set to a function pointer
	CURLOPT_SEEKDATA was set to an object pointer
	CURLOPT_SEEKFUNCTION was set to a function pointer
	CURLOPT_HEADERFUNCTION was set to a function pointer
	CURLOPT_HEADERDATA was set to an object pointer
	CURLOPT_ERRORBUFFER was set to an object pointer
	CURLOPT_STDERR was set to an object pointer

	*/

	curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

	result = curl_easy_perform(curl);

	curl_easy_cleanup(curl);
	curl = NULL;
	curl_slist_free_all(slist1);
	slist1 = NULL;

	fclose(fp);

	return (int)result;
}

int populate_directory_cup(const char* cup) {
	char url[400] = "https://api.api-ninjas.com/v1/soccerclubs?league=";
	strcat(url, cup);

	CURLcode result;
	CURL *curl;
	struct curl_slist *slist1;

	char* buffer = NULL;
	size_t len;

	FILE* fkp = fopen("rsc/key.txt", "rb");

	if (fkp) {
		fseek(fkp, 0, SEEK_END);
		len = ftell(fkp);
		fseek(fkp, 0, SEEK_SET);
		buffer = malloc(len);
		if (!buffer) {
			return -407;
		}
		fread(buffer, 1, len, fkp);
		fclose(fkp);
	}

	if (!buffer) {
		return -408;
	}

	char key[400] = API_HEADER;

	strncat(key, buffer, len);
	key[22 + len] = '\0';

	slist1 = NULL;
	slist1 = curl_slist_append(slist1, key);

	curl = curl_easy_init();
	curl_easy_setopt(curl, CURLOPT_BUFFERSIZE, 102400L);
	curl_easy_setopt(curl, CURLOPT_URL, url);
	curl_easy_setopt(curl, CURLOPT_NOPROGRESS, 1L);
	curl_easy_setopt(curl, CURLOPT_HTTPHEADER, slist1);
	curl_easy_setopt(curl, CURLOPT_USERAGENT, "curl/8.22.0");
	curl_easy_setopt(curl, CURLOPT_MAXREDIRS, 50L);
	curl_easy_setopt(curl, CURLOPT_SSLVERSION, (long)CURL_SSLVERSION_TLSv1_2);
	curl_easy_setopt(curl, CURLOPT_TCP_KEEPALIVE, 1L);

	char save_fn[400] = "rsc/raw_";

	strcat(save_fn, cup);
	strcat(save_fn, "/dir/");
	strcat(save_fn, cup);
	strcat(save_fn, ".txt");

#ifdef __unix
	char path_to_mkdir[100] = "rsc";
	mkdir(path_to_mkdir, 0775);
	char cup_plus_raw[50] = "/raw_";
	strcat(cup_plus_raw, cup);
	strcat(path_to_mkdir, cup_plus_raw);
	mkdir(path_to_mkdir, 0775);
	strcat(path_to_mkdir, "/dir");
	mkdir(path_to_mkdir, 0775);
#endif

	FILE* fp = fopen(save_fn, "w");

	/* Here is a list of options the curl code used that cannot get generated
	   as source easily. You may choose to either not use them or implement
	   them yourself.

	CURLOPT_WRITEDATA was set to an object pointer
	CURLOPT_WRITEFUNCTION was set to a function pointer
	CURLOPT_READDATA was set to an object pointer
	CURLOPT_READFUNCTION was set to a function pointer
	CURLOPT_SEEKDATA was set to an object pointer
	CURLOPT_SEEKFUNCTION was set to a function pointer
	CURLOPT_HEADERFUNCTION was set to a function pointer
	CURLOPT_HEADERDATA was set to an object pointer
	CURLOPT_ERRORBUFFER was set to an object pointer
	CURLOPT_STDERR was set to an object pointer

	*/

	curl_easy_setopt(curl, CURLOPT_WRITEDATA, fp);

	result = curl_easy_perform(curl);

	curl_easy_cleanup(curl);
	curl = NULL;
	curl_slist_free_all(slist1);
	slist1 = NULL;

	fclose(fp);

	return (int)result;
}