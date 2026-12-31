package com.committeeofzero.impacto;

import java.io.File;
import java.io.FileNotFoundException;
import java.io.FileOutputStream;
import java.io.IOException;
import java.io.InputStream;
import java.io.OutputStream;
import java.nio.file.Files;
import java.nio.file.Path;
import java.nio.file.Paths;
import java.util.Objects;
import java.util.function.Function;

import android.app.Activity;
import android.content.Context;
import android.content.Intent;
import android.content.pm.PackageManager;
import android.net.Uri;
import android.os.Build;
import android.os.Bundle;
import android.os.Environment;
import android.os.ParcelFileDescriptor;
import android.provider.DocumentsContract;
import android.provider.Settings;
import android.util.Log;
import android.content.SharedPreferences;
import android.widget.Toast;

import androidx.documentfile.provider.DocumentFile;

import org.libsdl.app.SDLActivity;

public class ImpactoActivity extends SDLActivity {
    public static final int RequestFolderCode = 1000;
    public static final String SharedPrefsUpdateTimeKey = "lastUpdateTime";
    public static final String SharedPrefsChosenDirKey = "pickedDirectory";

    private ParcelFileDescriptor cachedFd;

    /**
     * This method is called by SDL before loading the native shared libraries.
     * It can be overridden to provide names of shared libraries to be loaded.
     * The default implementation returns the defaults. It never returns null.
     * An array returned by a new implementation must at least contain "SDL3".
     * Also keep in mind that the order the libraries are loaded may matter.
     *
     * @return names of shared libraries to be loaded (e.g. "SDL3", "main").
     */
    @Override
    protected String[] getLibraries() {
        return new String[]{
                "impacto"
        };
    }

    @Override
    protected void onCreate(Bundle savedInstanceState) {
        File externalFilesDir = getExternalFilesDir(null);

        if (isFirstInstall() || isUpdated()) {
            copyAssetFolder("resources", getFilesDir().getAbsolutePath() + "/" + "resources");
            copyAssetFolder("profiles", externalFilesDir.getAbsolutePath() + "/" + "profiles");

            copyAssetFile("gamedefinitions.lua", externalFilesDir.getAbsolutePath() + "/" + "gamedefinitions.lua");
        }
        updateBasePaths();
        initDiscordSdk();
        super.onCreate(savedInstanceState);
    }

    private void initDiscordSdk() {
        try {
            Class.forName("com.discord.socialsdk.DiscordSocialSdkInit")
                    .getMethod("setEngineActivity", Activity.class)
                    .invoke(null, this);
        } catch (ReflectiveOperationException e) {
            Log.i("Impacto", "Discord Social SDK not available");
        }
    }

    public boolean copyAssetFolder(String srcName, String dstName) {
        try {
            boolean result = true;
            String[] fileList = getAssets().list(srcName);
            if (fileList == null) {
                return false;
            }

            if (fileList.length == 0) {
                result = copyAssetFile(srcName, dstName);
            } else {
                File file = new File(dstName);
                result = file.mkdirs();
                for (String filename : fileList) {
                    result &= copyAssetFolder(srcName + File.separator + filename, dstName + File.separator + filename);
                }
            }
            return result;
        } catch (IOException e) {
            Log.e(null, "Failed to copy folder \"" + srcName + ", error: \"" + e.getMessage() + "\"\n.");
            return false;
        }
    }

    public boolean copyAssetFile(String srcName, String dstName) {
        try (InputStream in = getAssets().open(srcName);
             OutputStream out = new FileOutputStream(new File(dstName));
        ) {
            byte[] buffer = new byte[1024];
            int read;
            while ((read = in.read(buffer)) != -1) {
                out.write(buffer, 0, read);
            }
            return true;
        } catch (IOException e) {
            Log.e(null, "Failed to copy file \"" + srcName + ", error: \"" + e.getMessage() + "\"\n.");
            return false;
        }
    }

    // https://stackoverflow.com/a/34194960/27686485
    public boolean isFirstInstall() {
        SharedPreferences prefs = this.getSharedPreferences("impacto", Context.MODE_PRIVATE);
        boolean hasPrevInstall = prefs.contains(SharedPrefsUpdateTimeKey);

        try {
            if (!hasPrevInstall) {
                long firstInstallTime = getPackageManager().getPackageInfo(getPackageName(), 0).firstInstallTime;
                prefs.edit().putLong(SharedPrefsUpdateTimeKey, firstInstallTime).apply();
            }
        } catch (PackageManager.NameNotFoundException e) {
            e.printStackTrace();
            return false;
        }

        return !hasPrevInstall;
    }

    public boolean isUpdated() {
        try {
            SharedPreferences prefs = this.getSharedPreferences("impacto", Context.MODE_PRIVATE);
            boolean hasPrevUpdate = prefs.contains(SharedPrefsUpdateTimeKey);

            long lastUpdateTime = getPackageManager().getPackageInfo(getPackageName(), 0).lastUpdateTime;
            long prevUpdateTime = prefs.getLong(SharedPrefsUpdateTimeKey, lastUpdateTime);
            prefs.edit().putLong(SharedPrefsUpdateTimeKey, lastUpdateTime).apply();

            return hasPrevUpdate && prevUpdateTime != lastUpdateTime;
        } catch (PackageManager.NameNotFoundException e) {
            e.printStackTrace();
            return false;
        }
    }

    public void updateBasePaths() {
        File externalFilesDir = getExternalFilesDir(null);
        String chosenDir = getChosenDirectory();
        if (externalFilesDir == null) return;
        String basepathsContents = String.format("""
                        root.BasePaths = {
                                RootInstallDir = "%1$s",
                                RootGamedataDir = "%2$s/gamedata",
                                RootProfilesDir = "%3$s/profiles",
                                RootPatchesDir = "%2$s/patches",
                                RootSavesDir = "%2$s/saves",
                            };
                        """,
                getFilesDir(),
                chosenDir,
                externalFilesDir.getAbsolutePath()
        );
        File basepaths = new File(externalFilesDir.getAbsolutePath(), "basepaths.lua");
        try (FileOutputStream fos = new FileOutputStream(basepaths)) {
            fos.write(basepathsContents.getBytes());
        } catch (IOException e) {
            Log.e("IO", "Error creating or writing basepaths", e);
        }

        if (chosenDir != null) {
            SharedPreferences prefs = this.getSharedPreferences("impacto", Context.MODE_PRIVATE);
            try {
                Files.createDirectories(Paths.get(chosenDir, "gamedata"));
                Files.createDirectories(Paths.get(chosenDir, "patches"));
                Files.createDirectories(Paths.get(chosenDir, "saves"));
                Path nomedia = Paths.get(chosenDir, ".nomedia");
                if (!Files.exists(nomedia)) Files.createFile(nomedia);
            } catch (IOException e) {
                Log.e("IO", "Error creating or writing directories", e);
            }
        }
    }

    public void chooseDirectory() {
        if (Build.VERSION.SDK_INT >= Build.VERSION_CODES.R && !Environment.isExternalStorageManager()) {
            Intent intent = new Intent(Settings.ACTION_MANAGE_APP_ALL_FILES_ACCESS_PERMISSION)
                    .setData(Uri.parse("package:" + getPackageName()));
            startActivity(intent);
            return;
        }

        Intent intent = new Intent(Intent.ACTION_OPEN_DOCUMENT_TREE);
        intent.putExtra(Intent.EXTRA_LOCAL_ONLY, true);
        intent.addFlags(Intent.FLAG_GRANT_READ_URI_PERMISSION |
                Intent.FLAG_GRANT_WRITE_URI_PERMISSION |
                Intent.FLAG_GRANT_PERSISTABLE_URI_PERMISSION);
        startActivityForResult(intent, RequestFolderCode);
    }

    // https://stackoverflow.com/a/58304368/27686485
    public String getChosenDirectory() {
        String result = getExternalFilesDir(null).toString();
        Function<ParcelFileDescriptor, String> fdToPath = parcelFileDescriptor -> {
            try {
                int fd = parcelFileDescriptor.getFd();
                Path symlink = Paths.get("/proc/self/fd/" + fd);
                String mntPath = Files.readSymbolicLink(symlink).toAbsolutePath().toString();
                return mntPath.replaceAll("/mnt/user/(\\d)/", "/storage/");
            } catch (IOException e) {
                showToast("Error accessing directory: " + e.getMessage(), Toast.LENGTH_LONG, -1, 0, 0);
                return null;
            }
        };

        if (cachedFd != null) return fdToPath.apply(cachedFd);

        SharedPreferences prefs = this.getSharedPreferences("impacto", Context.MODE_PRIVATE);
        String uriString = prefs.getString(SharedPrefsChosenDirKey, null);
        if (uriString == null) return result;
        DocumentFile tree = null;
        try {
            Uri uri = Uri.parse(uriString);
            tree = DocumentFile.fromTreeUri(getApplicationContext(), uri);
        } catch (IllegalArgumentException e) {
            prefs.edit().remove(SharedPrefsChosenDirKey).apply();
        }
        if (tree == null) return result;

        try {
            ParcelFileDescriptor parcelFileDescriptor = getContentResolver().openFileDescriptor(tree.getUri(), "r");
            String resolvedPath = fdToPath.apply(parcelFileDescriptor);
            if (resolvedPath != null) {
                result = resolvedPath;
                closeCachedFd();
                cachedFd = parcelFileDescriptor;
            }
        } catch (FileNotFoundException e) {
            Log.e("IO", "Error accessing directory", e);
        }
        return result;
    }

    @Override
    public void onActivityResult(int requestCode, int resultCode,
                                 Intent resultData) {
        if (requestCode == RequestFolderCode && resultCode == Activity.RESULT_OK && resultData != null) {
            Uri uri = resultData.getData();
            if (uri == null) return;
            SharedPreferences prefs = this.getSharedPreferences("impacto", Context.MODE_PRIVATE);
            String oldUriString = prefs.getString(SharedPrefsChosenDirKey, null);

            SharedPreferences.Editor editor = prefs.edit();
            editor.putString(SharedPrefsChosenDirKey, uri.toString());
            editor.apply();

            try {
                getContentResolver().takePersistableUriPermission(uri, Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
            } catch (SecurityException e) {
                Log.e("IO", "Failed to persist URI permission", e);
                showToast("Could not access that folder: " + e.getMessage(), Toast.LENGTH_LONG, -1, 0, 0);
                return;
            }

            // Only revoke the old grant if it's a different URI than the one we just took
            if (oldUriString != null && !oldUriString.equals(uri.toString())) {
                revokeUriPermission(Uri.parse(oldUriString), Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
            }
            closeCachedFd();
            updateBasePaths();
        }
        super.onActivityResult(requestCode, resultCode, resultData);
    }

    public void resetChosenDir() {
        SharedPreferences prefs = this.getSharedPreferences("impacto", Context.MODE_PRIVATE);
        String oldUriString = prefs.getString(SharedPrefsChosenDirKey, null);
        if (oldUriString != null) {
            revokeUriPermission(Uri.parse(oldUriString), Intent.FLAG_GRANT_READ_URI_PERMISSION | Intent.FLAG_GRANT_WRITE_URI_PERMISSION);
        }

        SharedPreferences.Editor editor = prefs.edit();
        editor.remove(SharedPrefsChosenDirKey);
        editor.apply();

        closeCachedFd();
        updateBasePaths();
    }

    private void closeCachedFd() {
        if (cachedFd != null) {
            try {
                cachedFd.close();
            } catch (IOException e) {
                Log.e("IO", "Error closing cached fd", e);
            }
        }
        cachedFd = null;
    }
}
