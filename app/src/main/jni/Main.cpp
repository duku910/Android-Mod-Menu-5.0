#include <list>
#include <vector>
#include <string.h>
#include <pthread.h>
#include <thread>
#include <cstring>
#include <jni.h>
#include <unistd.h>
#include <fstream>
#include <iostream>
#include <dlfcn.h>
#include "Includes/Logger.h"
#include "Includes/obfuscate.h"
#include "Includes/Utils.h"
#include "KittyMemory/MemoryPatch.h"
#include "Menu/Setup.h"

#define targetLibName OBFUSCATE("libil2cpp.so")
#include "Includes/Macros.h"

bool UnlockPetsON;

bool (*old_unlockPets)(void *instance);
bool unlockPets(void *instance) {
    if (instance != NULL && UnlockPetsON) {
        return true;
    }
    return old_unlockPets(instance);
}

// we will run our hacks in a new thread so our while loop doesn't block process main thread
void *hack_thread(void *) {
    LOGI(OBFUSCATE("pthread created"));
    do {
        sleep(1);
    } while (!isLibraryLoaded(targetLibName));

    LOGI(OBFUSCATE("%s has been loaded"), (const char *) targetLibName);

#if defined(__aarch64__)
    HOOK_LIB("libil2cpp.so", "0x000000", unlockPets, old_unlockPets);
#else // 32bit
    // HOOK_LIB("libFileB.so", "0x000000", FunctionExample, old_FunctionExample);
    LOGI(OBFUSCATE("Done"));
#endif

    return NULL;
}

jobjectArray GetFeatureList(JNIEnv *env, jobject context) {
    jobjectArray ret;

    const char *features[] = {
            OBFUSCATE("Category_Your Hacks"), //Not counted
            OBFUSCATE("Toggle_Hack 1"),
            OBFUSCATE("Toggle_Hack 2"),
            OBFUSCATE("Toggle_Hack 3"),
            OBFUSCATE("Toggle_Hack 4"),
            OBFUSCATE("Toggle_Hack 5"),
    };

    //Now you dont have to manually update the number everytime;
    int Total_Feature = (sizeof features / sizeof features[0]);
    ret = (jobjectArray)
            env->NewObjectArray(Total_Feature, env->FindClass(OBFUSCATE("java/lang/String")),
                                env->NewStringUTF(""));

    for (int i = 0; i < Total_Feature; i++)
        env->SetObjectArrayElement(ret, i, env->NewStringUTF(features[i]));

    return (ret);
}

void Changes(JNIEnv *env, jclass clazz, jobject obj,
             jint featNum, jstring featName, jint value,
             jboolean boolean, jstring str) {
    const char *featNameCStr = featName ? env->GetStringUTFChars(featName, nullptr) : "";
    const char *strCStr = str ? env->GetStringUTFChars(str, nullptr) : "";

    LOGD(OBFUSCATE("Feature name: %d - %s | Value: = %d | Bool: = %d | Text: = %s"),
         featNum, featNameCStr, value, boolean, strCStr);

    if (featName) env->ReleaseStringUTFChars(featName, featNameCStr);
    if (str) env->ReleaseStringUTFChars(str, strCStr);

    // BE CAREFUL NOT TO ACCIDENTLY REMOVE break;
    switch (featNum) {
        case 1:
            UnlockPetsON = boolean;
            if (boolean) {
                Toast(env, obj, OBFUSCATE("ON"), ToastLength::LENGTH_LONG);
            } else {
                Toast(env, obj, OBFUSCATE("OFF"), ToastLength::LENGTH_LONG);
            }
            break;

        case 2:
            if (boolean) {
                Toast(env, obj, OBFUSCATE("ON"), ToastLength::LENGTH_LONG);
            } else {
                Toast(env, obj, OBFUSCATE("OFF"), ToastLength::LENGTH_LONG);
            }
            break;

        case 3:
            if (boolean) {
                Toast(env, obj, OBFUSCATE("ON"), ToastLength::LENGTH_LONG);
            } else {
                Toast(env, obj, OBFUSCATE("OFF"), ToastLength::LENGTH_LONG);
            }
            break;

        case 4:
            if (boolean) {
                Toast(env, obj, OBFUSCATE("ON"), ToastLength::LENGTH_LONG);
            } else {
                Toast(env, obj, OBFUSCATE("OFF"), ToastLength::LENGTH_LONG);
            }
            break;

        case 5:
            if (boolean) {
                Toast(env, obj, OBFUSCATE("ON"), ToastLength::LENGTH_LONG);
            } else {
                Toast(env, obj, OBFUSCATE("OFF"), ToastLength::LENGTH_LONG);
            }
            break;
    }
}

__attribute__((constructor))
void lib_main() {
    // Create a new thread so it does not block the main thread, means the game would not freeze
    pthread_t ptid;
    pthread_create(&ptid, NULL, hack_thread, NULL);
}

int RegisterMenu(JNIEnv *env) {
    JNINativeMethod methods[] = {
            {OBFUSCATE("Icon"), OBFUSCATE("()Ljava/lang/String;"), reinterpret_cast<void *>(Icon)},
            {OBFUSCATE("IconWebViewData"),  OBFUSCATE("()Ljava/lang/String;"), reinterpret_cast<void *>(IconWebViewData)},
            {OBFUSCATE("IsGameLibLoaded"),  OBFUSCATE("()Z"), reinterpret_cast<void *>(isGameLibLoaded)},
            {OBFUSCATE("Init"),  OBFUSCATE("(Landroid/content/Context;Landroid/widget/TextView;Landroid/widget/TextView;)V"), reinterpret_cast<void *>(Init)},
            {OBFUSCATE("SettingsList"),  OBFUSCATE("()[Ljava/lang/String;"), reinterpret_cast<void *>(SettingsList)},
            {OBFUSCATE("GetFeatureList"),  OBFUSCATE("()[Ljava/lang/String;"), reinterpret_cast<void *>(GetFeatureList)},
    };

    jclass clazz = env->FindClass(OBFUSCATE("com/android/support/Menu"));
    if (!clazz)
        return JNI_ERR;
    if (env->RegisterNatives(clazz, methods, sizeof(methods) / sizeof(methods[0])) != 0)
        return JNI_ERR;
    return JNI_OK;
}

int RegisterPreferences(JNIEnv *env) {
    JNINativeMethod methods[] = {
            {OBFUSCATE("Changes"), OBFUSCATE("(Landroid/content/Context;ILjava/lang/String;IZLjava/lang/String;)V"), reinterpret_cast<void *>(Changes)},
    };
    jclass clazz = env->FindClass(OBFUSCATE("com/android/support/Preferences"));
    if (!clazz)
        return JNI_ERR;
    if (env->RegisterNatives(clazz, methods, sizeof(methods) / sizeof(methods[0])) != 0)
        return JNI_ERR;
    return JNI_OK;
}

int RegisterMain(JNIEnv *env) {
    JNINativeMethod methods[] = {
            {OBFUSCATE("CheckOverlayPermission"), OBFUSCATE("(Landroid/content/Context;)V"), reinterpret_cast<void *>(CheckOverlayPermission)},
    };
    jclass clazz = env->FindClass(OBFUSCATE("com/android/support/Main"));
    if (!clazz)
        return JNI_ERR;
    if (env->RegisterNatives(clazz, methods, sizeof(methods) / sizeof(methods[0])) != 0)
        return JNI_ERR;

    return JNI_OK;
}

extern "C"
JNIEXPORT jint JNICALL
JNI_OnLoad(JavaVM *vm, void *reserved) {
    JNIEnv *env;
    vm->GetEnv((void **) &env, JNI_VERSION_1_6);
    if (RegisterMenu(env) != 0)
        return JNI_ERR;
    if (RegisterPreferences(env) != 0)
        return JNI_ERR;
    if (RegisterMain(env) != 0)
        return JNI_ERR;
    return JNI_VERSION_1_6;
}
