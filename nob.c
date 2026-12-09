#include <limits.h>

#define NOB_IMPLEMENTATION
#define NOB_NO_ECHO
#include "include/nob.h"

#define SOURCE_PATH "./source/"
#define BUILD_PATH "./build/"
#define INCLUDE_PATH "./include/"

#if defined(__aarch64__)
#define LIBRARY_PATH "./library/linux_aarch64/"
#else
#define LIBRARY_PATH "./library/linux_amd64/"
#endif

static inline void cmd_push_sources(Nob_Cmd *command, const Nob_File_Paths *sources)
{
  for (size_t i = 0; i < sources->count; i++)
  {
    nob_cmd_append(command, sources->items[i]);
  }
}

typedef struct {
  Nob_File_Paths *paths;
  const char *extension;
} ExtensionFinderData;

bool find_file_by_extension_impl(Nob_Walk_Entry entry)
{
  ExtensionFinderData *data = (void*) entry.data;
  if (entry.type == NOB_FILE_REGULAR)
  {
    Nob_String_View path = nob_sv_from_cstr(entry.path);
    if (nob_sv_ends_with_cstr(path, data->extension))
    {
#ifndef NOB_NO_ECHO
      nob_log(NOB_INFO, "found '%s' file: "SV_Fmt, data->extension, SV_Arg(path));
#endif
      nob_da_append(data->paths, strdup(path.data));
    }
  }
  return true;
}

bool find_file_by_extension(const char *dir_path, const char *extension, Nob_File_Paths *out_paths)
{
  ExtensionFinderData data = {
    .paths = out_paths,
    .extension = extension,
  };
  return nob_walk_dir(dir_path, find_file_by_extension_impl, .data = &data);
}

bool make_dir_parents(const char *path)
{
  size_t real_length = strlen(path);
  int length = real_length > INT_MAX ? INT_MAX : (int) real_length;

  bool result = true;
  char temp[4096] = {0};

  // convert "./folder" to just "folder"
  if (strncmp(path, "./", 2) == 0)
  {
    path += 2;
    NOB_ASSERT(path[-1] == '/');
  }

  for (int i = 0; i <= length; i++)
  {
    if (path[i] == '/' || i == length)
    {
      size_t written = snprintf(temp, sizeof(temp), "%.*s", i == length? length : i + 1, path);
      NOB_ASSERT(written == i == length? length : i + 1);

      result = nob_mkdir_if_not_exists(temp);

      if (result == false)
      {
        break;
      }
    }
  }

  return result;
}

bool build_linux(const Nob_File_Paths *sources)
{
#ifndef TARGET

  #if defined(__x86_64__)
    #define TARGET "linux_amd64"
  #elif defined(__aarch64__)
    #define TARGET "linux_aarch64"
  #else
    #error \
   "unknown architecture, try compiling Raylib for Linux and your CPU architecture "\
   "and adding the new target or pre-defining it"
  #endif

#endif // TARGET

#define RAYLIB_PATH "./library/"TARGET"/libraylib.a"
  if (!nob_mkdir_if_not_exists("./build_linux"))
  {
    return false;
  }

  Nob_Cmd command = {0};
  nob_cmd_append(&command, "clang", "-o", "./build_linux/splashies", "-I./include");
  cmd_push_sources(&command, sources);
  nob_cmd_append(&command, RAYLIB_PATH);
  nob_cmd_append(&command, "-lm", "-lpthread", "-ldl", "-lrt", "-lX11");

  if (!nob_cmd_run(&command))
  {
    nob_log(NOB_ERROR, "compilation command failed\n");
    return false;
  }

  return true;
}

#if 1 // APK and Winlator toggle

bool build_termux(const Nob_File_Paths *sources)
{
#define KEYSTORE_NAME "splashies.keystore"
#define KEYSTORE_PASSWORD "splashies"

  bool result = true;
  Nob_Cmd command = {0};

  if (!nob_file_exists("./android/"KEYSTORE_NAME))
  {
    nob_cmd_append(&command,
    "keytool", "-genkey", "-v", "-keystore", "./android/"KEYSTORE_NAME,
      "-keyalg", "RSA", "-keysize", "2048",
      "-validity", "10000", "-alias", "app",
      "-storepass", KEYSTORE_PASSWORD,
      "-keypass", KEYSTORE_PASSWORD,
      "-dname", "CN=Calebe Souza, L=Belo Horizonte, S=Minas Gerais, C=BR"
    );
    if (!nob_cmd_run(&command))
    {
      nob_log(NOB_ERROR, "failed to generate keystore");
      return false;
    }
  }

  if (!make_dir_parents("./build_android/lib/arm64-v8a"))
  {
    nob_log(NOB_ERROR, "failed to make android APK library folder");
    return false;
  }

  nob_cmd_append(&command,
  "clang", "--target=aarch64-linux-android36", "-shared", "-fPIC", "-O2",
    "-o", "./build_android/lib/arm64-v8a/libsplashies.so",
    "./library/android_aarch64/libraylib.a",
    "-L/system/lib64", "-lEGL", "-lGLESv2", "-llog", "-landroid", "-lm", "-lc",
    "-Wl,--wrap=fopen", "-Wl,-u,ANativeActivity_onCreate",
    "-I./include", "-DANDROID"
  );
  cmd_push_sources(&command, sources);

  if (!nob_cmd_run(&command))
  {
    nob_log(NOB_ERROR, "compiler command failed");
    return false;
  }

  nob_cmd_append(&command,
  "aapt2", "link",
    "-o", "./unsigned.apk",
    "-I", "./android/android.jar",
    "--manifest", "./android/AndroidManifest.xml"
  );
  if (!nob_cmd_run(&command))
  {
    nob_log(NOB_ERROR, "initial APK generation command failed");
    return false;
  }

  nob_set_current_dir("./build_android");
  nob_cmd_append(&command, "zip", "-0", "-r", "../unsigned.apk", ".");
  if (!nob_cmd_run(&command))
  {
    nob_log(NOB_ERROR, "failed to insert the game binary into the APK");
    return false;
  }

  nob_set_current_dir("..");

  if (nob_file_exists("./build_android/splashies.apk")
      && !nob_delete_file("./build_android/splashies.apk"))
  {
    nob_log(NOB_ERROR, "failed to clean last generated APK");
    return false;
  }

  nob_cmd_append(&command, "zipalign", "-v", "4", "unsigned.apk", "./build_android/splashies.apk");
  if (!nob_cmd_run(&command))
  {
    nob_log(NOB_ERROR, "APK alignment command failed");
    return false;
  }

  nob_delete_file("./unsigned.apk");

  nob_cmd_append(&command,
  "apksigner", "sign", "--ks", "./android/"KEYSTORE_NAME,
    "--ks-pass", "pass:"KEYSTORE_PASSWORD,
    "--key-pass", "pass:"KEYSTORE_PASSWORD,
    "./build_android/splashies.apk" // overwrites the file
  );

  if (!nob_cmd_run(&command))
  {
    nob_log(NOB_ERROR, "APK signature command failed");
    return false;
  }

  if (!nob_copy_file("./build_android/splashies.apk", "/sdcard/Download/splashies.apk"))
  {
    nob_log(NOB_ERROR, "failed to copy the APK into a global folder");
    return false;
  }

  const char RISH_COMMAND[] = 
    "mv /sdcard/Download/splashies.apk /data/local/tmp/splashies.apk "
    "&& pm install -i com.android.vending --user 0 /data/local/tmp/splashies.apk";

  if (!nob_file_exists("./android/rish.txt")
      && !nob_write_entire_file("./android/rish.txt", RISH_COMMAND, sizeof(RISH_COMMAND)))
  {
    nob_log(NOB_ERROR, "failed to prepare `rish` commands");
    return false;
  }

  nob_cmd_append(&command, "rish");
  if (!nob_cmd_run(&command, .stdin_path = "./android/rish.txt"))
  {
    nob_log(NOB_ERROR, "APK installation command failed");
    return false;
  }

  return true;
}

#else

bool build_termux(const Nob_File_Paths *sources)
{
  if (!nob_mkdir_if_not_exists("./build_windows"))
  {
    nob_log(NOB_ERROR, "failed to make the build folder");
    return false;
  }

  Nob_Cmd command = {0};
  nob_cmd_append(&command,
  "x86_64-w64-mingw32-clang",
    "-o", "./build_windows/splashies.exe",
    "./library/mingw_amd64/libraylib.a",
    "-lopengl32", "-lgdi32", "-lwinmm",
    "-Iinclude"
  );
  cmd_push_sources(&command, sources);

  if (!nob_cmd_run(&command))
  {
    nob_log(NOB_ERROR, "compiler command failed");
    return false;
  }

  if (!nob_copy_file(
        "./build_windows/splashies.exe",
        "/sdcard/1-calebe/emulators/winlator/splashies.exe"))
  {
    nob_log(NOB_ERROR, "failed to copy the binary into Winlator drive");
    return false;
  }

  return true;
}

#endif // APK and Winlator toggle

bool build(const Nob_File_Paths *sources)
{
  bool result = false;

#if defined(__linux__)
  if (getenv("TERMUX_VERSION") != NULL)
    result = build_termux(sources);
  else
    result = build_linux(sources);
#else
  #error "unknown OS (only linux is supported at the moment)"
#endif

  return result;
}

bool run_termux(void)
{
  Nob_Cmd command = {0};
  nob_cmd_append(&command,
    "am", "start", "--user", "0",
      "com.calebesouzas.splashies/android.app.NativeActivity"
  );
  if (!nob_cmd_run(&command))
  {
    return false;
  }
  return true;
}

bool run_linux(void)
{
  Nob_Cmd command = {0};
  nob_cmd_append(&command, "./build_linux/splashies");
  if (!nob_cmd_run(&command))
  {
    return false;
  }
  return true;
}

bool run(void)
{
  bool result = false;

#if defined(__linux__)
  if (getenv("TERMUX_VERSION") != NULL)
    result = run_termux();
  else
    result = run_linux();
#else
  #error "unknown OS (only linux is supported at the moment)"
#endif

  if (result == false)
  {
    nob_log(NOB_ERROR, "run game command failed");
  }
  return result;
}

int main(int argc, char **argv)
{
  NOB_GO_REBUILD_URSELF(argc, argv);

  Nob_File_Paths source_paths = {0};
  if (!find_file_by_extension("./source/", ".c", &source_paths))
  {
    nob_log(NOB_ERROR, "failed to walk over "SOURCE_PATH);
    return 1;
  }

  NOB_ASSERT(source_paths.count > 0);

  if (!build(&source_paths))
  {
    return 1;
  }

  if (argc > 1 && strncmp(argv[1], "run", 3) == 0)
  {
    if (!run())
    {
      return 1;
    }
  }
  return 0;
}
