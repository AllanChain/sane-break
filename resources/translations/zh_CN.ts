<?xml version="1.0" encoding="utf-8"?>
<!DOCTYPE TS>
<TS version="2.1" language="zh_CN" sourcelanguage="en_US">
<context>
    <name>AutoStart</name>
    <message>
        <location filename="../../src/lib/linux/auto-start.cpp" line="54"/>
        <source>Failed to connect to Flatpak response</source>
        <extracomment>Error message when requesting autostart in Flatpak got no response</extracomment>
        <translation>无法获取 Flatpak 回复</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/auto-start.cpp" line="63"/>
        <source>Failed to read desktop entry packaged with app</source>
        <translation>无法读取应用自带的自启动文件</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/auto-start.cpp" line="77"/>
        <location filename="../../src/lib/linux/auto-start.cpp" line="87"/>
        <location filename="../../src/lib/linux/auto-start.cpp" line="93"/>
        <source>Autostart desktop entry not writable</source>
        <extracomment>Error message when failed to write Linux desktop entry for autostart</extracomment>
        <translation>自动启动文件无法被写入</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/auto-start.cpp" line="111"/>
        <source>The request to autostart was canceled</source>
        <extracomment>Error message when requesting autostart in Flatpak was canceled by user</extracomment>
        <translation>自动启动请求被拒绝</translation>
    </message>
    <message>
        <location filename="../../src/lib/windows/auto-start.cpp" line="45"/>
        <location filename="../../src/lib/windows/auto-start.cpp" line="62"/>
        <source>Disallowed by policy</source>
        <translation>被系统策略禁止</translation>
    </message>
    <message>
        <location filename="../../src/lib/windows/auto-start.cpp" line="48"/>
        <source>Disallowed by user</source>
        <translation>被用户设置禁止</translation>
    </message>
    <message>
        <location filename="../../src/lib/windows/auto-start.cpp" line="82"/>
        <source>Unknown error in MSIX autostart</source>
        <translation>MSIX 自启动遇到未知错误</translation>
    </message>
    <message>
        <location filename="../../src/lib/windows/auto-start.cpp" line="102"/>
        <source>Permission denied</source>
        <extracomment>Error message when requesting autostart got permission denied</extracomment>
        <translation>权限被拒绝</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/auto-start.cpp" line="44"/>
        <location filename="../../src/lib/windows/auto-start.cpp" line="105"/>
        <source>Unknown error</source>
        <extracomment>Error message when requesting autostart got unknown error</extracomment>
        <translation>未知错误</translation>
    </message>
</context>
<context>
    <name>BreakReminder</name>
    <message>
        <location filename="../../src/app/break-window.ui" line="91"/>
        <source>Break extended to make up for postponing</source>
        <translation>休息时间为弥补推迟而延长</translation>
    </message>
    <message>
        <location filename="../../src/app/break-window.ui" line="259"/>
        <source>Lock Screen</source>
        <translation>锁屏</translation>
    </message>
    <message>
        <location filename="../../src/app/break-window.ui" line="345"/>
        <source>Pause Media</source>
        <translation>暂停媒体播放</translation>
    </message>
    <message>
        <location filename="../../src/app/break-window.ui" line="434"/>
        <source>Exit Force Break</source>
        <translation>退出强制休息</translation>
    </message>
</context>
<context>
    <name>BreakWindow</name>
    <message>
        <location filename="../../src/app/break-window.cpp" line="192"/>
        <source>Break will end at: %1</source>
        <translation>休息将在 %1 结束</translation>
    </message>
    <message>
        <location filename="../../src/app/break-window.cpp" line="194"/>
        <source>Break has ended</source>
        <translation>休息已结束</translation>
    </message>
</context>
<context>
    <name>Cli</name>
    <message>
        <location filename="../../src/core/cli.cpp" line="136"/>
        <source>Show the application version</source>
        <translation>显示应用版本</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="141"/>
        <source>Show this help text</source>
        <translation>显示此帮助文本</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="255"/>
        <source>Start the next break immediately</source>
        <translation>立即开始下一次休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="258"/>
        <source>Start the next big break immediately</source>
        <translation>立即开始下一次大休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="261"/>
        <source>Pause breaks by external control</source>
        <translation>通过外部控制暂停休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="264"/>
        <source>Resume breaks paused by external control</source>
        <translation>恢复被外部控制暂停的休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="267"/>
        <source>Enable breaks by clearing all pause reasons</source>
        <translation>清除所有暂停原因以启用休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="269"/>
        <source>Show current break status</source>
        <translation>显示当前休息状态</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="273"/>
        <source>Manage meeting or presentation mode</source>
        <translation>管理会议或演示模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="278"/>
        <source>Start meeting mode for a duration</source>
        <translation>启动指定时长的会议模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="281"/>
        <source>Meeting duration, for example 45m, 2700s, or 1h</source>
        <translation>会议时长，例如 45m、2700s 或 1h</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="285"/>
        <source>Meeting reason</source>
        <translation>会议原因</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="288"/>
        <source>End meeting mode</source>
        <translation>结束会议模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="291"/>
        <source>Start a break immediately</source>
        <translation>立即开始休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="294"/>
        <source>Schedule the next break after this duration</source>
        <translation>在此时长后安排下一次休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="299"/>
        <source>Extend the current meeting</source>
        <translation>延长当前会议</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="303"/>
        <source>Duration to extend, for example 10m, 600s, or 1h</source>
        <translation>延长的时长，例如 10m、600s 或 1h</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="308"/>
        <source>Manage focus mode</source>
        <translation>管理专注模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="313"/>
        <source>Start focus mode for a duration</source>
        <translation>启动指定时长的专注模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="316"/>
        <source>Focus duration, for example 50m, 3000s, or 1h</source>
        <translation>专注时长，例如 50m、3000s 或 1h</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="320"/>
        <source>Focus reason</source>
        <translation>专注原因</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="323"/>
        <source>End focus mode</source>
        <translation>结束专注模式</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="326"/>
        <source>Postpone the next break</source>
        <translation>推迟下一次休息</translation>
    </message>
    <message>
        <location filename="../../src/core/cli.cpp" line="330"/>
        <source>Duration to postpone, for example 10m, 600s, or 1h. Bare numbers are minutes.</source>
        <translation>推迟的时长，例如 10m、600s 或 1h。纯数字表示分钟。</translation>
    </message>
</context>
<context>
    <name>CommandIpc</name>
    <message>
        <location filename="../../src/core/command-ipc.cpp" line="114"/>
        <location filename="../../src/core/command-ipc.cpp" line="243"/>
        <source>Timed out while waiting for a response.</source>
        <translation>等待响应时超时。</translation>
    </message>
    <message>
        <location filename="../../src/core/command-ipc.cpp" line="69"/>
        <location filename="../../src/core/command-ipc.cpp" line="103"/>
        <location filename="../../src/core/command-ipc.cpp" line="166"/>
        <source>Received an invalid response from Sane Break.</source>
        <translation>收到来自 Sane Break 的无效响应。</translation>
    </message>
    <message>
        <location filename="../../src/core/command-ipc.cpp" line="292"/>
        <source>No running Sane Break instance is available.</source>
        <translation>没有正在运行的 Sane Break 实例。</translation>
    </message>
    <message>
        <location filename="../../src/core/command-ipc.cpp" line="303"/>
        <source>Timed out while sending the command.</source>
        <translation>发送命令时超时。</translation>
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
        <translation>计入</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="53"/>
        <source>Paused</source>
        <translation>暂停</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="54"/>
        <source>Away</source>
        <translation>离开</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="56"/>
        <source>Meeting</source>
        <translation>会议</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="57"/>
        <source>Focus</source>
        <translation>专注</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/timeline-view.cpp" line="59"/>
        <source>Postpone</source>
        <translation>推迟</translation>
    </message>
</context>
<context>
    <name>FocusUI</name>
    <message>
        <location filename="../../src/app/focus-window.ui" line="14"/>
        <source>Focus Mode</source>
        <translation>专注模式</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="20"/>
        <source>&lt;h2&gt;Focus Mode&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;专注模式&lt;/h2&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="27"/>
        <source>Briefly describe what you are working on:</source>
        <translation>简要说明正在进行的工作：</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="40"/>
        <source>Enter at least 6 characters.</source>
        <translation>请输入至少 6 个字符。</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="68"/>
        <source>Focus duration</source>
        <translation>专注时长</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="75"/>
        <source> min</source>
        <extracomment>Spinbox suffix (keep leading space)</extracomment>
        <translation> 分钟</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="138"/>
        <source>The break schedule will be temporarily switched to:</source>
        <translation>休息计划会被暂时调整为：</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="155"/>
        <source>A &lt;b&gt;%1&lt;/b&gt; seconds small break every &lt;b&gt;%2&lt;/b&gt; minutes</source>
        <extracomment>%1: small break duration in seconds; %2: work interval in minutes</extracomment>
        <translation>每 &lt;b&gt;%2&lt;/b&gt; 分钟一次 &lt;b&gt;%1&lt;/b&gt; 秒的小休息</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.ui" line="172"/>
        <source>1 in every &lt;b&gt;%2&lt;/b&gt; breaks is a &lt;b&gt;%1&lt;/b&gt; seconds big break</source>
        <extracomment>%1: big break duration in seconds; %2: number of breaks per big break (note %2 comes before %1)</extracomment>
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
        <translation>休息 %1 秒以进入专注模式</translation>
    </message>
</context>
<context>
    <name>FocusWindow</name>
    <message>
        <location filename="../../src/app/focus-window.cpp" line="86"/>
        <source>Optional — briefly describe what you&apos;re working on.</source>
        <translation>可选 — 简要说明正在进行的工作。</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.cpp" line="89"/>
        <source>Enter at least %1 characters.</source>
        <translation>请输入至少 %1 个字符。</translation>
    </message>
    <message>
        <location filename="../../src/app/focus-window.cpp" line="96"/>
        <source>Add a little more detail.</source>
        <translation>请补充更多细节。</translation>
    </message>
</context>
<context>
    <name>HeadsUpWindow</name>
    <message>
        <location filename="../../src/app/heads-up-window.cpp" line="107"/>
        <source>Break soon</source>
        <translation>即将休息</translation>
    </message>
    <message>
        <location filename="../../src/app/heads-up-window.cpp" line="116"/>
        <source>Click to start</source>
        <translation>点击开始</translation>
    </message>
</context>
<context>
    <name>LanguageSelect</name>
    <message>
        <location filename="../../src/app/widgets/language-select.cpp" line="69"/>
        <location filename="../../src/app/widgets/language-select.cpp" line="96"/>
        <source>Default</source>
        <translation>默认语言</translation>
    </message>
    <message>
        <location filename="../../src/app/widgets/language-select.cpp" line="81"/>
        <source>English</source>
        <comment>current language</comment>
        <extracomment>This is the name of the current language in the current language</extracomment>
        <translation>简体中文</translation>
    </message>
</context>
<context>
    <name>MeetingPrompt</name>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="14"/>
        <source>Meeting Mode Ended</source>
        <translation>会议模式结束</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="20"/>
        <source>&lt;h2&gt;Meeting Mode Ended&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;会议模式结束&lt;/h2&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="30"/>
        <source>Your meeting/presentation mode has ended. Would you like to take a break?</source>
        <translation>您会议或演示模式已经结束。准备好休息一下了吗？</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="63"/>
        <source>Break in %1 minutes</source>
        <translation>%1 分钟后休息</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="70"/>
        <source>Not yet (extend %1 minutes)</source>
        <translation>不是现在（延长 %1 分钟）</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-prompt.ui" line="53"/>
        <source>Break now (%1s)</source>
        <translation>现在休息 (%1s)</translation>
    </message>
</context>
<context>
    <name>MeetingUI</name>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="14"/>
        <source>Meeting Mode</source>
        <translation>会议模式</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="20"/>
        <source>&lt;h2&gt;Meeting/Presentation Mode&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;会议/演示 模式&lt;/h2&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="27"/>
        <source>Briefly describe this meeting/presentation:</source>
        <translation>简要说明这次会议/演示的内容：</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="40"/>
        <source>Enter at least 6 characters.</source>
        <translation>请输入至少 6 个字符。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="68"/>
        <source>It will end at</source>
        <translation>预计结束于</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="129"/>
        <source>No break reminders will show before &lt;b&gt;%1&lt;/b&gt;</source>
        <translation>&lt;b&gt;%1&lt;/b&gt; 之前不会有休息提示</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="164"/>
        <source>We&apos;ll check in with you before showing a break reminder.</source>
        <translation>在显示休息提示前，我们会先与您确认。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="191"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.ui" line="204"/>
        <source>Enter Meeting/Presentation Mode</source>
        <translation>进入会议/演示模式</translation>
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
        <translation>请选择一个未来的结束时间，并输入至少 %1 个字符。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="98"/>
        <source>Choose an end time later than now.</source>
        <translation>请选择一个晚于当前时间的结束时间。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="101"/>
        <source>Choose a later time today, or a tomorrow time before %1.</source>
        <translation>请选择今天稍晚的时间，或明天 %1 之前的时间。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="112"/>
        <source>Optional — briefly describe what you&apos;re working on.</source>
        <translation>可选 — 简要说明正在进行的工作。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="115"/>
        <source>Enter at least %1 characters.</source>
        <translation>请输入至少 %1 个字符。</translation>
    </message>
    <message>
        <location filename="../../src/app/meeting-window.cpp" line="122"/>
        <source>Add a little more detail.</source>
        <translation>请补充更多细节。</translation>
    </message>
</context>
<context>
    <name>PostponeUI</name>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="14"/>
        <source>Postpone</source>
        <translation>推迟</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="20"/>
        <source>&lt;h2&gt;Postponing this break&lt;/h2&gt;</source>
        <translation>&lt;h2&gt;推迟此次休息&lt;/h2&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="27"/>
        <source>Postponing this break by &lt;b&gt;%1&lt;/b&gt; minutes will:</source>
        <translation>推迟此次休息 &lt;b&gt;%1&lt;/b&gt; 分钟将：</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="57"/>
        <source>Shorten your next work session by &lt;b&gt;%1&lt;/b&gt; minutes;</source>
        <translation>缩短下次工作时段&lt;b&gt;%1&lt;/b&gt;分钟；</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="92"/>
        <source>Extend the break by &lt;b&gt;%1&lt;/b&gt; seconds.</source>
        <translation>延长 &lt;b&gt;%1&lt;/b&gt; 秒休息时间。</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="122"/>
        <source>Postpone by</source>
        <translation>推迟时长</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="129"/>
        <source> min</source>
        <extracomment>Spinbox suffix (keep leading space)</extracomment>
        <translation> 分钟</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="187"/>
        <source>You won&apos;t be able to postpone this break again. It will start automatically at the scheduled time.</source>
        <translation>你将无法再次推迟这次休息。它将在预定时间自动开始。</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="222"/>
        <source>You can still start the break early. If you do, the adjustments above will be recalculated based on the actual time.</source>
        <translation>你仍可提前开始休息。若提前开始，上述调整将根据实际时间重新计算。</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="249"/>
        <source>Keep original schedule</source>
        <translation>保持原计划</translation>
    </message>
    <message>
        <location filename="../../src/app/postpone-window.ui" line="262"/>
        <source>Do the adjustments</source>
        <translation>应用修改</translation>
    </message>
</context>
<context>
    <name>PrefWindow</name>
    <message>
        <location filename="../../src/app/pref-window.ui" line="90"/>
        <source>Pause</source>
        <translation>暂停</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="104"/>
        <source>General</source>
        <translation>通用</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="151"/>
        <source>About</source>
        <translation>关于</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1590"/>
        <source>Time in seconds before forcing break after work reminder appears.</source>
        <extracomment>Tooltip for &quot;Show break prompt for&quot; config</extracomment>
        <translation>休息提醒弹出后允许继续工作的时长（秒），超时则强制休息。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="66"/>
        <source>Schedule</source>
        <translation>休息计划</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="76"/>
        <source>Reminder</source>
        <translation>提示窗口</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="97"/>
        <source>Sound</source>
        <translation>声音</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="361"/>
        <location filename="../../src/app/pref-window.ui" line="740"/>
        <source>Length of work time between breaks</source>
        <extracomment>Tooltip for &quot;Break every&quot; config (small break)</extracomment>
        <translation>两次休息之间的工作时间</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="364"/>
        <location filename="../../src/app/pref-window.ui" line="533"/>
        <location filename="../../src/app/pref-window.ui" line="743"/>
        <location filename="../../src/app/pref-window.ui" line="912"/>
        <source>Break every</source>
        <translation>休息提示间隔</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="530"/>
        <location filename="../../src/app/pref-window.ui" line="909"/>
        <source>Every so many breaks will be a big break</source>
        <extracomment>Tooltip for &quot;Break every&quot; config (big break)</extracomment>
        <translation>每这么多次休息开始大休息</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="587"/>
        <location filename="../../src/app/pref-window.ui" line="966"/>
        <source>Duration of big breaks (in minutes)</source>
        <extracomment>Tooltip for &quot;Break length&quot; config (big break)</extracomment>
        <translation>大休息持续多少分钟（单位：分钟）</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="675"/>
        <source>&lt;h3&gt;Focus Schedule&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;专注休息计划&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="688"/>
        <source>Start Focus Mode from the tray menu to use this schedule instead.</source>
        <translation>从托盘菜单启动专注模式以使用此计划。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1156"/>
        <source>Postponing adds extra time to the delayed break. At 100%, the extra time matches your normal break-to-work ratio.</source>
        <translation>推迟休息会增加延迟后的休息时间。设为 100% 时，增加的时间与正常的休息与工作比例相匹配。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1699"/>
        <source>After idle for that long during break, Sane Break will keep full screen and there&apos;s no way back.</source>
        <extracomment>Tooltip for &quot;Confirm break after&quot; config</extracomment>
        <translation>休息提示开始后，在给定时间内持续处于空闲状态，则将自动进入强制休息状态，不会因为用户输入而重新计时。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1702"/>
        <source>Confirm break after</source>
        <translation>确认休息时间</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1755"/>
        <source>Locks full screen after this much idle time so mouse or keyboard activity won&apos;t shrink and reset the break.</source>
        <translation>空闲达到此时间后锁定全屏，防止鼠标或键盘活动缩小窗口并重置休息。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1812"/>
        <source>How many times you can use &quot;Exit Force Break&quot; during a locked break to return to the prompt.</source>
        <translation>在强制休息期间，您可以使用“退出强制休息”返回提示窗口的次数。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1892"/>
        <source>Close windows right after small break ends</source>
        <translation>小休息结束后立即关闭窗口</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1921"/>
        <source>Close windows right after big break ends</source>
        <translation>大休息结束后立即关闭窗口</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2064"/>
        <source>Preview how your small and big break windows look. Save your changes first.</source>
        <translation>预览小休息和大休息窗口的外观。请先保存更改。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2791"/>
        <source>Flash speed</source>
        <translation>闪烁速度</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2176"/>
        <location filename="../../src/app/pref-window.ui" line="2189"/>
        <source>(One line per message)</source>
        <translation>（每行一条提示文本）</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="83"/>
        <source>Interface</source>
        <translation>界面</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1833"/>
        <source> times</source>
        <extracomment>Spinbox suffix (keep leading space)</extracomment>
        <translation> 次</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2299"/>
        <location filename="../../src/app/pref-window.ui" line="2373"/>
        <source>Time when break ends</source>
        <translation>休息结束时间</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2285"/>
        <location filename="../../src/app/pref-window.ui" line="2359"/>
        <source>Countdown timer</source>
        <translation>倒计时</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2278"/>
        <location filename="../../src/app/pref-window.ui" line="2352"/>
        <source>Progress bar</source>
        <translation>进度条</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2292"/>
        <location filename="../../src/app/pref-window.ui" line="2366"/>
        <source>Clock</source>
        <translation>时钟</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2309"/>
        <location filename="../../src/app/pref-window.ui" line="2383"/>
        <source>Buttons</source>
        <translation>按钮</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2691"/>
        <source>Message</source>
        <translation>提示文本</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2992"/>
        <source>&lt;h3&gt;Pause Conditions&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;暂停条件&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3204"/>
        <source>&lt;h3&gt;Pause on Running Programs&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;运行程序时暂停&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3250"/>
        <source>Add program or pattern (e.g. obs, obs*.exe)…</source>
        <translation>添加程序或模式（例如 obs、obs*.exe）…</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3257"/>
        <source>Add</source>
        <translation>添加</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3290"/>
        <source>Pick Running…</source>
        <translation>选择运行中的程序…</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3352"/>
        <source>Useful when connecting to a projector or TV. Mark your regular monitors as known first.</source>
        <translation>连接投影仪或电视时很有用。请先将常规显示器标记为已知。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4176"/>
        <source>Command or script executed on break and pause events (break-customize, break-start, break-prompt, break-fullscreen, break-end, pause-start, pause-end).</source>
        <translation>在休息和暂停事件（break-customize、break-start、break-prompt、break-fullscreen、break-end、pause-start、pause-end）时执行的命令或脚本。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4179"/>
        <source>Lifecycle hook script</source>
        <translation>生命周期钩子脚本</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1973"/>
        <source>Let&apos;s say you&apos;ve configured it to 2 minutes. If the break is shorter than 2 minutes, the
screen will lock 2 minutes after the break starts, provided there is no activity after the
break. If the break is longer than 2 minutes, the screen will be locked regardless.</source>
        <extracomment>Tooltip for &quot;Automatic screen lock after break start&quot; config</extracomment>
        <translation>假设设置为 2 分钟，则如果休息持续时间短于 2 分钟，只要休息
结束后用户没有活动，屏幕会在休息提示开始后的 2 分钟自动锁
定。如果休息持续超过 2 分钟，则屏幕必然会自动锁定。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1978"/>
        <source>Automatic screen lock after break start</source>
        <translation>休息开始一段时间后自动锁屏</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3214"/>
        <source>Enter a program name (e.g. obs, Zoom.app) or path. Use * as a wildcard.</source>
        <translation>输入程序名称（例如 obs、Zoom.app）或路径。使用 * 作为通配符。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3393"/>
        <source>Mark your current monitors as known to enable detection.</source>
        <translation>将当前连接的显示器标记为已知以启用检测。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4049"/>
        <source>&lt;a href=&quot;https://hosted.weblate.org/engage/sane-break/&quot;&gt;Help translate!&lt;/a&gt;</source>
        <translation>&lt;a href=&quot;https://hosted.weblate.org/engage/sane-break/&quot;&gt;帮我们翻译！&lt;/a&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4142"/>
        <source>Run a script on break and pause events. &lt;a href=&quot;https://allanchain.github.io/sane-break/hooks&quot;&gt;Learn more&lt;/a&gt;</source>
        <translation>在休息和暂停事件时运行脚本。&lt;a href=&quot;https://allanchain.github.io/sane-break/hooks&quot;&gt;了解更多&lt;/a&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4299"/>
        <location filename="../../src/app/pref-window.ui" line="4351"/>
        <source>Open containing folder</source>
        <translation>打开所在文件夹</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4302"/>
        <location filename="../../src/app/pref-window.ui" line="4354"/>
        <source>Open</source>
        <translation>打开</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4444"/>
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
&lt;p&gt;拒绝无意识跳过的休息提示器 &lt;/p&gt;
&lt;p&gt;2024-2026, &lt;a href=&quot;https://github.com/AllanChain/sane-break/&quot;&gt;Sane Break developers&lt;/a&gt; (&lt;a href=&quot;https://www.gnu.org/licenses/gpl-3.0.en.html&quot;&gt;GPL 3.0&lt;/a&gt;)
&lt;/p&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="421"/>
        <location filename="../../src/app/pref-window.ui" line="800"/>
        <source>Duration of small breaks (in seconds)</source>
        <extracomment>Tooltip for &quot;Break length&quot; config (small break)</extracomment>
        <translation>小休息持续多少秒</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3706"/>
        <location filename="../../src/app/pref-window.ui" line="3762"/>
        <location filename="../../src/app/pref-window.ui" line="3849"/>
        <location filename="../../src/app/pref-window.ui" line="3905"/>
        <source>Play</source>
        <translation>播放</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3044"/>
        <source>Sane Break will pause if it detects no activity for this many minutes</source>
        <extracomment>Tooltip for &quot;Pause if idle for&quot; config</extracomment>
        <translation>在这么多时间内没有活动，Sane Break 将暂停计时</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3047"/>
        <source>Pause if idle for</source>
        <translation>空闲一段时间后暂停</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3655"/>
        <source>&lt;h3&gt;Small Breaks&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;小休息&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="340"/>
        <location filename="../../src/app/pref-window.ui" line="719"/>
        <location filename="../../src/app/pref-window.ui" line="2271"/>
        <location filename="../../src/app/pref-window.ui" line="2457"/>
        <source>&lt;h4&gt;Small Breaks&lt;/h4&gt;</source>
        <translation>&lt;h4&gt;小休息&lt;/h4&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="399"/>
        <location filename="../../src/app/pref-window.ui" line="625"/>
        <location filename="../../src/app/pref-window.ui" line="778"/>
        <location filename="../../src/app/pref-window.ui" line="1004"/>
        <location filename="../../src/app/pref-window.ui" line="3082"/>
        <location filename="../../src/app/pref-window.ui" line="3550"/>
        <location filename="../../src/app/pref-window.ui" line="3595"/>
        <source> min</source>
        <extracomment>Spinbox suffix (keep leading space)</extracomment>
        <translation> 分钟</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="459"/>
        <location filename="../../src/app/pref-window.ui" line="838"/>
        <location filename="../../src/app/pref-window.ui" line="1423"/>
        <location filename="../../src/app/pref-window.ui" line="1490"/>
        <location filename="../../src/app/pref-window.ui" line="1628"/>
        <location filename="../../src/app/pref-window.ui" line="1734"/>
        <source> sec</source>
        <extracomment>Spinbox suffix (keep leading space)</extracomment>
        <translation> 秒钟</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="424"/>
        <location filename="../../src/app/pref-window.ui" line="590"/>
        <location filename="../../src/app/pref-window.ui" line="803"/>
        <location filename="../../src/app/pref-window.ui" line="969"/>
        <source>Break length</source>
        <translation>休息时长</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3798"/>
        <source>&lt;h3&gt;Big Breaks&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;大休息&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="499"/>
        <location filename="../../src/app/pref-window.ui" line="878"/>
        <location filename="../../src/app/pref-window.ui" line="2345"/>
        <location filename="../../src/app/pref-window.ui" line="2568"/>
        <source>&lt;h4&gt;Big Breaks&lt;/h4&gt;</source>
        <translation>&lt;h4&gt;大休息&lt;/h4&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="312"/>
        <source>&lt;h3&gt;Normal Schedule&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;正常休息计划&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="506"/>
        <location filename="../../src/app/pref-window.ui" line="885"/>
        <source>Enabled</source>
        <translation>启用</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="565"/>
        <location filename="../../src/app/pref-window.ui" line="944"/>
        <source> breaks</source>
        <extracomment>Spinbox suffix (keep leading space)</extracomment>
        <translation> 次休息</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1054"/>
        <source>&lt;h3&gt;Postpone&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;推迟&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1266"/>
        <source>Minimum number of characters required for the reason when entering meeting or focus mode. Set to 0 to make the reason optional.</source>
        <extracomment>Tooltip for minimum reason length</extracomment>
        <translation>进入会议或专注模式时，原因所需的最小字符数。设为 0 则原因变为可选。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1593"/>
        <source>Show break prompt for</source>
        <translation>提示窗口显示时间</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1468"/>
        <source>Tray icon will start flashing this many seconds before the break. Set to 0 to disable.</source>
        <extracomment>Tooltip for &quot;Flash tray icon before break&quot; config</extracomment>
        <translation>闪烁托盘图标会在休息开始前几秒钟开始闪烁。设为 0 以禁用。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1471"/>
        <source>Flash tray icon before break</source>
        <translation>休息开始前闪烁托盘图标</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1386"/>
        <source>Show a small notification this many seconds before the break starts. Click it to start the break early. Set to 0 to disable.</source>
        <extracomment>Tooltip for &quot;Show heads-up banner before break&quot; config</extracomment>
        <translation>在休息开始前这么多秒显示一个小通知。点击可提前开始休息。设为 0 以禁用。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2866"/>
        <source>&lt;h3&gt;Tray Icon&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;托盘图标&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2899"/>
        <source>Tray icon style</source>
        <translation>托盘图标样式</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2749"/>
        <source>&lt;h3&gt;Flashing Prompt&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;闪烁提示&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2220"/>
        <source>&lt;h3&gt;Components to Show&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;显示组件&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2469"/>
        <location filename="../../src/app/pref-window.ui" line="2580"/>
        <source>Background color</source>
        <translation>背景颜色</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2489"/>
        <location filename="../../src/app/pref-window.ui" line="2600"/>
        <source>Prompt flash</source>
        <translation>提示闪烁</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2513"/>
        <location filename="../../src/app/pref-window.ui" line="2624"/>
        <source>Background image</source>
        <translation>背景图片</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2523"/>
        <location filename="../../src/app/pref-window.ui" line="2634"/>
        <location filename="../../src/app/pref-window.ui" line="4204"/>
        <source>None</source>
        <translation>无</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2537"/>
        <location filename="../../src/app/pref-window.ui" line="2648"/>
        <location filename="../../src/app/pref-window.ui" line="4218"/>
        <source>Clear</source>
        <translation>清除</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2074"/>
        <source>Preview Break Windows</source>
        <translation>预览休息窗口</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3127"/>
        <source>Video players, presentations, and some games prevent the screen from sleeping. When on, that counts as activity so the idle pause won&apos;t trigger while they run; when off, only your actual input counts. Effectiveness varies by platform: full on ext-idle-notify Wayland; best-effort on X11 where only XScreenSaverSuspend-based inhibition is detected.</source>
        <translation>视频播放器、演示文稿和某些游戏会阻止屏幕休眠。启用时，这些情况会被视为活动，因此在它们运行时不会触发空闲暂停；禁用时，仅将您的实际输入视为活动。效果因平台而异：在支持 ext-idle-notify 的 Wayland 上效果完整；在 X11 上尽力而为，仅能检测基于 XScreenSaverSuspend 的抑制。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3174"/>
        <source>Pause on battery</source>
        <translation>电池供电时暂停</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3342"/>
        <source>&lt;h3&gt;External Monitors&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;外接显示器&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3383"/>
        <source>Pause when unknown monitor is connected</source>
        <translation>在连接未知显示器时暂停</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3421"/>
        <source>Mark currently connected monitors as known</source>
        <translation>将当前连接的显示器标记为已知</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3310"/>
        <location filename="../../src/app/pref-window.ui" line="3441"/>
        <source>Remove selected</source>
        <translation>删除选中</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3472"/>
        <source>&lt;h3&gt;Reset Break Schedule After Pause&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;暂停后重置计时&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2530"/>
        <location filename="../../src/app/pref-window.ui" line="2641"/>
        <location filename="../../src/app/pref-window.ui" line="3713"/>
        <location filename="../../src/app/pref-window.ui" line="3769"/>
        <location filename="../../src/app/pref-window.ui" line="3856"/>
        <location filename="../../src/app/pref-window.ui" line="3912"/>
        <location filename="../../src/app/pref-window.ui" line="4211"/>
        <source>Browse</source>
        <translation>浏览</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4282"/>
        <source>Configuration file</source>
        <translation>配置文件</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4334"/>
        <source>Database file</source>
        <translation>数据库文件</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4102"/>
        <source>Launch Sane Break at start up</source>
        <translation>开机自动启动 Sane Break</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1082"/>
        <source>Maximum postpone time as a percentage of your work session (up to &lt;b&gt;%1 min&lt;/b&gt;)</source>
        <translation>最大推迟时长占工作时长的百分比（最多 &lt;b&gt;%1 分钟&lt;/b&gt;）</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1233"/>
        <source>&lt;h3&gt;Focus &amp;amp; Meeting Modes&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;专注与会议模式&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1269"/>
        <source>Minimum reason length</source>
        <translation>最小原因长度</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1285"/>
        <source>Optional</source>
        <translation>可选</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1288"/>
        <source> chars</source>
        <extracomment>Spinbox suffix (keep leading space)</extracomment>
        <translation> 字符</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1348"/>
        <source>&lt;h3&gt;Before Break&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;休息前&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1389"/>
        <source>Show heads-up banner before break</source>
        <translation>休息前显示横幅通知</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1402"/>
        <source>Shows a small countdown banner at the top of the screen. Click it to start the break early.</source>
        <translation>在屏幕顶部显示一个小倒计时横幅。点击可提前开始休息。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1420"/>
        <location filename="../../src/app/pref-window.ui" line="1487"/>
        <location filename="../../src/app/pref-window.ui" line="1830"/>
        <source>Disabled</source>
        <translation>禁用</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1530"/>
        <source>&lt;h3&gt;Break Prompt &amp;amp; Lock-In&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;休息提示与锁定&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1543"/>
        <source>When a break starts, a small prompt flashes at the top of your screen and expands to full screen once you stop working.</source>
        <translation>休息开始时，屏幕顶部会闪烁一个小提示，一旦您停止工作，它将扩展为全屏。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1649"/>
        <source>If you keep working past this time, Sane Break forces a locked full-screen break.</source>
        <translation>如果您继续工作超过此时间，Sane Break 将强制进入锁定的全屏休息。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1799"/>
        <source>Max force break exits (per break)</source>
        <translation>最大强制休息退出次数（每次休息）</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1864"/>
        <source>&lt;h3&gt;After Break&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;休息后&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1931"/>
        <source>When off, the break window stays open until you return.</source>
        <translation>关闭时，休息窗口将保持打开状态直到您返回。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="1991"/>
        <source>Locks the screen after this delay if you remain idle, or during the break if the break is longer.</source>
        <translation>如果在此延迟后仍保持空闲，则锁定屏幕；或者如果休息时间更长，则在休息期间锁定。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2101"/>
        <source>&lt;h3&gt;Break Messages&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;休息消息&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2111"/>
        <source>Enter one message per line. One is chosen at random for each break.</source>
        <translation>每行输入一条消息。每次休息随机选择一条。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2150"/>
        <source>Small break messages</source>
        <translation>小休息消息</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2160"/>
        <source>Big break messages</source>
        <translation>大休息消息</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2230"/>
        <source>Elements shown in full-screen breaks. The progress bar also appears in the flashing prompt.</source>
        <translation>在全屏休息中显示的组件。进度条也会出现在闪烁提示中。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2306"/>
        <location filename="../../src/app/pref-window.ui" line="2380"/>
        <source>Lock Screen, Pause Media, and Exit Force Break buttons</source>
        <translation>锁屏、暂停媒体播放和退出强制休息按钮</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2416"/>
        <source>&lt;h3&gt;Appearance &amp;amp; Colors&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;外观与颜色&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2426"/>
        <source>Click a color swatch to pick a color, or enter a &lt;code&gt;#AARRGGBB&lt;/code&gt; hex value.</source>
        <translation>点击色块选取颜色，或输入 &lt;code&gt;#AARRGGBB&lt;/code&gt; 十六进制值。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2486"/>
        <location filename="../../src/app/pref-window.ui" line="2597"/>
        <source>Tint color of the flashing break prompt</source>
        <translation>闪烁休息提示的色调颜色</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2679"/>
        <source>&lt;h4&gt;Shared Text&lt;/h4&gt;</source>
        <translation>&lt;h4&gt;共享文本&lt;/h4&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2708"/>
        <source>Countdown</source>
        <translation>倒计时</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="2823"/>
        <source>No flashing</source>
        <translation>无闪烁</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3002"/>
        <source>Breaks also pause automatically when your screen locks or your computer sleeps.</source>
        <translation>当屏幕锁定或计算机睡眠时，休息也会自动暂停。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3130"/>
        <source>Count screen-awake apps as activity</source>
        <translation>将阻止屏幕休眠的应用计为活动</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3140"/>
        <source>Keeps breaks running while watching videos or giving presentations.</source>
        <translation>在观看视频或进行演示时保持休息计时运行。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3482"/>
        <source>Pauses shorter than &lt;b&gt;%1 min&lt;/b&gt; resume where you left off. Pauses of &lt;b&gt;%1 min&lt;/b&gt; or more reset the next break, and pauses of &lt;b&gt;%2 min&lt;/b&gt; or more reset the full break cycle.</source>
        <translation>短于 &lt;b&gt;%1 分钟&lt;/b&gt; 的暂停将从中断处恢复。大于等于 &lt;b&gt;%1 分钟&lt;/b&gt; 的暂停将重置下一次休息，大于等于 &lt;b&gt;%2 分钟&lt;/b&gt; 的暂停将重置整个休息周期。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3521"/>
        <source>Reset next break after</source>
        <translation>重置下次休息的时间阈值</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3566"/>
        <source>Reset break cycle after</source>
        <translation>重置休息周期的时间阈值</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3686"/>
        <location filename="../../src/app/pref-window.ui" line="3829"/>
        <source>Played when the break prompt appears. Try restarting Sane Break if no sound plays.</source>
        <translation>休息提示出现时播放。如果没有声音，请尝试重启 Sane Break。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3689"/>
        <location filename="../../src/app/pref-window.ui" line="3832"/>
        <source>Sound when break starts</source>
        <translation>休息开始时的声音</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3742"/>
        <location filename="../../src/app/pref-window.ui" line="3885"/>
        <source>Played when the break finishes. Try restarting Sane Break if no sound plays.</source>
        <translation>休息结束时播放。如果没有声音，请尝试重启 Sane Break。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3745"/>
        <location filename="../../src/app/pref-window.ui" line="3888"/>
        <source>Sound when break ends</source>
        <translation>休息结束时的声音</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3927"/>
        <source>&lt;strong&gt;Tip&lt;/strong&gt;: Use &lt;i&gt;Browse&lt;/i&gt; to select a custom sound file. A copy of the file will be saved so it can always be played.</source>
        <translation>&lt;strong&gt;提示&lt;/strong&gt;：使用&lt;i&gt;浏览&lt;/i&gt;选择自定义声音文件。该文件的副本将被保存以确保始终可以播放。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="3974"/>
        <source>&lt;h3&gt;Application&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;应用&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4062"/>
        <source>Change of language will take effect after app restart.</source>
        <translation>语言更改将在应用重启后生效。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4132"/>
        <source>&lt;h3&gt;Automation&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;自动化&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4251"/>
        <source>&lt;h3&gt;Data &amp;amp; Configuration&lt;/h3&gt;</source>
        <translation>&lt;h3&gt;数据与配置&lt;/h3&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4331"/>
        <source>Local SQLite database storing your break and activity statistics.</source>
        <translation>存储您的休息和活动统计信息的本地 SQLite 数据库。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4556"/>
        <source>Website &amp;&amp; User Guide</source>
        <translation>网站和用户指南</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4591"/>
        <source>Get the Source Code</source>
        <translation>获取源代码</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4626"/>
        <source>Help Us Translate!</source>
        <translation>帮助我们翻译！</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4758"/>
        <source>Revert to Last Saved</source>
        <translation>恢复上次设置</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4765"/>
        <source>Reset settings on the current tab to their default values</source>
        <translation>将当前选项卡的设置重置为默认值</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4768"/>
        <source>Reset Tab Defaults</source>
        <translation>重置选项卡默认值</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4025"/>
        <source>Language</source>
        <translation>语言</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4663"/>
        <source>Third-party Libraries Licenses</source>
        <translation>第三方库许可</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.ui" line="4791"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
</context>
<context>
    <name>PreferenceWindow</name>
    <message numerus="yes">
        <location filename="../../src/app/pref-window.cpp" line="320"/>
        <location filename="../../src/app/pref-window.cpp" line="321"/>
        <location filename="../../src/app/pref-window.cpp" line="322"/>
        <source>%n min</source>
        <translation>
            <numerusform>%n 分钟</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/pref-window.cpp" line="160"/>
        <location filename="../../src/app/pref-window.cpp" line="168"/>
        <source>Every %n min</source>
        <translation>
            <numerusform>每 %n 分钟</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/pref-window.cpp" line="319"/>
        <source>%n sec</source>
        <translation>
            <numerusform>%n 秒</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="318"/>
        <source>Disabled</source>
        <translation>禁用</translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/pref-window.cpp" line="162"/>
        <location filename="../../src/app/pref-window.cpp" line="170"/>
        <source>Big break every %n min of work</source>
        <translation>
            <numerusform>每工作 %n 分钟进行一次大休息</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="329"/>
        <source>Color</source>
        <translation>彩色</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="331"/>
        <source>Monochrome</source>
        <translation>单色</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="333"/>
        <source>Monochrome (Light)</source>
        <translation>单色（浅色）</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="334"/>
        <source>Monochrome (Dark)</source>
        <translation>单色（深色）</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="419"/>
        <source>Start next break after middle clicking on tray icon</source>
        <translation>在中键托盘图标后，立刻开始下一次休息</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="424"/>
        <source>Start next break after double clicking on tray icon</source>
        <translation>在双击托盘图标后，立刻开始下一次休息</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="933"/>
        <source>Save</source>
        <translation>保存</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="934"/>
        <source>Discard</source>
        <translation>放弃</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="935"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="973"/>
        <source>Failed to save a copy of the selected file.</source>
        <translation>无法保存所选文件的副本。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="981"/>
        <source>Select Sound File</source>
        <translation>选取声音文件</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="982"/>
        <source>Sound Files (*.mp3 *.wav *.ogg *.flac *.m4a)</source>
        <translation>声音文件 (*.mp3 *.wav *.ogg *.flac *.m4a)</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="1003"/>
        <source>Select Hook Script</source>
        <translation>选择钩子脚本</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="1104"/>
        <source>Not currently running</source>
        <translation>当前未运行</translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/pref-window.cpp" line="1109"/>
        <source>… and %n more</source>
        <translation>
            <numerusform>… 以及另外 %n 个</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="1112"/>
        <source>Running:
%1</source>
        <translation>正在运行：
%1</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="972"/>
        <source>Error</source>
        <translation>错误</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="992"/>
        <source>Select Background Image</source>
        <translation>选择背景图片</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="993"/>
        <source>Image Files (*.png *.jpg *.jpeg *.bmp *.webp)</source>
        <translation>图片文件 (*.png *.jpg *.jpeg *.bmp *.webp)</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="634"/>
        <source>Setting autostart failed</source>
        <translation>设置开机自启失败</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="930"/>
        <source>The preferences have been modified.</source>
        <translation>偏好设置已被修改。</translation>
    </message>
    <message>
        <location filename="../../src/app/pref-window.cpp" line="931"/>
        <source>Do you want to save your changes?</source>
        <translation>是否保存修改？</translation>
    </message>
</context>
<context>
    <name>ProgramPickerDialog</name>
    <message>
        <location filename="../../src/app/program-picker-dialog.cpp" line="59"/>
        <source>Pick Running Programs</source>
        <translation>选择运行中的程序</translation>
    </message>
    <message>
        <location filename="../../src/app/program-picker-dialog.cpp" line="67"/>
        <source>Search running programs…</source>
        <translation>搜索运行中的程序…</translation>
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
            <numerusform>… 以及另外 %n 个</numerusform>
        </translation>
    </message>
</context>
<context>
    <name>QCoreApplication</name>
    <message>
        <location filename="../../src/lib/linux/system-check.cpp" line="52"/>
        <source>Idle detection is not available</source>
        <translation>无法检测空闲状态</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/system-check.cpp" line="59"/>
        <source>Tray icon is not available, falling back to a normal window</source>
        <translation>托盘不可用，将使用普通窗口</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/system-check.cpp" line="63"/>
        <source>The compositor does not support layer shell, and window positioning will be bugged</source>
        <translation>窗口合成器不支持 layer shell 协议，窗口位置会有问题</translation>
    </message>
    <message>
        <location filename="../../src/lib/linux/system-check.cpp" line="66"/>
        <source>You need to install the shell extension if you are using GNOME. Otherwise, Sane Break is almost unusable</source>
        <translation>如果你在使用 GNOME，那么需要安装对应的 shell 扩展，否则 Sane Break 不能正常使用</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="82"/>
        <source>Unexpected GUI argument: %1</source>
        <translation>意外的图形界面参数：%1</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="108"/>
        <source>Another instance of Sane Break is running.</source>
        <translation>另一个 Sane Break 实例正在运行。</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="109"/>
        <source>Please quit the old instance before starting a new one. If the previous instance has already exited, you can start a new one anyway.</source>
        <translation>启动新实例前，请先关闭旧实例。若前一个实例已退出，您可选择仍要启动。</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="114"/>
        <source>Quit</source>
        <translation>退出</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="116"/>
        <source>Start Anyway</source>
        <translation>仍要启动</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="123"/>
        <source>Could not start because another instance is still running. Please manually delete &quot;%1&quot; and try again.</source>
        <translation>无法启动，因为另一个实例仍在运行。请手动删除 %1 并重试。</translation>
    </message>
    <message>
        <location filename="../../src/app/main.cpp" line="156"/>
        <source>Could not start command server: %1</source>
        <translation>无法启动命令服务器：%1</translation>
    </message>
</context>
<context>
    <name>SaneBreakApp</name>
    <message>
        <location filename="../../src/app/app.cpp" line="182"/>
        <source>No further postpones are allowed.</source>
        <translation>不能再次推迟。</translation>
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
        <translation>专注模式不允许推迟休息。</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="173"/>
        <source>End focus mode first if you want to postpone.</source>
        <translation>如需推迟，先退出专注模式。</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="181"/>
        <source>You have already postponed this break once.</source>
        <translation>这次休息您已经推迟过一次了。</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="228"/>
        <source>Are you sure you want to quit Sane Break?</source>
        <translation>确定退出 Sane Break？</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="229"/>
        <source>You can postpone the breaks instead.</source>
        <translation>你可以推迟休息而非退出。</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="231"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../../src/app/app.cpp" line="232"/>
        <source>Postpone</source>
        <translation>推迟</translation>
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
        <translation>小休息时间</translation>
    </message>
    <message>
        <location filename="../../src/core/preferences.cpp" line="137"/>
        <source>Time for a big break</source>
        <translation>大休息时间</translation>
    </message>
</context>
<context>
    <name>StatsWindow</name>
    <message>
        <location filename="../../src/app/stats-window.ui" line="20"/>
        <source>Statistics</source>
        <translation>统计</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.ui" line="32"/>
        <source>%1 breaks (%2 completed)</source>
        <extracomment>%1: total breaks; %2: completed breaks</extracomment>
        <translation>休息 %1 次（完成 %2 次）</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.ui" line="39"/>
        <source>Break time: %1 · Avg flash: %2</source>
        <extracomment>%1: total break duration (e.g. &quot;15m&quot;); %2: average flash duration before break starts (e.g. &quot;8s&quot;)</extracomment>
        <translation>休息时间：%1 · 平均闪烁：%2</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.ui" line="46"/>
        <source>%1 postponed · %2 force break exits</source>
        <extracomment>%1: number of times breaks were postponed; %2: number of times force break was exited early</extracomment>
        <translation>%1 次推迟 · %2 次退出强制休息</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.ui" line="53"/>
        <source>%1 tracked · %2 paused</source>
        <extracomment>%1: tracked active duration (e.g. &quot;5h 20m&quot;); %2: paused duration (e.g. &quot;45m&quot;)</extracomment>
        <translation>记录时长 %1 · 暂停时长 %2</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.cpp" line="34"/>
        <source>%1h %2m</source>
        <extracomment>Compact duration format with hours and minutes, e.g. &quot;2h 15m&quot;</extracomment>
        <translation>%1 小时 %2 分钟</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.cpp" line="37"/>
        <source>%1m</source>
        <extracomment>Compact duration format in minutes, e.g. &quot;15m&quot;</extracomment>
        <translation>%1 分钟</translation>
    </message>
    <message>
        <location filename="../../src/app/stats-window.cpp" line="142"/>
        <source>%1s</source>
        <extracomment>Compact duration format in seconds, e.g. &quot;8s&quot;</extracomment>
        <translation>%1 秒钟</translation>
    </message>
</context>
<context>
    <name>StatusTrayWindow</name>
    <message>
        <location filename="../../src/app/tray.cpp" line="62"/>
        <source>Postpone</source>
        <translation>推迟</translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/tray.cpp" line="96"/>
        <location filename="../../src/app/tray.cpp" line="97"/>
        <source>%n more minutes</source>
        <translation>
            <numerusform>再加 %n 分钟</numerusform>
        </translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/tray.cpp" line="98"/>
        <source>%n more hours</source>
        <translation>
            <numerusform>再加 %n 小时</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="99"/>
        <source>Enable Break</source>
        <translation>启用休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="106"/>
        <source>Preferences</source>
        <translation>偏好设置</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="111"/>
        <source>Quit</source>
        <translation>退出</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="215"/>
        <location filename="../../src/app/tray.cpp" line="245"/>
        <source>big break</source>
        <translation>大休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="216"/>
        <location filename="../../src/app/tray.cpp" line="245"/>
        <source>small break</source>
        <translation>小休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="225"/>
        <source>Exit meeting (%1)</source>
        <translation>退出会议（%1）</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="187"/>
        <source>Next break after %1</source>
        <translation>%1 后休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="55"/>
        <source>Take a small break instead</source>
        <translation>改为进行小休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="70"/>
        <source>Meeting Mode</source>
        <translation>会议模式</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="74"/>
        <source>Focus Mode</source>
        <translation>专注模式</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="80"/>
        <source>End Focus &amp;&amp; Break</source>
        <translation>退出专注模式并休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="88"/>
        <source>Extend Meeting</source>
        <translation>延长会议</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="108"/>
        <source>Statistics</source>
        <translation>统计</translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/tray.cpp" line="139"/>
        <location filename="../../src/app/tray.cpp" line="156"/>
        <location filename="../../src/app/tray.cpp" line="157"/>
        <location filename="../../src/app/tray.cpp" line="176"/>
        <source>%n min</source>
        <translation>
            <numerusform>%n 分钟</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="144"/>
        <location filename="../../src/app/tray.cpp" line="167"/>
        <location filename="../../src/app/tray.cpp" line="181"/>
        <source>Custom…</source>
        <translation>自定义…</translation>
    </message>
    <message numerus="yes">
        <location filename="../../src/app/tray.cpp" line="158"/>
        <source>%n hours</source>
        <translation>
            <numerusform>%n 小时</numerusform>
        </translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="189"/>
        <source>Next big break after %1</source>
        <translation>%1 后大休息</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="213"/>
        <source>focus: %1 %2 (%3/%4)</source>
        <extracomment>Tray title in focus mode. %1: break type (&quot;big break&quot;/&quot;small break&quot;, or empty if big breaks are disabled); %2: countdown to next break; %3: completed focus cycles; %4: total focus cycles</extracomment>
        <translation>专注：%1 %2 (%3/%4)</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="227"/>
        <source>Meeting mode — until %1 (%2 left)</source>
        <extracomment>Tray title in meeting mode. %1: scheduled end time; %2: remaining time</extracomment>
        <translation>会议模式持续到 %1 (剩余 %2)</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="231"/>
        <source>Paused on screen lock</source>
        <translation>因屏幕锁定而暂停</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="233"/>
        <source>Paused on battery</source>
        <translation>因电池供电而暂停</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="235"/>
        <source>Paused on app running</source>
        <translation>因特定应用运行而暂停</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="237"/>
        <source>Paused on idle</source>
        <translation>因用户空闲而暂停</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="239"/>
        <source>Paused on unknown monitor</source>
        <translation>因未知显示器而暂停</translation>
    </message>
    <message>
        <location filename="../../src/app/tray.cpp" line="241"/>
        <source>Paused by external control</source>
        <translation>被外部控制暂停</translation>
    </message>
</context>
<context>
    <name>WelcomeWindow</name>
    <message>
        <location filename="../../src/app/welcome.cpp" line="115"/>
        <source>Welcome to Sane Break</source>
        <translation>欢迎使用 Sane Break</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="95"/>
        <location filename="../../src/app/welcome.cpp" line="125"/>
        <source>Read More</source>
        <translation>了解更多</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="97"/>
        <location filename="../../src/app/welcome.cpp" line="126"/>
        <source>Ignore</source>
        <translation>忽略</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="98"/>
        <location filename="../../src/app/welcome.cpp" line="127"/>
        <source>Cancel</source>
        <translation>取消</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="101"/>
        <location filename="../../src/app/welcome.cpp" line="128"/>
        <source>OK</source>
        <translation>好的</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="116"/>
        <source>&lt;h3 align=center&gt;Welcome to Sane Break!&lt;/h3&gt;&lt;p&gt;Sane Break is a cross-platform break reminder designed to help you take meaningful breaks without disrupting your workflow. Sane Break will stay in the system tray and remind you to take breaks at regular intervals. You can open Preferences or quit anytime from the tray menu.&lt;/p&gt;</source>
        <translation>&lt;h3 align=center&gt;欢迎使用 Sane Break!&lt;/h3&gt;&lt;p&gt;Sane Break 是一款跨平台的休息提醒器，旨在帮助你在不影响工作流程的情况下进行有意义的休息。Sane Break 会停留在系统托盘中，提醒你按时休息。你可以随时在托盘菜单中打开“偏好设置”或退出。&lt;/p&gt;</translation>
    </message>
    <message>
        <location filename="../../src/app/welcome.cpp" line="123"/>
        <source>Language</source>
        <translation>语言</translation>
    </message>
</context>
</TS>
