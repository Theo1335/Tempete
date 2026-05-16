#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include <time.h>
#include <errno.h>
#include <fcntl.h>
#include "gfstdlib.h"

#if defined (unix) || (__unix__) || (defined (__APPLE__) && defined (__MACH__))
# include <unistd.h>
# include <utime.h>
# include <sys/stat.h>
#else
# include <direct.h>
# include <io.h>
#endif

#include "unzip.h"

#define CASESENSITIVITY (0)
#define WRITEBUFFERSIZE (8192)
#define MAXFILENAME (256)

#ifdef WIN32
#define USEWIN32IOAPI
#include "iowin32.h"
#endif
/* change_file_date : change the date/time of a file
    filename : the filename of the file where date/time must be modified
    dosdate : the new date at the MSDos format (4 bytes)
    tmu_date : the SAME new date at the tm_unz format */
static void change_file_date(const char * filename, uLong dosdate, tm_unz tmu_date) {
#ifdef WIN32
  HANDLE hFile;
  FILETIME ftm,ftLocal,ftCreate,ftLastAcc,ftLastWrite;

  hFile = CreateFileA(filename, GENERIC_READ | GENERIC_WRITE, 0, NULL, OPEN_EXISTING, 0, NULL);
  GetFileTime(hFile, &ftCreate, &ftLastAcc, &ftLastWrite);
  DosDateTimeToFileTime((WORD)(dosdate >> 16), (WORD)dosdate, &ftLocal);
  LocalFileTimeToFileTime(&ftLocal, &ftm);
  SetFileTime(hFile, &ftm, &ftLastAcc, &ftm);
  CloseHandle(hFile);
#else
#ifdef unix
  struct utimbuf ut;
  struct tm newdate;
  newdate.tm_sec = tmu_date.tm_sec;
  newdate.tm_min = tmu_date.tm_min;
  newdate.tm_hour = tmu_date.tm_hour;
  newdate.tm_mday = tmu_date.tm_mday;
  newdate.tm_mon = tmu_date.tm_mon;
  if (tmu_date.tm_year > 1900)
      newdate.tm_year=tmu_date.tm_year - 1900;
  else
      newdate.tm_year=tmu_date.tm_year ;
  newdate.tm_isdst=-1;
  ut.actime=ut.modtime=mktime(&newdate);
  utime(filename,&ut);
#endif
#endif
}

/* mymkdir and change_file_date are not 100 % portable
   As I don't know well Unix, I wait feedback for the unix portion */
int mymkdir(const char * dirname) {
  int ret = 0;
#ifdef WIN32 
  ret = mkdir(dirname);
#else
#ifdef unix
  ret = mkdir (dirname,0775);
#endif
#endif
  return ret;
}

static int makedir (const char * newdir) {
  char * buffer, * p;
  int  len = (int)strlen(newdir);
  if (len <= 0) return 0;
  buffer = malloc((len + 1) * sizeof * buffer);
  assert(buffer);
  strcpy(buffer,newdir);
  if (buffer[len-1] == '/')
    buffer[len-1] = '\0';
  if (mymkdir(buffer) == 0) {
    free(buffer);
    return 1;
  }
  p = buffer+1;
  while (1) {
    char hold;
    while(*p && *p != '\\' && *p != '/')
      p++;
    hold = *p;
    *p = 0;
    if ((mymkdir(buffer) == -1) && (errno == ENOENT)) {
      printf("couldn't create directory %s\n",buffer);
      free(buffer);
      return 0;
    }
    if (hold == 0)
      break;
    *p++ = hold;
  }
  free(buffer);
  return 1;
}

static int do_extract_currentfile(unzFile uf, const int * popt_extract_without_path, int * popt_overwrite, const char * password) {
  char filename_inzip[256], * filename_withoutpath, * p;
  int err = UNZ_OK;
  FILE *fout = NULL;
  void * buf;
  uInt size_buf;
  unz_file_info file_info;
  err = unzGetCurrentFileInfo(uf,&file_info,filename_inzip,sizeof(filename_inzip), NULL, 0, NULL, 0);
  if (err!=UNZ_OK) {
    printf("error %d with zipfile in unzGetCurrentFileInfo\n",err);
    return err;
  }
  buf = malloc((size_buf = WRITEBUFFERSIZE) * 8);//sizeof * buf);
  assert(buf);
  p = filename_withoutpath = filename_inzip;
  while ((*p) != '\0') {
    if (((*p) == '/') || ((*p) == '\\'))
      filename_withoutpath = p + 1;
    p++;
  }
  if ((*filename_withoutpath)=='\0') {
    if ((*popt_extract_without_path)==0) {
      printf("creating directory: %s\n",filename_inzip);
      mymkdir(filename_inzip);
    }
  } else {
    const char * write_filename;
    int skip = 0;
    if ((*popt_extract_without_path)==0)
      write_filename = filename_inzip;
    else
      write_filename = filename_withoutpath;

    err = unzOpenCurrentFilePassword(uf,password);
    if (err!=UNZ_OK)
      printf("error %d with zipfile in unzOpenCurrentFilePassword\n",err);
    if (((*popt_overwrite)==0) && (err==UNZ_OK)) {
      char rep=0;
      FILE* ftestexist;
      ftestexist = fopen(write_filename,"rb");
      if (ftestexist!=NULL) {
	fclose(ftestexist);
	do {
	  char answer[128];
	  int ret;
	  printf("The file %s exists. Overwrite ? [y]es, [n]o, [A]ll: ",write_filename);
	  ret = scanf("%1s",answer);
	  if (ret != 1)
	    exit(EXIT_FAILURE);
	  rep = answer[0] ;
	  if ((rep>='a') && (rep<='z'))
	    rep -= 0x20;
	} while ((rep!='Y') && (rep!='N') && (rep!='A'));
      }
      if (rep == 'N')
	skip = 1;
      if (rep == 'A')
	*popt_overwrite=1;
    }
    if ((skip==0) && (err==UNZ_OK)) {
      fout=fopen(write_filename,"wb");
      /* some zipfile don't contain directory alone before file */
      if ((fout==NULL) && ((*popt_extract_without_path)==0) &&
	  (filename_withoutpath!=(char*)filename_inzip)) {
	char c=*(filename_withoutpath-1);
	*(filename_withoutpath-1)='\0';
	makedir(write_filename);
	*(filename_withoutpath-1)=c;
	fout=fopen(write_filename,"wb");
      }
      if (fout==NULL)
	printf("error opening %s\n",write_filename);
    }
    if (fout!=NULL) {
      printf(" extracting: %s\n",write_filename);
      do {
	err = unzReadCurrentFile(uf,buf,size_buf);
	if (err<0) {
	  printf("error %d with zipfile in unzReadCurrentFile\n",err);
	  break;
	}
	if (err>0)
	  if (fwrite(buf,err,1,fout)!=1) {
	    printf("error in writing extracted file\n");
	    err=UNZ_ERRNO;
	    break;
	  }
      } while (err>0);
      if (fout)
	fclose(fout);

      if (err==0)
	change_file_date(write_filename,file_info.dosDate,
			 file_info.tmu_date);
    }

    if (err==UNZ_OK) {
      err = unzCloseCurrentFile (uf);
      if (err!=UNZ_OK)
	printf("error %d with zipfile in unzCloseCurrentFile\n",err);
    } else
      unzCloseCurrentFile(uf); /* don't lose the error */
  }
  free(buf);
  return err;
}

static int do_extract_onefile(unzFile uf, const char * filename, int opt_extract_without_path, int opt_overwrite, const char * password) {
  if (unzLocateFile(uf,filename,CASESENSITIVITY)!=UNZ_OK) {
    printf("file %s not found in the zipfile\n",filename);
    return 2;
  }
  if (do_extract_currentfile(uf,&opt_extract_without_path,
			     &opt_overwrite,
			     password) == UNZ_OK)
    return 0;
  else
    return 1;
}

int muExtrFile1(void) {
  const char zipFile[] = "music.zip";
  int ret;
  unzFile uf = NULL;
#ifdef USEWIN32IOAPI
  zlib_filefunc_def ffunc;
  fill_win32_filefunc(&ffunc);
  uf = unzOpen2(zipFile,&ffunc);
#else
  uf = unzOpen(zipFile);
#endif
  ret = do_extract_onefile(uf, "HERE_MUSIC", 0, 1, NULL);
  unzClose(uf);
  return ret;
}
int muExtrFile2(void) {
  const char zipFile[] = "shaders.zip";
  int ret = 1;
  unzFile uf = NULL;
#ifdef USEWIN32IOAPI
  zlib_filefunc_def ffunc;
  fill_win32_filefunc(&ffunc);
  uf = unzOpen2(zipFile,&ffunc);
#else
  uf = unzOpen(zipFile);
#endif
#define MMM(sss) do {					\
    ret *= do_extract_onefile(uf, sss, 0, 1, NULL);		\
  } while(0);							\

  HERE_SHADERS

  unzClose(uf);
  return ret;
}
