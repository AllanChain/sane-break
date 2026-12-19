<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_TW" sourcelanguage="en_US">
<context>
    <name>AutoStart</name>
    <message>
        <location filename="../../src/lib/linux/auto-start.cpp" line="54"/>
        <source>Failed to connect to Flatpak response</source>
        <extracomment>Error message when requesting autostart in Flatpak got no response</extracomment>
        <translation>無法獲取 Flatpak 回覆</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/auto-start.cpp" line="63"/>
        <source>Failed to read desktop entry packaged with app</source>
        <translation>無法讀取應用自帶的自啟動文件</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/auto-start.cpp" line="77"/>
        <location filename="../../src/lib/linux/auto-start.cpp" line="87"/>
        <location filename="../../src/lib/linux/auto-start.cpp" line="93"/>
        <source>Autostart desktop entry not writable</source>
        <extracomment>Error message when failed to write Linux desktop entry for autostart</extracomment>
        <translation>自動啟動文件無法被寫入</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/auto-start.cpp" line="111"/>
        <source>The request to autostart was cancelled</source>
        <extracomment>Error message when requesting autostart in Flatpak got cancelled by user</extracomment>
        <translation>自動啟動請求被拒絕</translation>
    </message>
    <message>
        <location filename="../../src/lib/windows/auto-start.cpp" line="45"/>
        <location filename="../../src/lib/windows/auto-start.cpp" line="62"/>
        <source>Disallowed by policy</source>
        <translation>被系統策略禁止</translation>
    </message>
    <message>
        <location filename="../../src/lib/windows/auto-start.cpp" line="48"/>
        <source>Disallowed by user</source>
        <translation>被用戶設置禁止</translation>
    </message>
    <message>
        <location filename="../../src/lib/windows/auto-start.cpp" line="82"/>
        <source>Unknown error in MSIX autostart</source>
        <translation>MSIX 自啟動遇到未知錯誤</translation>
    </message>
    <message>
        <location filename="../../src/lib/windows/auto-start.cpp" line="102"/>
        <source>Permission denied</source>
        <extracomment>Error message when requesting autostart got permission denied</extracomment>
        <translation>權限被拒絕</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/auto-start.cpp" line="44"/>
        <location filename="../../src/lib/windows/auto-start.cpp" line="105"/>
        <source>Unknown error</source>
        <extracomment>Error message when requesting autostart got unknown error</extracomment>
        <translation>未知錯誤</translation>
    </message>
</context>
<context>
    <name>BreakReminder</name>
    <message>
        <location filename="../../src/app/break-window.ui" line="91"/>
        <source>Break extended to make up for postponing</source>
        <translation>休息時間為彌補推遲而延長</translation>
    </message>
    <message>
        <location filename="../../src/app/break-window.ui" line="259"/>
        <source>Lock Screen</source>
        <translation>鎖屏</translation>
    </message>
    <message>
        <location filename="../../src/app/break-window.ui" line="345"/>
        <source>Pause Media</source>
        <translation>暫停媒體播放</translation>
    </message>
    <message>
        <location filename="../../src/app/break-window.ui" line="434"/>
        <source>Exit Force Break</source>
        <translation>退出強制休息</translation>
    </message>
</context>
<context>
    <name>BreakWindow</name>
    <message>
        <location filename="../../src/app/break-window.cpp" line="192"/>
        <source>Break will end at: %1</source>
        <translation>休息將在 %1 結束</translation>
    </message>
    <message>
        <location filename="../../src/app/break-window.cpp" line="194"/>
        <source>Break has ended</source>
        <translation>休息已結束</translation>
    </message>
</context>
<context>
    <name>Cli</name>
    <message>
        <location filename="../../src/core/cli.cpp" line="136"/>
        <source>Show the application version</source>
        <translation>顯示應用版本</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="141"/>
        <source>Show this help text</source>
        <translation>顯示此幫助文本</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="255"/>
        <source>Start the next break immediately</source>
        <translation>立即開始下一次休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="258"/>
        <source>Start the next big break immediately</source>
        <translation>立即開始下一次大休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="261"/>
        <source>Pause breaks by external control</source>
        <translation>通過外部控制暫停休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="264"/>
        <source>Resume breaks paused by external control</source>
        <translation>恢復被外部控制暫停的休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="267"/>
        <source>Enable breaks by clearing all pause reasons</source>
        <translation>清除所有暫停原因以啟用休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="269"/>
        <source>Show current break status</source>
        <translation>顯示當前休息狀態</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="273"/>
        <source>Manage meeting or presentation mode</source>
        <translation>管理會議或演示模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="278"/>
        <source>Start meeting mode for a duration</source>
        <translation>啟動指定時長的會議模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="281"/>
        <source>Meeting duration, for example 45m, 2700s, or 1h</source>
        <translation>會議時長，例如 45m、2700s 或 1h</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="285"/>
        <source>Meeting reason</source>
        <translation>會議原因</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="288"/>
        <source>End meeting mode</source>
        <translation>結束會議模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="291"/>
        <source>Start a break immediately</source>
        <translation>立即開始休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="294"/>
        <source>Schedule the next break after this duration</source>
        <translation>在此時長後安排下一次休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="299"/>
        <source>Extend the current meeting</source>
        <translation>延長當前會議</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="303"/>
        <source>Duration to extend, for example 10m, 600s, or 1h</source>
        <translation>延長的時長，例如 10m、600s 或 1h</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="308"/>
        <source>Manage focus mode</source>
        <translation>管理專注模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="313"/>
        <source>Start focus mode for a duration</source>
        <translation>啟動指定時長的專注模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="316"/>
        <source>Focus duration, for example 50m, 3000s, or 1h</source>
        <translation>專注時長，例如 50m、3000s 或 1h</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="320"/>
        <source>Focus reason</source>
        <translation>專注原因</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="323"/>
        <source>End focus mode</source>
        <translation>結束專注模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="326"/>
        <source>Postpone the next break</source>
        <translation>推遲下一次休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="330"/>
        <source>Duration to postpone, for example 10m, 600s, or 1h. Bare numbers are minutes.</source>
        <translation>推遲的時長，例如 10m、600s 或 1h。純數字表示分鐘。</translation>
    </message>
</context>
<context>
    <name>CommandIpc</name>
    <message>
        <location filename="../../src/core/command-ipc.cpp" line="114"/>
        <location filename="../../src/core/command-ipc.cpp" line="243"/>
        <source>Timed out while waiting for a response.</source>
        <translation>等待響應時超時。</translation>
    </message>
    <message>
        <location filename="../../src/core/command-ipc.cpp" line="69"/>
        <location filename="../../src/core/command-ipc.cpp" line="103"/>
        <location filename="../../src/core/command-ipc.cpp" line="166"/>
        <source>Received an invalid response from Sane Break.</source>
        <translation>收到來自 Sane Break 的無效響應。</translation>
    </message>
    <message>
        <location filename="../../src/core/command-ipc.cpp" line="292"/>
        <source>No running Sane Break instance is available.</source>
        <translation>沒有正在運行的 Sane Break 實例。</translation>
    </message>
    <message>
        <location filename="../../src/core/command-ipc.cpp" line="303"/>
        <source>Timed out while sending the command.</source>
        <translation>發送命令時超時。</translation>
    </message>
    <message>
        <location filename="../../src/core/command-ipc.cpp" line="200"/>
        <source>Unsupported command version.</source>
        <translation>不支持的命令版本。</translation>
    </message>
</context>
<context>
    <name>DayTimelineWidget</name>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="51"/>
        <source>Break</source>
        <translation>休息</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="50"/>
        <source>Tracked</source>
        <translation>計入</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="53"/>
        <source>Paused</source>
        <translation>暫停</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="54"/>
        <source>Away</source>
        <translation>離開</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="56"/>
        <source>Meeting</source>
        <translation>會議</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="57"/>
        <source>Focus</source>
        <translation>專注</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="59"/>
        <source>Postpone</source>
        <translation>推遲</translation>
    </message>
</context>
<context>
    <name>FocusUI</name>
    <message>
        <location filename="../../src/app/focus-window.ui" line="14"/>
        <source>Focus Mode</source>
        <translation>專注模式</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="20"/>
        <source>&lt;h2&gt;Focus Mode&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;專注模式&lt;/h2&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="27"/>
        <source>Briefly describe what are you working on:</source>
        <translation>簡要說明正在進行的工作：</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="40"/>
        <source>Enter at least 6 characters.</source>
        <translation>請輸入至少 6 個字符。</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="68"/>
        <source>Focus duration</source>
        <translation>專注時長</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="75"/>
        <source> min</source>
        <translation> 分鐘</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="138"/>
        <source>The break schedule will be temporarily switched to:</source>
        <translation>休息計劃會被暫時調整為：</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="155"/>
        <source>A &lt;b&gt;%1&lt;/b&gt; seconds small break every &lt;b&gt;%2&lt;/b&gt; minutes</source>
        <translation>每 &lt;b&gt;%2&lt;/b&gt; 分鐘一次 &lt;b&gt;%1&lt;/b&gt; 秒的小休息</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="172"/>
        <source>1 in every &lt;b&gt;%2&lt;/b&gt; breaks is a &lt;b&gt;%1&lt;/b&gt; seconds big break</source>
        <translation>每 &lt;b&gt;%2&lt;/b&gt; 次休息是一次 &lt;b&gt;%1&lt;/b&gt; 秒的大休息</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="201"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="214"/>
        <source>Take a %1 second break to enter focus mode</source>
        <translation>休息 %1 秒以進入專注模式</translation>
    </message>
</context>
<context>
    <name>FocusWindow</name>
    <message>
        <location filename="../../src/app/focus-window.cpp" line="86"/>
        <source>Optional — briefly describe what you&apos;re working on.</source>
        <translation>可選 — 簡要說明正在進行的工作。</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.cpp" line="89"/>
        <source>Enter at least %1 characters.</source>
        <translation>請輸入至少 %1 個字符。</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.cpp" line="96"/>
        <source>Add a little more detail.</source>
        <translation>請補充更多細節。</translation>
    </message>
</context>
<context>
    <name>HeadsUpWindow</name>
    <message>
        <location filename="../../src/app/heads-up-window.cpp" line="107"/>
        <source>Break soon</source>
        <translation>即將休息</translation>
    </message>
    <message>
        <location filename="../../src/app/heads-up-window.cpp" line="116"/>
        <source>Click to start</source>
        <translation>點擊開始</translation>
    </message>
</context>
<context>
    <name>LanguageSelect</name>
    <message>
        <location filename="../../src/app/widgets/language-select.cpp" line="67"/>
        <location filename="../../src/app/widgets/language-select.cpp" line="94"/>
        <source>Default</source>
        <translation>默認語言</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/language-select.cpp" line="79"/>
        <source>English</source>
        <comment>current language</comment>
        <extracomment>This is the name of the current language in the current language</extracomment>
        <translation>繁體中文</translation>
    </message>
</context>
<context>
    <name>MeetingPrompt</name>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="14"/>
        <source>Meeting Mode Ended</source>
        <translation>會議模式結束</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="20"/>
        <source>&lt;h2&gt;Meeting Mode Ended&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;會議模式結束&lt;/h2&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="30"/>
        <source>Your meeting/presentation mode has ended. Would you like to take a break?</source>
        <translation>您會議或演示模式已經結束。準備好休息一下了嗎？</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="63"/>
        <source>Break in %1 minutes</source>
        <translation>%1 分鐘後休息</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="70"/>
        <source>Not yet (extend %1 minutes)</source>
        <translation>不是現在（延長 %1 分鐘）</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="53"/>
        <source>Break now (%1s)</source>
        <translation>現在休息 (%1s)</translation>
    </message>
</context>
<context>
    <name>MeetingUI</name>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="14"/>
        <source>Meeting Mode</source>
        <translation>會議模式</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="20"/>
        <source>&lt;h2&gt;Meeting/Presentation Mode&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;會議/演示 模式&lt;/h2&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="27"/>
        <source>Briefly describe this meeting/presentation:</source>
        <translation>簡要說明這次會議/演示的內容：</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="40"/>
        <source>Enter at least 6 characters.</source>
        <translation>請輸入至少 6 個字符。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="68"/>
        <source>It will end at</source>
        <translation>預計結束於</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="129"/>
        <source>No break reminders will show before &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; 之前不會有休息提示</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="164"/>
        <source>We&apos;ll check in with you before showing a break reminder.</source>
        <translation>在顯示休息提示前，我們會先與您確認。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="191"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="204"/>
        <source>Enter Meeting/Presentation Mode</source>
        <translation>進入會議/演示模式</translation>
    </message>
</context>
<context>
    <name>MeetingWindow</name>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="81"/>
        <source>tomorrow at %1</source>
        <translation>明天 %1</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="88"/>
        <source>Choose a future end time and enter at least %1 characters.</source>
        <translation>請選擇一個未來的結束時間，並輸入至少 %1 個字符。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="98"/>
        <source>Choose an end time later than now.</source>
        <translation>請選擇一個晚於當前時間的結束時間。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="101"/>
        <source>Choose a later time today, or a tomorrow time before %1.</source>
        <translation>請選擇今天稍晚的時間，或明天 %1 之前的時間。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="112"/>
        <source>Optional — briefly describe what you&apos;re working on.</source>
        <translation>可選 — 簡要說明正在進行的工作。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="115"/>
        <source>Enter at least %1 characters.</source>
        <translation>請輸入至少 %1 個字符。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="122"/>
        <source>Add a little more detail.</source>
        <translation>請補充更多細節。</translation>
    </message>
</context>
<context>
    <name>PostponeUI</name>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="14"/>
        <source>Postpone</source>
        <translation>推遲</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="20"/>
        <source>&lt;h2&gt;Postponing this break&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;推遲此次休息&lt;/h2&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="27"/>
        <source>Postponing this break by &lt;b&gt;%1&lt;/b&gt; minutes will:</source>
        <translation>推遲此次休息 &lt;b&gt;%1&lt;/b&gt; 分鐘將：</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="57"/>
        <source>Shorten your next work session by &lt;b&gt;%1&lt;/b&gt; minutes;</source>
        <translation>縮短下次工作時段&lt;b&gt;%1&lt;/b&gt;分鐘；</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="92"/>
        <source>Extend the break by &lt;b&gt;%1&lt;/b&gt; seconds.</source>
        <translation>延長 &lt;b&gt;%1&lt;/b&gt; 秒休息時間。</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="122"/>
        <source>Postpone by</source>
        <translation>推遲時長</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="129"/>
        <source> min</source>
        <translation> 分鐘</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="187"/>
        <source>You won&apos;t be able to postpone this break again. It will start automatically at the scheduled time.</source>
        <translation>你將無法再次推遲這次休息。它將在預定時間自動開始。</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="222"/>
        <source>You can still start the break early. If you do, the adjustments above will be recalculated based on the actual time.</source>
        <translation>你仍可提前開始休息。若提前開始，上述調整將根據實際時間重新計算。</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="249"/>
        <source>Keep original schedule</source>
        <translation>保持原計劃</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="262"/>
        <source>Do the adjustments</source>
        <translation>應用修改</translation>
    </message>
</context>
<context>
    <name>PrefWindow</name>
    <message>
        <location filename="../../src/app/pref-window.ui" line="126"/>
        <source>Pause</source>
        <translation>暫停</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="161"/>
        <source>General</source>
        <translation>通用</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="183"/>
        <source>About</source>
        <translation>關於</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2059"/>
        <location filename="../../src/app/pref-window.ui" line="2097"/>
        <source>Bell before breaks</source>
        <translation>休息前提示音</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2014"/>
        <location filename="../../src/app/pref-window.ui" line="2139"/>
        <source>Bell after breaks</source>
        <translation>休息後提示音</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="954"/>
        <source>Time in seconds before forcing break after work reminder appears.</source>
        <extracomment>Tooltip for &quot;Flash break prompt for&quot; config</extracomment>
        <translation>休息提醒彈出後允許繼續工作的時長（秒），超時則強制休息。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="75"/>
        <source>Schedule</source>
        <translation>休息計劃</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="94"/>
        <source>Reminder</source>
        <translation>提示窗口</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="142"/>
        <source>Sound</source>
        <translation>聲音</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="379"/>
        <location filename="../../src/app/pref-window.ui" line="635"/>
        <source>Length of work time between breaks</source>
        <extracomment>Tooltip for &quot;Break every&quot; config (small break)</extracomment>
        <translation>兩次休息之間的工作時間</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="382"/>
        <location filename="../../src/app/pref-window.ui" line="429"/>
        <location filename="../../src/app/pref-window.ui" line="638"/>
        <location filename="../../src/app/pref-window.ui" line="685"/>
        <source>Break every</source>
        <translation>休息提示間隔</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="426"/>
        <location filename="../../src/app/pref-window.ui" line="682"/>
        <source>Every so many breaks will be a big break</source>
        <extracomment>Tooltip for &quot;Break every&quot; config (big break)</extracomment>
        <translation>每這麼多次休息開始大休息</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="511"/>
        <source>&lt;h3&gt;Focus Schedule&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;專注休息計劃&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="521"/>
        <source>When you activate Focus Mode from the tray, breaks will follow this schedule instead. Use it for shorter breaks when you need to stay focused.</source>
        <translation>在托盤中啟用專注模式將按此計劃進行休息。您可以用它來減少休息時長以保持專注。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="964"/>
        <source>After idle for that long during break, Sane Break will keep full screen and there&apos;s no way back.</source>
        <extracomment>Tooltip for &quot;Confirm break after&quot; config</extracomment>
        <translation>休息提示開始後，在給定時間內持續處於空閒狀態，則將自動進入強制休息狀態，不會因為用戶輸入而重新計時。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="967"/>
        <source>Confirm break after</source>
        <translation>確認休息時間</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1098"/>
        <source>Close windows right after small break ends</source>
        <translation>小休息結束後立即關閉窗口</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1105"/>
        <source>Close windows right after big break ends</source>
        <translation>大休息結束後立即關閉窗口</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1158"/>
        <source>Flash speed</source>
        <translation>閃爍速度</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1220"/>
        <location filename="../../src/app/pref-window.ui" line="1253"/>
        <source>(One line per message)</source>
        <translation>（每行一條提示文本）</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1082"/>
        <source>Max number of force break exits</source>
        <translation>退出強制休息次數上限</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="110"/>
        <source>Interface</source>
        <translation>界面</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1089"/>
        <source> times</source>
        <translation> 次</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1290"/>
        <location filename="../../src/app/pref-window.ui" line="1336"/>
        <source>Time when break ends</source>
        <translation>休息結束時間</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1311"/>
        <location filename="../../src/app/pref-window.ui" line="1357"/>
        <source>Countdown timer</source>
        <translation>倒計時</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1283"/>
        <location filename="../../src/app/pref-window.ui" line="1329"/>
        <source>Progress bar</source>
        <translation>進度條</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1297"/>
        <location filename="../../src/app/pref-window.ui" line="1343"/>
        <source>Clock</source>
        <translation>時鐘</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1304"/>
        <location filename="../../src/app/pref-window.ui" line="1350"/>
        <source>Buttons</source>
        <translation>按鈕</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1366"/>
        <source>&lt;h3&gt;Color Theme&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;顏色主題&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1366"/>
        <source>All color are in &lt;code&gt;#AARRGGBB&lt;/code&gt; format.</source>
        <translation>所有顏色的格式均為 &lt;code&gt;#AARRGGBB&lt;/code&gt;。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1552"/>
        <source>Message</source>
        <translation>提示文本</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1569"/>
        <source>Count down</source>
        <translation>倒計時</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1619"/>
        <source>&lt;h3&gt;Pause Conditions&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;暫停條件&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1725"/>
        <source>&lt;h3&gt;Pause on Running Programs&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;運行程序時暫停&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1732"/>
        <source>Pause breaks while any matching program is running. Enter a program name (e.g. obs, Zoom.app) or a path. Use * as a wildcard.</source>
        <translation>當任何匹配的程序運行時暫停休息。輸入程序名稱（例如 obs、Zoom.app）或路徑。使用 * 作為通配符。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1744"/>
        <source>Add program or pattern (e.g. obs, obs*.exe)…</source>
        <translation>添加程序或模式（例如 obs、obs*.exe）…</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1751"/>
        <source>Add</source>
        <translation>添加</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1781"/>
        <source>Pick Running…</source>
        <translation>選擇運行中的程序…</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1932"/>
        <source>Long pause threshold</source>
        <translation>長時間暫停閾值</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1986"/>
        <source>Short pause threshold</source>
        <translation>短時間暫停閾值</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2151"/>
        <source>&lt;strong&gt;Tip&lt;/strong&gt;: Use &lt;i&gt;Browse&lt;/i&gt; to select a custom sound file. A copy of the file will be saved so it can always be played.</source>
        <translation>&lt;strong&gt;提示&lt;/strong&gt;: 使用 &lt;i&gt;瀏覽&lt;/i&gt; 來選取自定義的聲音文件。文件會被複制一份以保證可以被播放。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2238"/>
        <source>Command or script executed on break and pause events (break-customize, break-start, break-prompt, break-fullscreen, break-end, pause-start, pause-end).</source>
        <translation>在休息和暫停事件（break-customize、break-start、break-prompt、break-fullscreen、break-end、pause-start、pause-end）時執行的命令或腳本。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2241"/>
        <source>Lifecycle hook script</source>
        <translation>生命週期鉤子腳本</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2280"/>
        <source>Let&apos;s say you&apos;ve configured it to 2 minutes. If the break is shorter than 2 minutes, the
screen will lock 2 minutes after the break starts, provided there is no activity after the
break. If the break is longer than 2 minutes, the screen will be locked regardless.</source>
        <extracomment>Tooltip for &quot;Auto screen lock&quot; config</extracomment>
        <translation>假設設置為 2 分鐘，則如果休息持續時間短於 2 分鐘，只要休息
結束後用戶沒有活動，屏幕會在休息提示開始後的 2 分鐘自動鎖
定。如果休息持續超過 2 分鐘，則屏幕必然會自動鎖定。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2285"/>
        <source>Automatic screen lock after break start</source>
        <translation>休息開始一段時間後自動鎖屏</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2196"/>
        <source>&lt;a href=&quot;https://hosted.weblate.org/engage/sane-break/&quot;&gt;Help translate!&lt;/a&gt;</source>
        <translation>&lt;a href=&quot;https://hosted.weblate.org/engage/sane-break/&quot;&gt;幫我們翻譯！&lt;/a&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2404"/>
        <source>&lt;div&gt;
&lt;span style=&quot;font-size: 26px; font-weight: bold&quot;&gt;Sane Break&lt;/span&gt;
v%1
&lt;/div&gt;
&lt;p&gt;Remind breaks without mindless skips. &lt;/p&gt;
&lt;p&gt;2024-2026, &lt;a href=&quot;https://github.com/AllanChain/sane-break/&quot;&gt;Sane Break developers&lt;/a&gt; (&lt;a href=&quot;https://www.gnu.org/licenses/gpl-3.0.en.html&quot;&gt;GPL 3.0&lt;/a&gt;)
&lt;/p&gt;</source>
        <translation>&lt;div&gt;
&lt;span style=&quot;font-size: 26px; font-weight: bold&quot;&gt;Sane Break&lt;/span&gt;
v%1
&lt;/div&gt;
&lt;p&gt;拒絕無意識跳過的休息提示器 &lt;/p&gt;
&lt;p&gt;2024-2026, &lt;a href=&quot;https://github.com/AllanChain/sane-break/&quot;&gt;Sane Break developers&lt;/a&gt; (&lt;a href=&quot;https://www.gnu.org/licenses/gpl-3.0.en.html&quot;&gt;GPL 3.0&lt;/a&gt;)
&lt;/p&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="325"/>
        <location filename="../../src/app/pref-window.ui" line="581"/>
        <source>Duration of small breaks (in seconds)</source>
        <extracomment>Tooltip for &quot;Break length&quot; config (small break)</extracomment>
        <translation>小休息持續多少秒</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="499"/>
        <location filename="../../src/app/pref-window.ui" line="755"/>
        <source>Duration of big breaks (in seconds)</source>
        <extracomment>Tooltip for &quot;Break length&quot; config (big break)</extracomment>
        <translation>大休息持續多少秒</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2011"/>
        <location filename="../../src/app/pref-window.ui" line="2056"/>
        <source>Try restart Sane Break if no sound</source>
        <translation>如果沒有聲音，請嘗試重啟 Sane Break</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2028"/>
        <location filename="../../src/app/pref-window.ui" line="2042"/>
        <location filename="../../src/app/pref-window.ui" line="2104"/>
        <location filename="../../src/app/pref-window.ui" line="2118"/>
        <source>Play</source>
        <translation>播放</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1628"/>
        <source>Sane Break will pause if it detects no activity for this many minutes</source>
        <extracomment>Tooltip for &quot;Pause if idle for&quot; config</extracomment>
        <translation>在這麼多時間內沒有活動，Sane Break 將暫停計時</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1631"/>
        <source>Pause if idle for</source>
        <translation>空閒一段時間後暫停</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="275"/>
        <location filename="../../src/app/pref-window.ui" line="531"/>
        <location filename="../../src/app/pref-window.ui" line="2002"/>
        <source>&lt;h3&gt;Small Breaks&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;小休息&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="275"/>
        <location filename="../../src/app/pref-window.ui" line="531"/>
        <location filename="../../src/app/pref-window.ui" line="2002"/>
        <source>&lt;h4&gt;Small Breaks&lt;/h4&gt;</source>
        <translation>&lt;h4&gt;小休息&lt;/h4&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="335"/>
        <location filename="../../src/app/pref-window.ui" line="436"/>
        <location filename="../../src/app/pref-window.ui" line="591"/>
        <location filename="../../src/app/pref-window.ui" line="692"/>
        <location filename="../../src/app/pref-window.ui" line="1672"/>
        <location filename="../../src/app/pref-window.ui" line="1916"/>
        <location filename="../../src/app/pref-window.ui" line="1970"/>
        <source> min</source>
        <translation> 分鐘</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="284"/>
        <location filename="../../src/app/pref-window.ui" line="540"/>
        <location filename="../../src/app/pref-window.ui" line="913"/>
        <location filename="../../src/app/pref-window.ui" line="1002"/>
        <location filename="../../src/app/pref-window.ui" line="1032"/>
        <location filename="../../src/app/pref-window.ui" line="1062"/>
        <source> sec</source>
        <translation> 秒鐘</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="328"/>
        <location filename="../../src/app/pref-window.ui" line="502"/>
        <location filename="../../src/app/pref-window.ui" line="584"/>
        <location filename="../../src/app/pref-window.ui" line="758"/>
        <source>Break length</source>
        <translation>休息時長</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="391"/>
        <location filename="../../src/app/pref-window.ui" line="647"/>
        <location filename="../../src/app/pref-window.ui" line="2075"/>
        <source>&lt;h3&gt;Big Breaks&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;大休息&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="391"/>
        <location filename="../../src/app/pref-window.ui" line="647"/>
        <location filename="../../src/app/pref-window.ui" line="2075"/>
        <source>&lt;h4&gt;Big Breaks&lt;/h4&gt;</source>
        <translation>&lt;h4&gt;大休息&lt;/h4&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="268"/>
        <source>&lt;h3&gt;Normal Schedule&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;正常休息計劃&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="398"/>
        <location filename="../../src/app/pref-window.ui" line="654"/>
        <source>Enabled</source>
        <translation>啟用</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="410"/>
        <location filename="../../src/app/pref-window.ui" line="666"/>
        <source> breaks</source>
        <translation> 次休息</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="767"/>
        <source>&lt;h3&gt;Postpone&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;推遲&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="774"/>
        <source>Maximum postpone time as a percentage of your work session (&lt;b&gt;%1&lt;/b&gt; min)</source>
        <translation>最大延遲時間佔工作時段的百分比（&lt;b&gt;%1&lt;/b&gt; 分鐘）</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="811"/>
        <source>Postponing breaks adds extra time to your next long break, proportional to how much time you postponed. You can adjust the multiplier for how much extra time is added.</source>
        <translation>推遲休息時間會為下次長休息增加額外時長，該時長與推遲的時長成正比。您可以調整係數數來控制額外增加的時長。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="862"/>
        <source>Minimum number of characters required for the reason when entering meeting or focus mode. Set to 0 to make the reason optional.</source>
        <extracomment>Tooltip for minimum reason length</extracomment>
        <translation>進入會議或專注模式時，原因所需的最小字符數。設為 0 則原因變為可選。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="865"/>
        <source>Minimum reason length for meeting and focus mode</source>
        <translation>會議和專注模式的最小原因長度</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="897"/>
        <source>&lt;h3&gt;Reminder Behavior&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;提醒行為&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="897"/>
        <source>&lt;p&gt;Sane Break shows a small prompt for &lt;b&gt;%1&lt;/b&gt; seconds. If you stop your activity during that time, or choose to continue until the timer runs out, it transitions to full-screen. During the break, Sane Break locks into full-screen mode after &lt;b&gt;%2&lt;/b&gt; seconds of inactivity. If you resume activity before the lock, the prompt shrinks to a small window temporarily but re-expands to full-screen when you&apos;re idle again or the timer ends.&lt;/p&gt;</source>
        <translation>&lt;p&gt;Sane Break 會顯示一個持續 &lt;b&gt;%1&lt;/b&gt; 秒的小型提示窗。若您在此期間停止活動，或選擇繼續超過這個時間，界面將轉換至全屏模式。休息期間，若持續 &lt;b&gt;%2&lt;/b&gt; 秒無操作，Sane Break 會鎖定全屏狀態。若在鎖定前恢復活動，提示窗會暫時縮成小窗口，但當再次無操作或到時間後，界面將重新轉換至全屏。&lt;/p&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="957"/>
        <source>Show break prompt for</source>
        <translation>提示窗口顯示時間</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1022"/>
        <source>Tray icon will start flashing this many seconds before the break. Set to 0 to disable.</source>
        <extracomment>Tooltip for &quot;Flash tray icon before break&quot; config</extracomment>
        <translation>閃爍托盤圖標會在休息開始前幾秒鐘開始閃爍。設為 0 以禁用。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1025"/>
        <source>Flash tray icon before break</source>
        <translation>休息開始前閃爍托盤圖標</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1052"/>
        <source>Show a small notification this many seconds before the break starts. Click it to start the break early. Set to 0 to disable.</source>
        <extracomment>Tooltip for &quot;Show heads-up before break&quot; config</extracomment>
        <translation>在休息開始前這麼多秒顯示一個小通知。點擊可提前開始休息。設為 0 以禁用。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1055"/>
        <source>Show heads-up before break</source>
        <translation>休息前顯示懸浮通知</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1116"/>
        <source>&lt;h3&gt;Tray Icon&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;托盤圖標&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1128"/>
        <source>Tray icon style</source>
        <translation>托盤圖標樣式</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1143"/>
        <source>&lt;h3&gt;Flashing Prompt&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;閃爍提示&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1202"/>
        <source>&lt;h3&gt;Full-Screen Break&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;全屏休息&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1227"/>
        <source>Big break messages:</source>
        <translation>大休息提示文本：</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1237"/>
        <source>Small break messages:</source>
        <translation>小休息提示文本：</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1262"/>
        <source>&lt;h3&gt;Components to Show&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;顯示組件&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1262"/>
        <source>&lt;p&gt;User interface components to show in the full-screen break window. The progress bar also appears in the flashing prompt.&lt;/p&gt;</source>
        <translation>&lt;p&gt;在全屏休息窗口中顯示的界面組件。進度條也會出現在閃爍提示中。&lt;/p&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1274"/>
        <location filename="../../src/app/pref-window.ui" line="1374"/>
        <source>&lt;h4&gt;Small break&lt;/h4&gt;</source>
        <translation>&lt;h4&gt;小休息&lt;/h4&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1320"/>
        <location filename="../../src/app/pref-window.ui" line="1457"/>
        <source>&lt;h4&gt;Big break&lt;/h4&gt;</source>
        <translation>&lt;h4&gt;大休息&lt;/h4&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1386"/>
        <location filename="../../src/app/pref-window.ui" line="1469"/>
        <source>Background color</source>
        <translation>背景顏色</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1403"/>
        <location filename="../../src/app/pref-window.ui" line="1486"/>
        <source>Prompt flash</source>
        <translation>提示閃爍</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1424"/>
        <location filename="../../src/app/pref-window.ui" line="1507"/>
        <source>Background image</source>
        <translation>背景圖片</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1434"/>
        <location filename="../../src/app/pref-window.ui" line="1517"/>
        <location filename="../../src/app/pref-window.ui" line="2250"/>
        <source>None</source>
        <translation>無</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1448"/>
        <location filename="../../src/app/pref-window.ui" line="1531"/>
        <location filename="../../src/app/pref-window.ui" line="2264"/>
        <source>Clear</source>
        <translation>清除</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1540"/>
        <source>&lt;h4&gt;Shared&lt;/h4&gt;</source>
        <translation>&lt;h4&gt;通用&lt;/h4&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1595"/>
        <source>&lt;p&gt;To preview break windows, save all changes first. The preview begins with a 2-second flashing prompt, followed by a 4-second full-screen break. A small break window will appear first, then a big break window.&lt;/p&gt;</source>
        <translation>&lt;p&gt;預覽休息窗口前，請先保存所有設置。預覽時，會先顯示2秒提示小窗，隨後進入4秒全屏窗口。先顯示小休息窗口，再顯示大休息窗口。&lt;/p&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1605"/>
        <source>Preview Break Windows</source>
        <translation>預覽休息窗口</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1690"/>
        <source>Video players, presentations, and some games prevent the screen from sleeping. When on, that counts as activity so the idle pause won&apos;t trigger while they run; when off, only your actual input counts. Effectiveness varies by platform: full on ext-idle-notify Wayland; best-effort on X11 where only XScreenSaverSuspend-based inhibition is detected.</source>
        <translation>視頻播放器、演示文稿和某些遊戲會阻止屏幕休眠。啟用時，這些情況會被視為活動，因此在它們運行時不會觸發空閒暫停；禁用時，僅將您的實際輸入視為活動。效果因平臺而異：在支持 ext-idle-notify 的 Wayland 上效果完整；在 X11 上盡力而為，僅能檢測基於 XScreenSaverSuspend 的抑制。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1693"/>
        <source>When an app keeps the screen awake, count it as activity (e.g. video playback)</source>
        <translation>當應用保持屏幕喚醒時，將其視為活動（例如視頻播放）</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1700"/>
        <source>Pause on battery</source>
        <translation>電池供電時暫停</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1813"/>
        <source>&lt;h3&gt;External Monitors&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;外接顯示器&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1820"/>
        <source>Pause when unknown monitor is connected</source>
        <translation>在連接未知顯示器時暫停</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1842"/>
        <source>Mark currently connected monitors as known</source>
        <translation>將當前連接的顯示器標記為已知</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1801"/>
        <location filename="../../src/app/pref-window.ui" line="1862"/>
        <source>Remove selected</source>
        <translation>刪除選中</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1871"/>
        <source>&lt;h3&gt;Reset Break Schedule After Pause&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;暫停後重置計時&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1871"/>
        <source>&lt;p&gt;Sane Break will adjust the break schedule after pausing:&lt;/p&gt;
&lt;ul&gt;
  &lt;li&gt;If the pause is short, Sane Break will reset the time to the next break.&lt;/li&gt;
  &lt;li&gt;If it is longer, Sane Break will reset the entire break cycle, and the next break will be the first small break in the cycle.&lt;/li&gt;
&lt;/ul&gt;</source>
        <translation>&lt;p&gt;Sane Break 會在暫停後調整計時：&lt;/p&gt;
&lt;ul&gt;
  &lt;li&gt;短時間暫停後，Sane Break 會重置到下一次休息的時間&lt;/li&gt;
  &lt;li&gt;長時間暫停後，Sane Break 會重置整個休息循環，下一次休息是循環中的第一個小休息&lt;/li&gt;
&lt;/ul&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1441"/>
        <location filename="../../src/app/pref-window.ui" line="1524"/>
        <location filename="../../src/app/pref-window.ui" line="2035"/>
        <location filename="../../src/app/pref-window.ui" line="2049"/>
        <location filename="../../src/app/pref-window.ui" line="2111"/>
        <location filename="../../src/app/pref-window.ui" line="2125"/>
        <location filename="../../src/app/pref-window.ui" line="2257"/>
        <source>Browse</source>
        <translation>瀏覽</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2189"/>
        <source>Configuration file</source>
        <translation>配置文件</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2219"/>
        <source>Database file</source>
        <translation>數據庫文件</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2300"/>
        <source>Launch Sane Break at start up</source>
        <translation>開機自動啟動 Sane Break</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2513"/>
        <source>Website &amp;&amp; User Guide</source>
        <translation>網站和用戶指南</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2545"/>
        <source>Get the Source Code</source>
        <translation>獲取源代碼</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2577"/>
        <source>Help Us Translate!</source>
        <translation>幫助我們翻譯！</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2668"/>
        <source>Revert to Last Saved</source>
        <translation>恢復上次設置</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2167"/>
        <source>Language</source>
        <translation>語言</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2206"/>
        <source>Change of language will take effect after app restart.</source>
        <translation>改變語言將在重啟應用後生效。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2611"/>
        <source>Third-party Libraries Licenses</source>
        <translation>第三方庫許可</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2675"/>
        <source>Defaults</source>
        <translation>恢復默認</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2698"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
</context>
<context>
    <name>PreferenceWindow</name>
    <message numerus="yes">
        <location filename="../../src/app/pref-window.cpp" line="571"/>
        <location filename="../../src/app/pref-window.cpp" line="572"/>
        <location filename="../../src/app/pref-window.cpp" line="573"/>
        <source>%n min</source>
        <translation>
            <numerusform>%n 分鐘</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/pref-window.cpp" line="143"/>
        <location filename="../../src/app/pref-window.cpp" line="161"/>
        <source>Every %n min</source>
        <translation>
            <numerusform>每 %n 分鐘</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/pref-window.cpp" line="570"/>
        <source>%n sec</source>
        <translation>
            <numerusform>%n 秒</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="569"/>
        <source>Disabled</source>
        <translation>禁用</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="273"/>
        <source>Color</source>
        <translation>彩色</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="275"/>
        <source>Monochrome</source>
        <translation>單色</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="277"/>
        <source>Monochrome (Light)</source>
        <translation>單色（淺色）</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="278"/>
        <source>Monochrome (Dark)</source>
        <translation>單色（深色）</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="579"/>
        <source>Start next break after middle clicking on tray icon</source>
        <translation>在中鍵托盤圖標後，立刻開始下一次休息</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="584"/>
        <source>Start next break after double clicking on tray icon</source>
        <translation>在雙擊托盤圖標後，立刻開始下一次休息</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="752"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="753"/>
        <source>Discard</source>
        <translation>放棄</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="754"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="792"/>
        <source>Failed to save a copy of the selected file.</source>
        <translation>無法保存所選文件的副本。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="800"/>
        <source>Select Sound File</source>
        <translation>選取聲音文件</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="801"/>
        <source>Sound Files (*.mp3 *.wav *.ogg *.flac *.m4a)</source>
        <translation>聲音文件 (*.mp3 *.wav *.ogg *.flac *.m4a)</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="822"/>
        <source>Select Hook Script</source>
        <translation>選擇鉤子腳本</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="920"/>
        <source>Not currently running</source>
        <translation>當前未運行</translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/pref-window.cpp" line="925"/>
        <source>… and %n more</source>
        <translation>
            <numerusform>… 以及另外 %n 個</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="928"/>
        <source>Running:
%1</source>
        <translation>正在運行：
%1</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="791"/>
        <source>Error</source>
        <translation>錯誤</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="811"/>
        <source>Select Background Image</source>
        <translation>選擇背景圖片</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="812"/>
        <source>Image Files (*.png *.jpg *.jpeg *.bmp *.webp)</source>
        <translation>圖片文件 (*.png *.jpg *.jpeg *.bmp *.webp)</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="549"/>
        <source>Setting autostart failed</source>
        <translation>設置開機自啟失敗</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="749"/>
        <source>The preferences have been modified.</source>
        <translation>偏好設置已被修改。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="750"/>
        <source>Do you want to save your changes?</source>
        <translation>是否保存修改？</translation>
    </message>
</context>
<context>
    <name>ProgramPickerDialog</name>
    <message>
        <location filename="../../src/app/program-picker-dialog.cpp" line="59"/>
        <source>Pick Running Programs</source>
        <translation>選擇運行中的程序</translation>
    </message>
    <message>
        <location filename="../../src/app/program-picker-dialog.cpp" line="67"/>
        <source>Search running programs…</source>
        <translation>搜索運行中的程序…</translation>
    </message>
    <message>
        <location filename="../../src/app/program-picker-dialog.cpp" line="79"/>
        <source>Add</source>
        <translation>添加</translation>
    </message>
    <message>
        <location filename="../../src/app/program-picker-dialog.cpp" line="128"/>
        <source>%1 (already added)</source>
        <translation>%1（已添加）</translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/program-picker-dialog.cpp" line="138"/>
        <source>… and %n more</source>
        <translation>
            <numerusform>… 以及另外 %n 個</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>QCoreApplication</name>
    <message>
        <location filename="../../src/lib/linux/system-check.cpp" line="59"/>
        <source>Tray icon is not available, falling back to a normal window</source>
        <translation>托盤不可用，將使用普通窗口</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/system-check.cpp" line="63"/>
        <source>The compositor does not support layer shell, and window positioning will be bugged</source>
        <translation>窗口合成器不支持 layer shell 協議，窗口位置會有問題</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/system-check.cpp" line="66"/>
        <source>You need to install the shell extension if you are using GNOME. Otherwise, Sane break is almost unusable</source>
        <translation>如果你在使用 GNOME，那麼需要安裝對應的 shell 擴展，否則 Sane Break 不能正常使用</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="82"/>
        <source>Unexpected GUI argument: %1</source>
        <translation>意外的圖形界面參數：%1</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="108"/>
        <source>Another instance of Sane Break is running.</source>
        <translation>另一個 Sane Break 實例正在運行。</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="109"/>
        <source>Please quit the old instance before starting a new one. If the previous instance has already exited, you can start a new one anyway.</source>
        <translation>啟動新實例前，請先關閉舊實例。若前一個實例已退出，您可選擇仍要啟動。</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="114"/>
        <source>Quit</source>
        <translation>退出</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="116"/>
        <source>Start Anyway</source>
        <translation>仍要啟動</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="123"/>
        <source>Could not start because another instance is still running. Please manually delete &quot;%1&quot; and try again.</source>
        <translation>無法啟動，因為另一個實例仍在運行。請手動刪除 %1 並重試。</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="156"/>
        <source>Could not start command server: %1</source>
        <translation>無法啟動命令服務器：%1</translation>
    </message>
</context>
<context>
    <name>SaneBreakApp</name>
    <message>
        <location filename="../../src/app/app.cpp" line="182"/>
        <source>No further postpones are allowed.</source>
        <translation>不能再次推遲。</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="175"/>
        <location filename="../../src/app/app.cpp" line="184"/>
        <source>OK</source>
        <translation>好的</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="172"/>
        <source>Cannot postpone during focus mode.</source>
        <translation>專注模式不允許推遲休息。</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="173"/>
        <source>End focus mode first if you want to postpone.</source>
        <translation>如需推遲，先退出專注模式。</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="181"/>
        <source>You have already postponed this break once.</source>
        <translation>這次休息您已經推遲過一次了。</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="228"/>
        <source>Are you sure to quit Sane Break?</source>
        <translation>確定退出 Sane Break？</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="229"/>
        <source>You can postpone the breaks instead.</source>
        <translation>你可以推遲休息而非退出。</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="231"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="232"/>
        <source>Postpone</source>
        <translation>推遲</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="233"/>
        <source>Yes</source>
        <translation>是的</translation>
    </message>
</context>
<context>
    <name>SanePreferences</name>
    <message>
        <location filename="../../src/core/preferences.cpp" line="133"/>
        <source>Time for a small break</source>
        <translation>小休息時間</translation>
    </message>
    <message>
        <location filename="../../src/core/preferences.cpp" line="137"/>
        <source>Time for a big break</source>
        <translation>大休息時間</translation>
    </message>
</context>
<context>
    <name>StatsWindow</name>
    <message>
        <location filename="../../src/app/stats-window.ui" line="20"/>
        <source>Statistics</source>
        <translation>統計</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.ui" line="32"/>
        <source>%1 breaks (%2 completed)</source>
        <translation>休息 %1 次（完成 %2 次）</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.ui" line="39"/>
        <source>Break time: %1 · Avg flash: %2</source>
        <translation>休息時間：%1 · 平均閃爍：%2</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.ui" line="46"/>
        <source>%1 postponed · %2 force break exits</source>
        <translation>%1 次推遲 · %2 次退出強制休息</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.ui" line="53"/>
        <source>%1 tracked · %2 paused</source>
        <translation>記錄時長 %1 · 暫停時長 %2</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.cpp" line="32"/>
        <source>%1h %2m</source>
        <translation>%1 小時 %2 分鐘</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.cpp" line="33"/>
        <source>%1m</source>
        <translation>%1 分鐘</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.cpp" line="138"/>
        <source>%1s</source>
        <translation>%1 秒鐘</translation>
    </message>
</context>
<context>
    <name>StatusTrayWindow</name>
    <message>
        <location filename="../../src/app/tray.cpp" line="62"/>
        <source>Postpone</source>
        <translation>推遲</translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/tray.cpp" line="96"/>
        <location filename="../../src/app/tray.cpp" line="97"/>
        <source>%n more minutes</source>
        <translation>
            <numerusform>再加 %n 分鐘</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/tray.cpp" line="98"/>
        <source>%n more hours</source>
        <translation>
            <numerusform>再加 %n 小時</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="99"/>
        <source>Enable Break</source>
        <translation>啟用休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="106"/>
        <source>Preferences</source>
        <translation>偏好設置</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="111"/>
        <source>Quit</source>
        <translation>退出</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="212"/>
        <location filename="../../src/app/tray.cpp" line="241"/>
        <source>big break</source>
        <translation>大休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="213"/>
        <location filename="../../src/app/tray.cpp" line="241"/>
        <source>small break</source>
        <translation>小休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="222"/>
        <source>Exit meeting (%1)</source>
        <translation>退出會議（%1）</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="187"/>
        <source>Next break after %1</source>
        <translation>%1 後休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="55"/>
        <source>Take a small break instead</source>
        <translation>改為進行小休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="70"/>
        <source>Meeting Mode</source>
        <translation>會議模式</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="74"/>
        <source>Focus Mode</source>
        <translation>專注模式</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="80"/>
        <source>End Focus &amp;&amp; Break</source>
        <translation>退出專注模式並休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="88"/>
        <source>Extend Meeting</source>
        <translation>延長會議</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="108"/>
        <source>Statistics</source>
        <translation>統計</translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/tray.cpp" line="139"/>
        <location filename="../../src/app/tray.cpp" line="156"/>
        <location filename="../../src/app/tray.cpp" line="157"/>
        <location filename="../../src/app/tray.cpp" line="176"/>
        <source>%n min</source>
        <translation>
            <numerusform>%n 分鐘</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="144"/>
        <location filename="../../src/app/tray.cpp" line="167"/>
        <location filename="../../src/app/tray.cpp" line="181"/>
        <source>Custom…</source>
        <translation>自定義…</translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/tray.cpp" line="158"/>
        <source>%n hours</source>
        <translation>
            <numerusform>%n 小時</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="189"/>
        <source>Next big break after %1</source>
        <translation>%1 後大休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="210"/>
        <source>focus: %1 %2 (%3/%4)</source>
        <translation>專注：%1 %2 (%3/%4)</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="223"/>
        <source>Meeting mode — until %1 (%2 left)</source>
        <translation>會議模式持續到 %1 (剩餘 %2)</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="227"/>
        <source>Paused on screen lock</source>
        <translation>因屏幕鎖定而暫停</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="229"/>
        <source>Paused on battery</source>
        <translation>因電池供電而暫停</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="231"/>
        <source>Paused on app running</source>
        <translation>因特定應用運行而暫停</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="233"/>
        <source>Paused on idle</source>
        <translation>因用戶空閒而暫停</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="235"/>
        <source>Paused on unknown monitor</source>
        <translation>因未知顯示器而暫停</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="237"/>
        <source>Paused by external control</source>
        <translation>被外部控制暫停</translation>
    </message>
</context>
<context>
    <name>WelcomeWindow</name>
    <message>
        <location filename="../../src/app/welcome.cpp" line="116"/>
        <source>Welcome to Sane Break</source>
        <translation>歡迎使用 Sane Break</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="117"/>
        <source>&lt;h3 align=center&gt;Welcome to Sane Break!&lt;/h3&gt;&lt;p&gt;Sane Break is a cross-platform break reminder designed to help you take meaningful breaks without disrupting your workflow. Sane Break will stay in the system tray and remind you to take breaks at regular intervals. To quit, go to &quot;Postpone&quot; in the tray menu.&lt;/p&gt;</source>
        <translation>&lt;h3 align=center&gt;歡迎使用 Sane Break!&lt;/h3&gt;&lt;p&gt;Sane Break 是一款跨平臺的休息提醒器，旨在幫助你在不影響工作流程的情況下進行有意義的休息。Sane Break 會停留在系統托盤中，提醒你按時休息。若要退出，請進入托盤菜單中的 “推遲”。&lt;/p&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="96"/>
        <location filename="../../src/app/welcome.cpp" line="126"/>
        <source>Read More</source>
        <translation>瞭解更多</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="98"/>
        <location filename="../../src/app/welcome.cpp" line="127"/>
        <source>Ignore</source>
        <translation>忽略</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="99"/>
        <location filename="../../src/app/welcome.cpp" line="128"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="102"/>
        <location filename="../../src/app/welcome.cpp" line="129"/>
        <source>OK</source>
        <translation>好的</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="124"/>
        <source>Language</source>
        <translation>語言</translation>
    </message>
</context>
</TS>
